// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GizmoPlayerController.generated.h"

class AGizmoManager;

/**
 * 
 */
UCLASS()
class ARTH_ASSIGNMENT_API AGizmoPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:

	/*UFUNCTION()
	void SelectActor();*/

protected:

	virtual void BeginPlay() override;

	virtual void SetupInputComponent() override;

	UFUNCTION()
	void HandleClick();

	UFUNCTION()
	void HandleRelease();

	UPROPERTY()
	TObjectPtr<AGizmoManager> GizmoManager;

	UPROPERTY(EditDefaultsOnly, Category = "Gizmo Manager")
	TSubclassOf<AGizmoManager> GizmoManagerClass;

};
