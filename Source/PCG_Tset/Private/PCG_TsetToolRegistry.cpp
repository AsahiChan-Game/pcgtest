// Copyright Epic Games, Inc. All Rights Reserved.

#include "PCG_TsetToolRegistry.h"

FPCG_TsetToolRegistry& FPCG_TsetToolRegistry::Get()
{
	static FPCG_TsetToolRegistry Registry;
	return Registry;
}

void FPCG_TsetToolRegistry::RegisterProvider(TSharedRef<IPCG_TsetToolProvider> InProvider)
{
	for (const TSharedRef<IPCG_TsetToolProvider>& ExistingProvider : Providers)
	{
		if (ExistingProvider->GetProviderName() == InProvider->GetProviderName())
		{
			return;
		}
	}

	Providers.Add(InProvider);
	RebuildToolDefinitions();
}

void FPCG_TsetToolRegistry::UnregisterProvider(FName ProviderName)
{
	const int32 RemovedCount = Providers.RemoveAll(
		[&ProviderName](const TSharedRef<IPCG_TsetToolProvider>& ExistingProvider)
		{
			return ExistingProvider->GetProviderName() == ProviderName;
		});

	if (RemovedCount > 0)
	{
		RebuildToolDefinitions();
	}
}

const TArray<FPCG_TsetToolDefinition>& FPCG_TsetToolRegistry::GetAllTools() const
{
	return ToolDefinitions;
}

void FPCG_TsetToolRegistry::RebuildToolDefinitions()
{
	ToolDefinitions.Reset();

	for (const TSharedRef<IPCG_TsetToolProvider>& Provider : Providers)
	{
		Provider->CollectToolDefinitions(ToolDefinitions);
	}
}
