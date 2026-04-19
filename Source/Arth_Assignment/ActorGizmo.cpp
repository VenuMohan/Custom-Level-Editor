// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorGizmo.h"

// Sets default values
AActorGizmo::AActorGizmo()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	bInteractionEnabled = true;
	SelectedActor = nullptr;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	// Axis Components
	XAxis = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("XAxis"));
	YAxis = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("YAxis"));
	ZAxis = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ZAxis"));

	XAxis->SetupAttachment(Root);
	YAxis->SetupAttachment(Root);
	ZAxis->SetupAttachment(Root);

	// Load Engine Cylinder Mesh
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Arrow"));

	if (CylinderMesh.Succeeded())
	{
		XAxis->SetStaticMesh(CylinderMesh.Object);
		YAxis->SetStaticMesh(CylinderMesh.Object);
		ZAxis->SetStaticMesh(CylinderMesh.Object);
	}

	// Basic transform for axis look
	SetupAxis(XAxis, FLinearColor::Red, FRotator(0.f, 0.f, 90.f));
	SetupAxis(YAxis, FLinearColor::Green, FRotator(0.f, 0.f, 0.f));
	SetupAxis(ZAxis, FLinearColor::Blue, FRotator(90.f, 0.f, 0.f));
}

void AActorGizmo::AttachToActor(AActor* Target)
{
	// move gizmo to selected actor
	SelectedActor = Target;

	if (!Target)
	{
		SetActorHiddenInGame(true);
		return;
	}

	SetActorHiddenInGame(false);
	SetActorLocation(Target->GetActorLocation());
	SetActorRotation(Target->GetActorRotation());
	SetActorScale3D(FVector(0.5f));
}

void AActorGizmo::SetInteractionEnabled(bool bEnabled)
{
	bInteractionEnabled = bEnabled;
	EnableAxisCollision(bEnabled);
}

EGizmoAxis AActorGizmo::GetAxisFromComponent(UPrimitiveComponent* HitComponent) const
{
	if (HitComponent == XAxis)
		return EGizmoAxis::X;

	if (HitComponent == YAxis)
		return EGizmoAxis::Y;

	if (HitComponent == ZAxis)
		return EGizmoAxis::Z;

	return EGizmoAxis::None;
}

void AActorGizmo::BeginDrag(UPrimitiveComponent* HitComponent)
{
	if (!HitComponent || !SelectedActor) { return; }

	if (HitComponent == XAxis)
	{
		ActiveAxis = EGizmoAxis::X;
	}
	else if (HitComponent == YAxis)
	{
		ActiveAxis = EGizmoAxis::Y;
	}
	else if (HitComponent == ZAxis)
	{
		ActiveAxis = EGizmoAxis::Z;
	}
	else
	{
		return;
	}

	bDragged = true;

	// actor init loc
	ActorStartLoc = SelectedActor->GetActorLocation();

	// mouse intersection point wrt selected actor
	DragStartWorldPoint = GetMouseIntersectionPoint();
}

void AActorGizmo::EndDrag()
{
	bDragged = false;
	ActiveAxis = EGizmoAxis::None;
}

FVector AActorGizmo::GetMouseIntersectionPoint()
{
	APlayerController* PC = GetWorld()->GetFirstPlayerController();

	FVector WorldOrigin;
	FVector WorldDirection;

	// get world pos and dir of mouse point 
	PC->DeprojectMousePositionToWorld(WorldOrigin, WorldDirection);

	// get plane and its normal
	FVector PlaneOrigin = GetActorLocation();
	FVector PlaneNormal = PC->PlayerCameraManager->GetCameraRotation().Vector();

	FVector RayPlaneIntersection = FMath::LinePlaneIntersection
	(
		WorldOrigin,
		WorldOrigin + WorldDirection * 10000.f,
		PlaneOrigin,
		PlaneNormal
	);

	return RayPlaneIntersection;
}

// Called when the game starts or when spawned
void AActorGizmo::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AActorGizmo::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!SelectedActor) { return; }

	if (!bDragged)
	{
		// not pushing via mouse
		SetActorLocation(SelectedActor->GetActorLocation());
		SetActorRotation(SelectedActor->GetActorRotation());
	}

	// Follow selected actor
	SetActorLocation(SelectedActor->GetActorLocation());

	// get camera
	APlayerCameraManager* Cam = GetWorld()->GetFirstPlayerController()->PlayerCameraManager;
	if (!Cam) { return; }

	// scale wrt camera
	float CamDistance = FVector::Distance(GetActorLocation(),Cam->GetCameraLocation());
	float Scale = CamDistance * 0.002f;
	Scale = FMath::Clamp(Scale, 0.2f, 5.0f);

	SetActorScale3D(FVector(Scale));

	// dragging
	if (!bDragged) { return; }

	// current mouse world intersction point 
	FVector CurrentPoint = GetMouseIntersectionPoint();

	// delta is dir relative to original start point
	FVector Delta = CurrentPoint - DragStartWorldPoint;

	FVector AxisVector;
	// get active axis
	// get local vector dir
	switch (ActiveAxis)
	{
	case EGizmoAxis::X:
		AxisVector = GetActorForwardVector();
		break;

	case EGizmoAxis::Y:
		AxisVector = GetActorRightVector();
		break;

	case EGizmoAxis::Z:
		AxisVector = GetActorUpVector();
		break;

	default:
		return;
	}

	// dot product of current axis and dir 
	float Distance = FVector::DotProduct(Delta, AxisVector);

	// new loc of actor
	FVector NewLocation = ActorStartLoc + AxisVector * Distance;
	SelectedActor->SetActorLocation(NewLocation);


}

void AActorGizmo::SetupAxis(UStaticMeshComponent* AxisComp, const FLinearColor& Color, const FRotator& Rotation)
{
	// rotation & scale wrt parent
	AxisComp->SetRelativeRotation(Rotation);
	AxisComp->SetRelativeScale3D(FVector(0.1f, 0.1f, 2.0f));

	// set to not collide with world objects
	AxisComp->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	AxisComp->SetCollisionResponseToAllChannels(ECR_Ignore);
	AxisComp->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	AxisComp->SetGenerateOverlapEvents(false);
}

void AActorGizmo::EnableAxisCollision(bool bEnable)
{
	ECollisionEnabled::Type Type =
		bEnable ? ECollisionEnabled::QueryOnly
		: ECollisionEnabled::NoCollision;

	XAxis->SetCollisionEnabled(Type);
	YAxis->SetCollisionEnabled(Type);
	ZAxis->SetCollisionEnabled(Type);
}

