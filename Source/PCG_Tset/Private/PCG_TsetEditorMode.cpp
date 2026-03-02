// Copyright Epic Games, Inc. All Rights Reserved.

#include "PCG_TsetEditorMode.h"
#include "PCG_TsetEditorModeToolkit.h"
#include "EdModeInteractiveToolsContext.h"
#include "InteractiveToolManager.h"
#include "InteractiveToolBuilder.h"
#include "PCG_TsetEditorModeCommands.h"
#include "PCG_TsetToolRegistry.h"


#define LOCTEXT_NAMESPACE "PCG_TsetEditorMode"

const FEditorModeID UPCG_TsetEditorMode::EM_PCG_TsetEditorModeId = TEXT("EM_PCG_TsetEditorMode");


UPCG_TsetEditorMode::UPCG_TsetEditorMode()
{
	// appearance and icon in the editing mode ribbon can be customized here
	Info = FEditorModeInfo(UPCG_TsetEditorMode::EM_PCG_TsetEditorModeId,
		LOCTEXT("ModeName", "PCG_Tset"),
		FSlateIcon(),
		true);
}


UPCG_TsetEditorMode::~UPCG_TsetEditorMode()
{
}


void UPCG_TsetEditorMode::ActorSelectionChangeNotify()
{
}

void UPCG_TsetEditorMode::Enter()
{
	UEdMode::Enter();

	const FPCG_TsetEditorModeCommands& ModeCommands = FPCG_TsetEditorModeCommands::Get();
	const TArray<FPCG_TsetToolDefinition>& ToolDefinitions = FPCG_TsetToolRegistry::Get().GetAllTools();

	FString DefaultToolIdentifier;
	for (const FPCG_TsetToolDefinition& ToolDefinition : ToolDefinitions)
	{
		if (!ToolDefinition.BuilderFactory)
		{
			continue;
		}

		const TSharedPtr<FUICommandInfo>* CommandInfo = ModeCommands.FindCommand(ToolDefinition.CommandName);
		if (CommandInfo == nullptr || !CommandInfo->IsValid())
		{
			continue;
		}

		UInteractiveToolBuilder* ToolBuilder = ToolDefinition.BuilderFactory(this);
		if (ToolBuilder == nullptr)
		{
			continue;
		}

		RegisterTool(*CommandInfo, ToolDefinition.ToolIdentifier, ToolBuilder);
		if (DefaultToolIdentifier.IsEmpty())
		{
			DefaultToolIdentifier = ToolDefinition.ToolIdentifier;
		}
	}

	if (!DefaultToolIdentifier.IsEmpty())
	{
		GetToolManager()->SelectActiveToolType(EToolSide::Left, DefaultToolIdentifier);
	}
}

void UPCG_TsetEditorMode::CreateToolkit()
{
	Toolkit = MakeShareable(new FPCG_TsetEditorModeToolkit);
}

TMap<FName, TArray<TSharedPtr<FUICommandInfo>>> UPCG_TsetEditorMode::GetModeCommands() const
{
	return FPCG_TsetEditorModeCommands::Get().GetCommands();
}

#undef LOCTEXT_NAMESPACE
