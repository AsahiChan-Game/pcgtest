// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "BaseTools/SingleClickTool.h"
#include "InteractiveToolBuilder.h"
#include "PCG_TsetDeployPCGTool.generated.h"

class UPCG_TsetDeployPCGTool;

UCLASS(Transient)
class PCG_TSET_API UPCG_TsetDeployPCGToolProperties : public UInteractiveToolPropertySet
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, Category = Asset)
	FString AssetObjectPath;

	UPROPERTY(EditAnywhere, Category = Deploy)
	FVector SpawnOffset = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, Category = Deploy)
	FRotator SpawnRotation = FRotator::ZeroRotator;

	UPROPERTY(EditAnywhere, Category = Deploy)
	FVector SpawnScale = FVector(1.0, 1.0, 1.0);

	UPROPERTY(EditAnywhere, Category = "Blueprint Params")
	FName BoolParameterName = TEXT("NewVar");

	UPROPERTY(EditAnywhere, Category = "Blueprint Params", meta = (DisplayName = "NewVar"))
	bool bBoolParameterValue = false;

	UPROPERTY(VisibleAnywhere, Category = Deploy)
	bool bDeployArmed = false;

	UFUNCTION(CallInEditor, Category = Deploy)
	void Deploy();

	UFUNCTION(CallInEditor, Category = Deploy)
	void CancelDeploy();

	void SetOwnerTool(UPCG_TsetDeployPCGTool* InOwnerTool);

private:
	TWeakObjectPtr<UPCG_TsetDeployPCGTool> OwnerTool;
};

UCLASS()
class PCG_TSET_API UPCG_TsetDeployPCGToolBuilder : public UInteractiveToolBuilder
{
	GENERATED_BODY()

public:
	UPROPERTY()
	FString AssetObjectPath;

	virtual bool CanBuildTool(const FToolBuilderState& SceneState) const override { return true; }
	virtual UInteractiveTool* BuildTool(const FToolBuilderState& SceneState) const override;
};

UCLASS()
class PCG_TSET_API UPCG_TsetDeployPCGTool : public USingleClickTool
{
	GENERATED_BODY()

public:
	void SetWorld(UWorld* InWorld);
	void SetAssetObjectPath(const FString& InAssetObjectPath);
	void SetDeployArmed(bool bInDeployArmed);

	virtual void Setup() override;
	virtual void OnClicked(const FInputDeviceRay& ClickPos) override;

private:
	void ApplyBlueprintParameters(AActor* SpawnedActor) const;
	void AssignSpawnedActorLabel(AActor* SpawnedActor);
	bool DeployAtLocation(const FVector& WorldLocation);
	FTransform BuildSpawnTransform(const FVector& WorldLocation) const;

	UPROPERTY()
	TObjectPtr<UPCG_TsetDeployPCGToolProperties> Properties;

	UPROPERTY()
	UWorld* TargetWorld = nullptr;

	UPROPERTY()
	FString AssetObjectPath;

	int32 SpawnSequence = 1;
};
