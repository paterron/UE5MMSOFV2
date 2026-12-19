// Space Opera Framework (SOF)
// copyright Froschzeichen_paterron
//
// Developed with assistance from Grok (xAI)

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

	// Position
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawn")
	FVector SpawnLocation = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawn")
	FRotator SpawnRotation = FRotator::ZeroRotator;


	// Door
	//UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Door", meta = (EditCondition = "InteractableType == ESOFInteractableType::Door"))
	//float OpenAngle = 90.f;

	//UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Door", meta = (EditCondition = "InteractableType == ESOFInteractableType::Door"))
	//float OpenSpeed = 2.f;

	// Elevator
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Elevator", meta = (EditCondition = "InteractableType == ESOFInteractableType::Elevator"))
	float ElevatorSpeed = 200.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Elevator", meta = (EditCondition = "InteractableType == ESOFInteractableType::Elevator"))
	TArray<FVector> FloorPositions;

	// Terminal
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Terminal", meta = (EditCondition = "InteractableType == ESOFInteractableType::Terminal"))
	FName LinkedQuestId;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Terminal", meta = (EditCondition = "InteractableType == ESOFInteractableType::Terminal"))
	FText TerminalText;

	// Vehicle / Spaceship
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Vehicle", meta = (EditCondition = "InteractableType == ESOFInteractableType::Vehicle || InteractableType == ESOFInteractableType::Spaceship"))
	float MaxSpeed = 1000.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Vehicle", meta = (EditCondition = "InteractableType == ESOFInteractableType::Vehicle || InteractableType == ESOFInteractableType::Spaceship"))
	float Acceleration = 500.f;

	// Spaceship-Module (bestehend)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Spaceship", meta = (EditCondition = "InteractableType == ESOFInteractableType::Spaceship"))
	TMap<FIntVector, TSoftObjectPtr<UStaticMesh>> SpaceshipModules;

	// Optional: Zusätzliche Daten (z. B. für Spaceship-Module)
	//UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Spaceship")
	//TMap<FIntVector, TSoftObjectPtr<UStaticMesh>> SpaceshipModules;
};