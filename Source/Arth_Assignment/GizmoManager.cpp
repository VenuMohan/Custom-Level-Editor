// Fill out your copyright notice in the Description page of Project Settings.


#include "GizmoManager.h"
#include "../Arth_Assignment/ActorGizmo.h"

// Sets default values
AGizmoManager::AGizmoManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	static ConstructorHelpers::FClassFinder<AActorGizmo> GizmoBPClass(TEXT("/Game/Blueprints/BP_ActorGizmo"));

	if (GizmoBPClass.Succeeded())
	{
		GizmoClass = GizmoBPClass.Class;
	}
}

void AGizmoManager::SelectActor(AActor* ActorToSelect)
{
	// clicks on already selected actor 
	if (SelectedActor == ActorToSelect) { return; }

	if (SelectedActor)
	{
		// remove highlight from old
		RemoveHighlights(SelectedActor);
	}

	// new selected actor
	SelectedActor = ActorToSelect;

	if (!SelectedActor) { return; }
	ApplyHighlights(SelectedActor);

	// spawn gizmo to the selected
	if (!CurrentGizmo)
	{
		SpawnGizmo();
	}

	if (CurrentGizmo)
	{
		CurrentGizmo->AttachToActor(SelectedActor);
	}
}

void AGizmoManager::ClearSelection()
{
	// remove highlights from selected
	if (SelectedActor)
	{
		RemoveHighlights(SelectedActor);
	}

	SelectedActor = nullptr;

	// destroy gizmo
	if (CurrentGizmo)
	{
		CurrentGizmo->Destroy();
		CurrentGizmo = nullptr;
	}
}

void AGizmoManager::ApplyHighlights(AActor* Actor)
{
	if (!Actor) return;

	// store all primitive comps of acto in an array
	TArray<UPrimitiveComponent*> Components;
	Actor->GetComponents<UPrimitiveComponent>(Components);

	for (UPrimitiveComponent* Comp : Components)
	{
		// get material num
		int32 MatCount = Comp->GetNumMaterials();
		if (MatCount == 0) continue;

		TArray<UMaterialInterface*> StoredMats;

		// get all material interfaces
		for (int32 i = 0; i < MatCount; i++)
		{
			// store original mats in a map
			UMaterialInterface* Original = Comp->GetMaterial(i);
			StoredMats.Add(Original);

			// create dynamic material instance for each mat interface
			UMaterialInstanceDynamic* DMI = Comp->CreateAndSetMaterialInstanceDynamic(i);

			if (DMI)
			{
				DMI->SetScalarParameterValue("HighLightStr", HighLightStrVal);
				DMI->SetVectorParameterValue("HighLightClr", HighLightClr);
			} 
		}

		// add to map
		OriginalMaterials.Add(Comp, StoredMats);
	}
}

void AGizmoManager::RemoveHighlights(AActor* Actor)
{
	if (!Actor) { return; }

	for (auto& pair : OriginalMaterials)
	{
		// get the primitive and mats seperately
		UPrimitiveComponent* PrimitiveComp = pair.Key;
		const TArray<UMaterialInterface*>& Mats = pair.Value;

		for (int32 i = 0; i < Mats.Num(); i++)
		{
			// set back the original mat
			PrimitiveComp->SetMaterial(i, Mats[i]);
		}
	}

	OriginalMaterials.Empty();
}

void AGizmoManager::SetGizmoInteractionEnabled(bool bEnableInteraction)
{
	if (CurrentGizmo)
	{
		CurrentGizmo->SetInteractionEnabled(bEnableInteraction);
	}
}

void AGizmoManager::BeginCurrentGizmoDrag(UPrimitiveComponent* HitComponent)
{
	if (CurrentGizmo)
	{
		CurrentGizmo->BeginDrag(HitComponent);
	}
}

void AGizmoManager::EndCurrentGizmoDrag()
{
	if (CurrentGizmo)
	{
		CurrentGizmo->EndDrag();
	}
}


// Called when the game starts or when spawned
void AGizmoManager::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AGizmoManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AGizmoManager::SpawnGizmo()
{
	UWorld* World = GetWorld();
	if (!World) { return; }

	if (!GizmoClass) { return; }

	CurrentGizmo = World->SpawnActor<AActorGizmo>(GizmoClass,FVector::ZeroVector,FRotator::ZeroRotator);
	UE_LOG(LogTemp, Warning, TEXT("Spawning Gizmo"));
}

void AGizmoManager::DestroyGizmo()
{
	if (CurrentGizmo)
	{
		CurrentGizmo->Destroy();
		CurrentGizmo = nullptr;
	}
}


