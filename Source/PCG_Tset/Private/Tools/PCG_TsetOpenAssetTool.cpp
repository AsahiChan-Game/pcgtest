// Copyright Epic Games, Inc. All Rights Reserved.

#include "Tools/PCG_TsetOpenAssetTool.h"

#include "Editor.h"
#include "InteractiveToolManager.h"
#include "Subsystems/AssetEditorSubsystem.h"

UInteractiveTool* UPCG_TsetOpenAssetToolBuilder::BuildTool(const FToolBuilderState& SceneState) const
{
	UPCG_TsetOpenAssetTool* NewTool = NewObject<UPCG_TsetOpenAssetTool>(SceneState.ToolManager);
	NewTool->SetAssetObjectPath(AssetObjectPath);
	return NewTool;
}

void UPCG_TsetOpenAssetTool::SetAssetObjectPath(const FString& InAssetObjectPath)
{
	AssetObjectPath = InAssetObjectPath;
}

void UPCG_TsetOpenAssetTool::Setup()
{
	UInteractiveTool::Setup();

	if (!AssetObjectPath.IsEmpty())
	{
		if (UObject* AssetObject = LoadObject<UObject>(nullptr, *AssetObjectPath))
		{
			if (GEditor != nullptr)
			{
				if (UAssetEditorSubsystem* AssetEditorSubsystem = GEditor->GetEditorSubsystem<UAssetEditorSubsystem>())
				{
					AssetEditorSubsystem->OpenEditorForAsset(AssetObject);
				}
			}
		}
	}
}
