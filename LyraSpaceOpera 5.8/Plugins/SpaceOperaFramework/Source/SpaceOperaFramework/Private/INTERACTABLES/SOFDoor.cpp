#include "INTERACTABLES/SOFDoor.h"

ASOFDoor::ASOFDoor()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ASOFDoor::BeginPlay()
{
	Super::BeginPlay();
	ClosedRotation = GetActorRotation();
	TargetRotation = ClosedRotation;
}

void ASOFDoor::OnInteract_Implementation(AActor* Interactor)
{
	bIsOpen = !bIsOpen;
	bIsMoving = true;

	if (bIsOpen)
	{
		TargetRotation = ClosedRotation + FRotator(0.f, OpenAngle, 0.f);
		InteractionPrompt = FText::FromString(TEXT("Close"));
	}
	else
	{
		TargetRotation = ClosedRotation;
		InteractionPrompt = FText::FromString(TEXT("Open"));
	}

	UE_LOG(LogTemp, Log, TEXT("SOF: Door %s is now %s"), *GetName(), bIsOpen ? TEXT("open") : TEXT("closed"));
}

void ASOFDoor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bIsMoving) return;

	FRotator Current = GetActorRotation();
	FRotator NewRotation = FMath::RInterpTo(Current, TargetRotation, DeltaTime, OpenSpeed);
	SetActorRotation(NewRotation);

	if (NewRotation.Equals(TargetRotation, 1.f))
	{
		bIsMoving = false;
	}
}