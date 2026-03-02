// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Framework/Commands/UICommandInfo.h"
#include "Templates/Function.h"

class UInteractiveToolBuilder;
class UObject;

struct FPCG_TsetToolDefinition
{
	FName CommandName;
	FString ToolIdentifier;
	FName Palette = NAME_Default;
	FText DisplayName;
	FText Tooltip;
	EUserInterfaceActionType ActionType = EUserInterfaceActionType::ToggleButton;
	TFunction<UInteractiveToolBuilder*(UObject* Outer)> BuilderFactory;
};

class IPCG_TsetToolProvider
{
public:
	virtual ~IPCG_TsetToolProvider() = default;

	virtual FName GetProviderName() const = 0;
	virtual void CollectToolDefinitions(TArray<FPCG_TsetToolDefinition>& OutTools) const = 0;
};

class FPCG_TsetToolRegistry
{
public:
	static FPCG_TsetToolRegistry& Get();

	void RegisterProvider(TSharedRef<IPCG_TsetToolProvider> InProvider);
	void UnregisterProvider(FName ProviderName);

	const TArray<FPCG_TsetToolDefinition>& GetAllTools() const;

private:
	void RebuildToolDefinitions();

	TArray<TSharedRef<IPCG_TsetToolProvider>> Providers;
	TArray<FPCG_TsetToolDefinition> ToolDefinitions;
};
