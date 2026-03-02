// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Framework/Commands/Commands.h"

/**
 * This class contains info about the full set of commands used in this editor mode.
 */
class FPCG_TsetEditorModeCommands : public TCommands<FPCG_TsetEditorModeCommands>
{
public:
	FPCG_TsetEditorModeCommands();

	virtual void RegisterCommands() override;
	static TMap<FName, TArray<TSharedPtr<FUICommandInfo>>> GetCommands();
	const TSharedPtr<FUICommandInfo>* FindCommand(FName CommandName) const;

protected:
	TMap<FName, TArray<TSharedPtr<FUICommandInfo>>> Commands;
	TMap<FName, TSharedPtr<FUICommandInfo>> CommandLookup;
};
