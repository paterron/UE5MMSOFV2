#include "INTERACTABLES/SOFElevator.h"

ASOFElevator::ASOFElevator()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ASOFElevator::BeginPlay()
{
	Super::BeginPlay();
	StartLocation = GetActorLocation();
	TargetLocation = StartLocation;
}

void ASOFElevator::OnInteract_Implementation(AActor* Interactor)
{
	if (bIsMoving) return;

	// Einfach zwischen Etage 0 und 1 wechseln
	TargetFloor = (CurrentFloor == 0) ? 1 : 0;
	bIsMoving = true;

	TargetLocation = StartLocation + FVector(0.f, 0.f, TargetFloor * FloorHeight);

	InteractionPrompt = FText::FromString(TargetFloor == 0 ? TEXT("Go Up") : TEXT("Go Down"));

	UE_LOG(LogTemp, Log, TEXT("SOF: Elevator moving to floor %d"), TargetFloor);
}

void ASOFElevator::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bIsMoving) return;

	FVector Current = GetActorLocation();
	FVector NewLocation = FMath::VInterpTo(Current, TargetLocation, DeltaTime, MoveSpeed / 100.f);
	SetActorLocation(NewLocation);

	if (FVector::Dist(NewLocation, TargetLocation) < 5.f)
	{
		SetActorLocation(TargetLocation);
		CurrentFloor = TargetFloor;
		bIsMoving = false;

		InteractionPrompt = FText::FromString(CurrentFloor == 0 ? TEXT("Go Up") : TEXT("Go Down"));
		UE_LOG(LogTemp, Log, TEXT("SOF: Elevator arrived at floor %d"), CurrentFloor);
	}
}