#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "SOFInteractableDefinition.generated.h"

UENUM(BlueprintType)
enum class ESOFInteractableType : uint8
{
	Door,
	Elevator,
	Terminal,
	Vehicle,
	Spaceship
};

UCLASS(BlueprintType)
class SPACEOPERAFRAMEWORK_API USOFInteractableDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF")
	FName InteractableId;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF")
	ESOFInteractableType InteractableType = ESOFInteractableType::Door;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF")
	TSoftClassPtr<AActor> ActorClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF")
	FText DisplayName;

	// Optional: Zusätzliche Daten (z. B. für Spaceship-Module)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Spaceship")
	TMap<FIntVector, TSoftObjectPtr<UStaticMesh>> SpaceshipModules;

	// Position
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawn")
	FVector SpawnLocation = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawn")
	FRotator SpawnRotation = FRotator::ZeroRotator;
};