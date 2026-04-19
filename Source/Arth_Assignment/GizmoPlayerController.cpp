// Fill out your copyright notice in the Description page of Project Settings.


#include "GizmoPlayerController.h"
#include "../Arth_Assignment/GizmoManager.h"


void AGizmoPlayerController::BeginPlay()
{
	Super::BeginPlay();

	bShowMouseCursor = true;
	bEnableClickEvents = true;
	bEnableMouseOverEvents = true;

	if (!GizmoManagerClass)
	{
		GizmoManagerClass = AGizmoManager::StaticClass();
	}

	UE_LOG(LogTemp, Warning, TEXT("GizmoPlayerController Active"));
	// spawn gizmo manager
	GizmoManager = GetWorld()->SpawnActor<AGizmoManager>(GizmoManagerClass,FVector::ZeroVector,FRotator::ZeroRotator);
}

void AGizmoPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	InputComponent->BindAction("Left Click",IE_Pressed,this,&AGizmoPlayerController::HandleClick);
	InputComponent->BindAction("Left Click",IE_Released,this,&AGizmoPlayerController::HandleRelease);
}

void AGizmoPlayerController::HandleClick()
{
	if (!GizmoManager) { return; }

	// trace channel for Gizmo
	// deproject and trace
	FVector WorldLoc;
	FVector WorldDir;

	bool bTraceToActor = DeprojectMousePositionToWorld(WorldLoc, WorldDir);
	if (!bTraceToActor) { return; }

	// world pos becomes start and end is start + dir
	FVector TraceStart = WorldLoc;
	FVector TraceEnd = TraceStart + (WorldDir * 10000.f);
	
	FHitResult Hit;
	// collision params, ignore def pawn
	FCollisionQueryParams Params;
	Params.bTraceComplex = false;
	Params.AddIgnoredActor(GetPawn()); 
	Params.AddIgnoredActor(GizmoManager);

	bool bHit = GetWorld()->LineTraceSingleByChannel(Hit,TraceStart,TraceEnd,ECC_GameTraceChannel1,Params);

	// get hit actor and comp
	AActor* HitActor = Hit.GetActor();
	UPrimitiveComponent* HitComponent = Hit.GetComponent();

	if (HitActor)
	{
		if (HitActor == GizmoManager->GetCurrentGizmo())
		{
			if (!HitComponent) { return; }
			GizmoManager->BeginCurrentGizmoDrag(HitComponent);
		}
		else 
		{
			GizmoManager->SelectActor(HitActor);
		}
		GEngine->AddOnScreenDebugMessage(-1, 1.f, FColor::Orange, Hit.GetActor()->GetName());
		GEngine->AddOnScreenDebugMessage(-1, 1.f, FColor::Orange, Hit.GetComponent()->GetName());
	}
	else
	{
		GizmoManager->ClearSelection();
	}
}

void AGizmoPlayerController::HandleRelease()
{
	if (GizmoManager)
	{
		GizmoManager->EndCurrentGizmoDrag();
	}
}
