// Copyright Epic Games, Inc. All Rights Reserved.

#include "Tools/PCG_TsetDeployPCGTool.h"

#include "CollisionQueryParams.h"
#include "Engine/Blueprint.h"
#include "Engine/World.h"
#include "InteractiveToolManager.h"
#include "Misc/PackageName.h"
#include "UObject/UObjectGlobals.h"
#include "UObject/UnrealType.h"

void UPCG_TsetDeployPCGToolProperties::Deploy()
{
	bDeployArmed = true;
	if (OwnerTool.IsValid())
	{
		OwnerTool->SetDeployArmed(true);
	}
}

void UPCG_TsetDeployPCGToolProperties::CancelDeploy()
{
	bDeployArmed = false;
	if (OwnerTool.IsValid())
	{
		OwnerTool->SetDeployArmed(false);
	}
}

void UPCG_TsetDeployPCGToolProperties::SetOwnerTool(UPCG_TsetDeployPCGTool* InOwnerTool)
{
	OwnerTool = InOwnerTool;
}

UInteractiveTool* UPCG_TsetDeployPCGToolBuilder::BuildTool(const FToolBuilderState& SceneState) const
{
	UObject* ToolOuter = IsValid(SceneState.ToolManager) ? static_cast<UObject*>(SceneState.ToolManager) : GetTransientPackage();
	UPCG_TsetDeployPCGTool* NewTool = NewObject<UPCG_TsetDeployPCGTool>(
		ToolOuter,
		UPCG_TsetDeployPCGTool::StaticClass());
	NewTool->SetWorld(SceneState.World);
	NewTool->SetAssetObjectPath(AssetObjectPath);
	return NewTool;
}

void UPCG_TsetDeployPCGTool::SetWorld(UWorld* InWorld)
{
	TargetWorld = InWorld;
}

void UPCG_TsetDeployPCGTool::SetAssetObjectPath(const FString& InAssetObjectPath)
{
	AssetObjectPath = InAssetObjectPath;
}

void UPCG_TsetDeployPCGTool::SetDeployArmed(bool bInDeployArmed)
{
	if (Properties)
	{
		Properties->bDeployArmed = bInDeployArmed;
	}
}

void UPCG_TsetDeployPCGTool::Setup()
{
	USingleClickTool::Setup();

	Properties = NewObject<UPCG_TsetDeployPCGToolProperties>(this);
	Properties->AssetObjectPath = AssetObjectPath;
	Properties->SetOwnerTool(this);
	AddToolPropertySource(Properties);
}

void UPCG_TsetDeployPCGTool::OnClicked(const FInputDeviceRay& ClickPos)
{
	if (!Properties || !Properties->bDeployArmed || !TargetWorld)
	{
		return;
	}

	const FVector RayStart = ClickPos.WorldRay.Origin;
	const FVector RayEnd = ClickPos.WorldRay.PointAt(10000000.0f);
	FHitResult HitResult;
	const FCollisionObjectQueryParams QueryParams(FCollisionObjectQueryParams::AllObjects);
	if (TargetWorld->LineTraceSingleByObjectType(HitResult, RayStart, RayEnd, QueryParams))
	{
		if (DeployAtLocation(HitResult.ImpactPoint))
		{
			Properties->bDeployArmed = false;
		}
	}
}

bool UPCG_TsetDeployPCGTool::DeployAtLocation(const FVector& WorldLocation)
{
	if (!TargetWorld || AssetObjectPath.IsEmpty() || !Properties)
	{
		return false;
	}

	UObject* AssetObject = LoadObject<UObject>(nullptr, *AssetObjectPath);
	if (!AssetObject)
	{
		return false;
	}

	const FTransform SpawnTransform = BuildSpawnTransform(WorldLocation);

	if (UBlueprint* BlueprintAsset = Cast<UBlueprint>(AssetObject))
	{
		UClass* GeneratedClass = BlueprintAsset->GeneratedClass;
		if (GeneratedClass && GeneratedClass->IsChildOf(AActor::StaticClass()))
		{
			AActor* SpawnedActor = TargetWorld->SpawnActorDeferred<AActor>(GeneratedClass, SpawnTransform);
			if (!SpawnedActor)
			{
				return false;
			}

			ApplyBlueprintParameters(SpawnedActor);
			SpawnedActor->FinishSpawning(SpawnTransform);
			AssignSpawnedActorLabel(SpawnedActor);
			return true;
		}
	}

	if (UClass* ActorClass = Cast<UClass>(AssetObject))
	{
		if (ActorClass->IsChildOf(AActor::StaticClass()))
		{
			AActor* SpawnedActor = TargetWorld->SpawnActorDeferred<AActor>(ActorClass, SpawnTransform);
			if (!SpawnedActor)
			{
				return false;
			}

			ApplyBlueprintParameters(SpawnedActor);
			SpawnedActor->FinishSpawning(SpawnTransform);
			AssignSpawnedActorLabel(SpawnedActor);
			return true;
		}
	}

	return false;
}

void UPCG_TsetDeployPCGTool::ApplyBlueprintParameters(AActor* SpawnedActor) const
{
	if (!SpawnedActor || !Properties || Properties->BoolParameterName.IsNone())
	{
		return;
	}

	if (FBoolProperty* BoolProperty = FindFProperty<FBoolProperty>(SpawnedActor->GetClass(), Properties->BoolParameterName))
	{
		BoolProperty->SetPropertyValue_InContainer(SpawnedActor, Properties->bBoolParameterValue);
	}
}

void UPCG_TsetDeployPCGTool::AssignSpawnedActorLabel(AActor* SpawnedActor)
{
	if (!SpawnedActor)
	{
		return;
	}

	FString BaseName = FPackageName::ObjectPathToObjectName(AssetObjectPath);
	if (BaseName.IsEmpty())
	{
		BaseName = TEXT("PCG_Deployed");
	}

	const FString NumberedLabel = FString::Printf(TEXT("%s_%03d"), *BaseName, SpawnSequence++);

#if WITH_EDITOR
	SpawnedActor->SetActorLabel(NumberedLabel);
#endif
}

FTransform UPCG_TsetDeployPCGTool::BuildSpawnTransform(const FVector& WorldLocation) const
{
	const FVector Location = WorldLocation + (Properties ? Properties->SpawnOffset : FVector::ZeroVector);
	const FRotator Rotation = Properties ? Properties->SpawnRotation : FRotator::ZeroRotator;
	const FVector Scale = Properties ? Properties->SpawnScale : FVector(1.0, 1.0, 1.0);
	return FTransform(Rotation, Location, Scale);
}
