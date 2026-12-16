#include "INTERACTABLES/SOFSpaceship.h"
#include "Components/StaticMeshComponent.h"

ASOFSpaceship::ASOFSpaceship()
{
	VehicleType = ESOFVehicleType::Spaceship;
	InteractionPrompt = FText::FromString(TEXT("Enter Spaceship"));
}

void ASOFSpaceship::BeginPlay()
{
	Super::BeginPlay();
	BuildShip();
}

void ASOFSpaceship::AddModule(FIntVector GridPosition, TSoftObjectPtr<UStaticMesh> Mesh)
{
	if (GridPosition.X < GridMin || GridPosition.X > GridMax ||
		GridPosition.Y < GridMin || GridPosition.Y > GridMax ||
		GridPosition.Z < GridMin || GridPosition.Z > GridMax)
	{
		UE_LOG(LogTemp, Warning, TEXT("SOF: Module position out of range: %s"), *GridPosition.ToString());
		return;
	}

	Modules.Add(GridPosition, Mesh);
}

void ASOFSpaceship::BuildShip()
{
	// Alte Module entfernen
	for (UStaticMeshComponent* Comp : ModuleComponents)
	{
		if (Comp) Comp->DestroyComponent();
	}
	ModuleComponents.Empty();

	const float ModuleSize = 100.f; // 1 Einheit = 100cm

	for (const auto& Pair : Modules)
	{
		const FIntVector& GridPos = Pair.Key;
		TSoftObjectPtr<UStaticMesh> SoftMesh = Pair.Value;

		if (UStaticMesh* Mesh = SoftMesh.LoadSynchronous())
		{
			UStaticMeshComponent* NewComp = NewObject<UStaticMeshComponent>(this);
			NewComp->SetStaticMesh(Mesh);
			NewComp->SetupAttachment(GetRootComponent());
			NewComp->SetRelativeLocation(FVector(GridPos) * ModuleSize);
			NewComp->RegisterComponent();

			ModuleComponents.Add(NewComp);
		}
	}

	UE_LOG(LogTemp, Log, TEXT("SOF: Spaceship built with %d modules"), ModuleComponents.Num());
}