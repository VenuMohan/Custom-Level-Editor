// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ActorGizmo.generated.h"

UENUM()
enum class EGizmoAxis : uint8
{
	X,
	Y,
	Z,
	None
};

UCLASS(Blueprintable)
class ARTH_ASSIGNMENT_API AActorGizmo : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AActorGizmo();

	void AttachToActor(AActor* Target);
	void SetInteractionEnabled(bool bEnabled);

	EGizmoAxis GetAxisFromComponent(UPrimitiveComponent* HitComponent) const;

	void BeginDrag(UPrimitiveComponent* HitComponent);
	void EndDrag();

	FVector GetMouseIntersectionPoint();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UStaticMeshComponent> XAxis;

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UStaticMeshComponent> YAxis;

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UStaticMeshComponent> ZAxis;

	UPROPERTY()
	TObjectPtr<AActor> SelectedActor;

	bool bInteractionEnabled;

	// dragging an actor on an axis
	EGizmoAxis ActiveAxis = EGizmoAxis::None;
	bool bDragged;
	FVector DragStartWorldPoint;
	FVector ActorStartLoc;

	UFUNCTION()
	void SetupAxis(UStaticMeshComponent* AxisComp,const FLinearColor& Color,const FRotator& Rotation);

	UFUNCTION()
	void EnableAxisCollision(bool bEnable);
};
