// Copyright Epic Games, Inc. All Rights Reserved.

#include "PCG_TsetEditorModeCommands.h"
#include "PCG_TsetToolRegistry.h"
#include "Framework/Commands/UICommandInfo.h"
#include "Styling/AppStyle.h"

#define LOCTEXT_NAMESPACE "PCG_TsetEditorModeCommands"

FPCG_TsetEditorModeCommands::FPCG_TsetEditorModeCommands()
	: TCommands<FPCG_TsetEditorModeCommands>("PCG_TsetEditorMode",
		NSLOCTEXT("PCG_TsetEditorMode", "PCG_TsetEditorModeCommands", "PCG_Tset Editor Mode"),
		NAME_None,
		FAppStyle::GetAppStyleSetName())
{
}

void FPCG_TsetEditorModeCommands::RegisterCommands()
{
	Commands.Reset();
	CommandLookup.Reset();

	const TArray<FPCG_TsetToolDefinition>& ToolDefinitions = FPCG_TsetToolRegistry::Get().GetAllTools();
	for (const FPCG_TsetToolDefinition& ToolDefinition : ToolDefinitions)
	{
		TSharedPtr<FUICommandInfo> CommandInfo;
		FUICommandInfo::MakeCommandInfo(
			AsShared(),
			CommandInfo,
			ToolDefinition.CommandName,
			ToolDefinition.DisplayName,
			ToolDefinition.Tooltip,
			FSlateIcon(),
			ToolDefinition.ActionType,
			FInputChord());

		Commands.FindOrAdd(ToolDefinition.Palette).Add(CommandInfo);
		CommandLookup.Add(ToolDefinition.CommandName, CommandInfo);
	}
}

TMap<FName, TArray<TSharedPtr<FUICommandInfo>>> FPCG_TsetEditorModeCommands::GetCommands()
{
	return FPCG_TsetEditorModeCommands::Get().Commands;
}

const TSharedPtr<FUICommandInfo>* FPCG_TsetEditorModeCommands::FindCommand(FName CommandName) const
{
	return CommandLookup.Find(CommandName);
}

#undef LOCTEXT_NAMESPACE
