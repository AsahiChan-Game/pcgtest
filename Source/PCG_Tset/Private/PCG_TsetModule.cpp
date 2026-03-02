// Copyright Epic Games, Inc. All Rights Reserved.

#include "PCG_TsetModule.h"
#include "PCG_TsetEditorModeCommands.h"
#include "PCG_TsetToolRegistry.h"
#include "Tools/PCG_TsetDeployPCGTool.h"
#include "Tools/PCG_TsetInteractiveTool.h"
#include "Tools/PCG_TsetSimpleTool.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "Engine/Blueprint.h"
#include "Interfaces/IPluginManager.h"
#include "UObject/UObjectGlobals.h"

#define LOCTEXT_NAMESPACE "PCG_TsetModule"

namespace
{
FString SanitizeNameForId(FString Input)
{
	for (TCHAR& Character : Input)
	{
		if (!FChar::IsAlnum(Character))
		{
			Character = TEXT('_');
		}
	}
	return Input;
}

class FPCG_TsetBuiltinToolProvider : public IPCG_TsetToolProvider
{
public:
	virtual FName GetProviderName() const override
	{
		static const FName ProviderName(TEXT("PCG_Tset.Builtin"));
		return ProviderName;
	}

	virtual void CollectToolDefinitions(TArray<FPCG_TsetToolDefinition>& OutTools) const override
	{
		{
			FPCG_TsetToolDefinition Tool;
			Tool.CommandName = TEXT("PCG_Tset.ShowActorInfo");
			Tool.ToolIdentifier = TEXT("PCG_Tset_ActorInfoTool");
			Tool.DisplayName = LOCTEXT("ShowActorInfoName", "Show Actor Info");
			Tool.Tooltip = LOCTEXT("ShowActorInfoDesc", "Opens message box with info about a clicked actor");
			Tool.ActionType = EUserInterfaceActionType::Button;
			Tool.BuilderFactory = [](UObject* Outer)
			{
				UObject* BuilderOuter = IsValid(Outer) ? Outer : GetTransientPackage();
				return NewObject<UPCG_TsetSimpleToolBuilder>(
					BuilderOuter,
					UPCG_TsetSimpleToolBuilder::StaticClass());
			};
			OutTools.Add(MoveTemp(Tool));
		}

		{
			FPCG_TsetToolDefinition Tool;
			Tool.CommandName = TEXT("PCG_Tset.MeasureDistance");
			Tool.ToolIdentifier = TEXT("PCG_Tset_MeasureDistanceTool");
			Tool.DisplayName = LOCTEXT("MeasureDistanceName", "Measure Distance");
			Tool.Tooltip = LOCTEXT("MeasureDistanceDesc", "Measures distance between 2 points (click to set origin, shift-click to set end point)");
			Tool.BuilderFactory = [](UObject* Outer)
			{
				UObject* BuilderOuter = IsValid(Outer) ? Outer : GetTransientPackage();
				return NewObject<UPCG_TsetInteractiveToolBuilder>(
					BuilderOuter,
					UPCG_TsetInteractiveToolBuilder::StaticClass());
			};
			OutTools.Add(MoveTemp(Tool));
		}

		const TSharedPtr<IPlugin> Plugin = IPluginManager::Get().FindPlugin(TEXT("PCG_Tset"));
		if (!Plugin.IsValid())
		{
			return;
		}

		FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>(TEXT("AssetRegistry"));
		IAssetRegistry& AssetRegistry = AssetRegistryModule.Get();
		const FName BlueprintsPathName(TEXT("/PCG_Tset/Blueprints"));
		TArray<FString> PathsToScan;
		PathsToScan.Add(BlueprintsPathName.ToString());
		AssetRegistry.ScanPathsSynchronous(PathsToScan, true);

		FARFilter AssetFilter;
		AssetFilter.PackagePaths.Add(BlueprintsPathName);
		AssetFilter.bRecursivePaths = true;

		TArray<FAssetData> AssetsInPath;
		AssetRegistry.GetAssets(AssetFilter, AssetsInPath);
		AssetsInPath.Sort([](const FAssetData& A, const FAssetData& B)
		{
			return A.AssetName.LexicalLess(B.AssetName);
		});
		TSet<FString> UsedToolIds;

		for (const FAssetData& AssetData : AssetsInPath)
		{
			const FTopLevelAssetPath BlueprintClassPath = UBlueprint::StaticClass()->GetClassPathName();
			if (AssetData.AssetClassPath != BlueprintClassPath)
			{
				continue;
			}

			const FString AssetName = AssetData.AssetName.ToString();
			if (!AssetName.Contains(TEXT("PCG"), ESearchCase::IgnoreCase))
			{
				continue;
			}

			const FString ObjectPath = AssetData.GetSoftObjectPath().ToString();
			const FString RelativeAssetPath = AssetData.PackageName.ToString().RightChop(FString(TEXT("/PCG_Tset/")).Len());
			FString SafeName = SanitizeNameForId(RelativeAssetPath);
			int32 SuffixIndex = 1;
			while (UsedToolIds.Contains(SafeName))
			{
				SafeName = FString::Printf(TEXT("%s_%d"), *SanitizeNameForId(RelativeAssetPath), SuffixIndex++);
			}
			UsedToolIds.Add(SafeName);

			FPCG_TsetToolDefinition Tool;
			Tool.CommandName = FName(*FString::Printf(TEXT("PCG_Tset.Asset.%s"), *SafeName));
			Tool.ToolIdentifier = FString::Printf(TEXT("PCG_Tset_DeployAsset_%s"), *SafeName);
			Tool.DisplayName = FText::FromString(FString::Printf(TEXT("Deploy %s"), *AssetName));
			Tool.Tooltip = FText::FromString(FString::Printf(TEXT("Configure parameters, press Deploy, then click viewport to place %s"), *AssetName));
			Tool.ActionType = EUserInterfaceActionType::ToggleButton;
			Tool.BuilderFactory = [ObjectPath](UObject* Outer)
			{
				UObject* BuilderOuter = IsValid(Outer) ? Outer : GetTransientPackage();
				UPCG_TsetDeployPCGToolBuilder* Builder = NewObject<UPCG_TsetDeployPCGToolBuilder>(
					BuilderOuter,
					UPCG_TsetDeployPCGToolBuilder::StaticClass());
				Builder->AssetObjectPath = ObjectPath;
				return Builder;
			};
			OutTools.Add(MoveTemp(Tool));
		}
	}
};
}

void FPCG_TsetModule::StartupModule()
{
	FPCG_TsetToolRegistry& ToolRegistry = FPCG_TsetToolRegistry::Get();

	RegisteredProviders.Add(MakeShared<FPCG_TsetBuiltinToolProvider>());

	for (const TSharedPtr<IPCG_TsetToolProvider>& Provider : RegisteredProviders)
	{
		if (Provider.IsValid())
		{
			ToolRegistry.RegisterProvider(Provider.ToSharedRef());
		}
	}

	FPCG_TsetEditorModeCommands::Register();
}

void FPCG_TsetModule::ShutdownModule()
{
	FPCG_TsetEditorModeCommands::Unregister();

	FPCG_TsetToolRegistry& ToolRegistry = FPCG_TsetToolRegistry::Get();
	for (const TSharedPtr<IPCG_TsetToolProvider>& Provider : RegisteredProviders)
	{
		if (Provider.IsValid())
		{
			ToolRegistry.UnregisterProvider(Provider->GetProviderName());
		}
	}
	RegisteredProviders.Reset();
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FPCG_TsetModule, PCG_Tset)
