// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GizmoManager.generated.h"

class AActorGizmo;

//struct PrimtiveMatStr
//{
//	UPrimitiveComponent* PrimitiveComp;
//	TArray<UMaterialInterface> 
//};

UCLASS(Blueprintable)
class ARTH_ASSIGNMENT_API AGizmoManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AGizmoManager();

	// Gizmo Selection 
	void SelectActor(AActor* ActorToSelect);
	void ClearSelection();
	AActor* GetSelectedActor() { return SelectedActor; }

	void ApplyHighlights(AActor* Actor);
	void RemoveHighlights(AActor* Actor);

	// Gizmo Interaction
	void SetGizmoInteractionEnabled(bool);
	void BeginCurrentGizmoDrag(UPrimitiveComponent* HitComponent);
	void EndCurrentGizmoDrag();

	AActor* GetCurrentGizmo() const { return (AActor*)CurrentGizmo; }

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// Currently selected actor
	UPROPERTY()
	TObjectPtr<AActor> SelectedActor;

	// Runtime spawned gizmo
	UPROPERTY()
	TObjectPtr<class AActorGizmo> CurrentGizmo;

	UPROPERTY(EditAnywhere, Category = "Highlight")
	float HighLightStrVal = 0.6f;

	UPROPERTY(EditAnywhere, Category = "Highlight")
	FColor HighLightClr = FColor::Orange;

	UPROPERTY(EditDefaultsOnly, Category = "Gizmo Actor")
	TSubclassOf<AActorGizmo> GizmoClass;
	
	// map to store primitives and their original materials
	TMap<UPrimitiveComponent*, TArray<UMaterialInterface*>> OriginalMaterials;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:

	void SpawnGizmo();
	void DestroyGizmo();

};
