// Space Opera Framework (SOF)
// copyright Froschzeichen_paterron
//
// Developed with assistance from Grok (xAI)

#include "INTERACTABLES/SOFDoor.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

#include "INTERACTABLES/SOFInteractableActor.h"
#include "DATA/SOFInteractableDefinition.h"
#include "DATA/SOFDoorDefinition.h"

ASOFDoor::ASOFDoor()
{
	PrimaryActorTick.bCanEverTick = true;

	// Mesh erstellen
	DoorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DoorMesh"));
	RootComponent = DoorMesh;

	DoorMesh->SetMobility(EComponentMobility::Movable);

	// Test
	// Standard-Mesh (Cube)
	/*static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (MeshAsset.Succeeded())
	{
		DoorMesh->SetStaticMesh(MeshAsset.Object);
		DoorMesh->SetRelativeScale3D(FVector(0.2f, 1.0f, 2.0f)); // Tür-Form
	}*/

	// Mesh im Constructor setzen
	/*static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (MeshAsset.Succeeded())
	{
		DoorMesh->SetStaticMesh(MeshAsset.Object);
		DoorMesh->SetRelativeScale3D(FVector(0.2f, 1.2f, 2.2f));
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("SOF: Cube mesh not found!"));
	}*/

}

void ASOFDoor::BeginPlay()
{
	Super::BeginPlay();
	//ClosedRotation = GetActorRotation();
	//TargetRotation = ClosedRotation;
	ClosedRotation = DoorMesh ? DoorMesh->GetRelativeRotation() : GetActorRotation();
	TargetRotation = ClosedRotation;

	if(DoorMesh)
	{
		DoorMesh->SetMobility(EComponentMobility::Movable);
	}

	// Mesh zur Laufzeit laden
	if (DoorMesh && !DoorMesh->GetStaticMesh())
	{
		UStaticMesh* Cube = LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube"));
		if (Cube)
		{
			DoorMesh->SetStaticMesh(Cube);
			DoorMesh->SetRelativeScale3D(FVector(0.2f, 1.2f, 2.2f));
			UE_LOG(LogTemp, Log, TEXT("SOF: Door mesh set"));
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("SOF: Failed to load Cube mesh"));
		}
	}
}

void ASOFDoor::OnInteract_Implementation(AActor* Interactor)
{
	/*bIsOpen = !bIsOpen;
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

	// Timer
	//GetWorld()->GetTimerManager().ClearTimer(DoorTimerHandle);
	//GetWorld()->GetTimerManager().SetTimer(DoorTimerHandle, this, &ASOFDoor::UpdateDoorRotation, 0.016f, true);
	//GetWorld()->GetTimerManager().SetTimer(DoorTimerHandle, this, &ASOFDoor::Tick, 0.016f, true);

	UE_LOG(LogTemp, Log, TEXT("SOF: Door %s is now %s"), *GetName(), bIsOpen ? TEXT("open") : TEXT("closed"));
	*/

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
	/*Super::Tick(DeltaTime);

	if (!bIsMoving) return;

	FRotator Current = GetActorRotation();
	FRotator NewRotation = FMath::RInterpTo(Current, TargetRotation, DeltaTime, OpenSpeed);
	SetActorRotation(NewRotation);

	if (NewRotation.Equals(TargetRotation, 1.f))
	{
		bIsMoving = false;
	}*/

	Super::Tick(DeltaTime);

	if (!bIsMoving || !DoorMesh) return;

	FRotator Current = DoorMesh->GetRelativeRotation();
	FRotator NewRotation = FMath::RInterpTo(Current, TargetRotation, DeltaTime, OpenSpeed);

	DoorMesh->SetRelativeRotation(NewRotation);

	if (NewRotation.Equals(TargetRotation, 1.f))
	{
		bIsMoving = false;
		UE_LOG(LogTemp, Log, TEXT("SOF: Door finished moving"));
	}
}

void ASOFDoor::InitializeFromDefinition_Implementation(USOFInteractableDefinition* Definition)
{
	Super::InitializeFromDefinition_Implementation(Definition);

	if (USOFDoorDefinition* DoorDef = Cast<USOFDoorDefinition>(Definition))
	{
		if (!DoorDef->DoorMesh.IsNull())
		{
			if (UStaticMesh* LoadedMesh = DoorDef->DoorMesh.LoadSynchronous())
			{
				DoorMesh->SetStaticMesh(LoadedMesh);
			}
		}

		OpenAngle = DoorDef->OpenAngle;
		OpenSpeed = DoorDef->OpenSpeed;
	}

	//if (!Definition) return;

	//if (!Definition->Mesh.IsNull())
	/*if (!DoorMesh.IsNull())
	{
		//if (UStaticMesh* LoadedMesh = Definition->Mesh.LoadSynchronous())
		if (UStaticMesh* LoadedMesh = DoorMesh.LoadSynchronous())
		{
			DoorMesh->SetStaticMesh(LoadedMesh);
		}
	}*/

	//OpenAngle = Definition->OpenAngle;
	//OpenSpeed = Definition->OpenSpeed;

	UE_LOG(LogTemp, Log, TEXT("SOF: Door '%s' initialized (Angle=%.1f, Speed=%.1f)"),
		*Definition->InteractableId.ToString(), OpenAngle, OpenSpeed);
}

/*
void ASOFDoor::CustomizeInteractionEventData(const FGameplayTag& InteractionEventTag, FGameplayEventData& InOutEventData)
{
	Super::CustomizeInteractionEventData(InteractionEventTag, InOutEventData);

	// Eigene Logik auslösen
	OnInteract(Cast<AActor>(InOutEventData.Instigator));
}*/