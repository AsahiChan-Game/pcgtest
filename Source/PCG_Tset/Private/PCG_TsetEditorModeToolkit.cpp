// Copyright Epic Games, Inc. All Rights Reserved.

#include "PCG_TsetEditorModeToolkit.h"
#include "PCG_TsetEditorMode.h"
#include "Engine/Selection.h"

#include "Modules/ModuleManager.h"
#include "PropertyEditorModule.h"
#include "IDetailsView.h"
#include "EditorModeManager.h"

#define LOCTEXT_NAMESPACE "PCG_TsetEditorModeToolkit"

FPCG_TsetEditorModeToolkit::FPCG_TsetEditorModeToolkit()
{
}

void FPCG_TsetEditorModeToolkit::Init(const TSharedPtr<IToolkitHost>& InitToolkitHost, TWeakObjectPtr<UEdMode> InOwningMode)
{
	FModeToolkit::Init(InitToolkitHost, InOwningMode);
}

void FPCG_TsetEditorModeToolkit::GetToolPaletteNames(TArray<FName>& PaletteNames) const
{
	PaletteNames.Add(NAME_Default);
}


FName FPCG_TsetEditorModeToolkit::GetToolkitFName() const
{
	return FName("PCG_TsetEditorMode");
}

FText FPCG_TsetEditorModeToolkit::GetBaseToolkitName() const
{
	return LOCTEXT("DisplayName", "PCG_TsetEditorMode Toolkit");
}

#undef LOCTEXT_NAMESPACE
