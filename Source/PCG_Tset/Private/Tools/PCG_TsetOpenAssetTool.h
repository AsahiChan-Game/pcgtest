// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "InteractiveToolBuilder.h"
#include "InteractiveTool.h"
#include "PCG_TsetOpenAssetTool.generated.h"

UCLASS()
class PCG_TSET_API UPCG_TsetOpenAssetToolBuilder : public UInteractiveToolBuilder
{
	GENERATED_BODY()

public:
	UPROPERTY()
	FString AssetObjectPath;

	virtual bool CanBuildTool(const FToolBuilderState& SceneState) const override { return true; }
	virtual UInteractiveTool* BuildTool(const FToolBuilderState& SceneState) const override;
};

UCLASS()
class PCG_TSET_API UPCG_TsetOpenAssetTool : public UInteractiveTool
{
	GENERATED_BODY()

public:
	void SetAssetObjectPath(const FString& InAssetObjectPath);

	virtual void Setup() override;

private:
	UPROPERTY()
	FString AssetObjectPath;
};
