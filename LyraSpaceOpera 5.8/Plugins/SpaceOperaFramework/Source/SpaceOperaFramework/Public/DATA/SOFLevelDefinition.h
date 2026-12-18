// Space Opera Framework (SOF)
// copyright Froschzeichen_paterron

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "SOFLevelDefinition.generated.h"

class USOFNpcDefinition;
class USOFInteractableDefinition;

USTRUCT(BlueprintType)
struct FSOFSpawnPoint
{
    GENERATED_BODY()

    /** Optionaler Marker-Name im Level (TargetPoint, PlayerStart etc.) */
    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FName MarkerName;

    /** Direkte Position (wird verwendet, wenn MarkerName leer ist oder nicht gefunden wird) */
    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FVector Location = FVector::ZeroVector;

    /** Direkte Rotation */
    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FRotator Rotation = FRotator::ZeroRotator;

    /** Optional: Tag, der am Marker gesucht wird */
    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FName MarkerTag;
};

UCLASS(BlueprintType)
class SPACEOPERAFRAMEWORK_API USOFLevelDefinition : public UPrimaryDataAsset
{
    GENERATED_BODY()

public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Level")
    FName LevelId;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Level")
    FText DisplayName;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Level")
    FText Description;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Level")
    TSoftObjectPtr<UWorld> Level;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Level")
    TSoftObjectPtr<UTexture2D> Icon;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tags")
    TArray<FName> Tags;


    // NPCs, die in diesem Level gespawnt werden sollen
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Level|Spawns")
    TArray<TSoftObjectPtr<USOFNpcDefinition>> NPCs;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Level|Spawns")
    TArray<FSOFSpawnPoint> NpcSpawnPoints;

    // Interactables (Terminals, Türen etc.)
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Level|Spawns")
    TArray<TSoftObjectPtr<USOFInteractableDefinition>> Interactables;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Level|Spawns")
    TArray<FSOFSpawnPoint> InteractableSpawnPoints;


    // Optional: Namen der Spawn-Marker im Level (PlayerStart, TargetPoint etc.)
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Level|Spawns")
    TArray<FName> NpcSpawnMarkers;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Level|Spawns")
    TArray<FName> InteractableSpawnMarkers;


    // In USOFLevelDefinition:
    //UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawns")
    //TArray<FSOFInteractableSpawn> InteractableSpawns;


    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF")
    bool bIsPlanet = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF")
    FVector StreamingOffset = FVector::ZeroVector;


    virtual FPrimaryAssetId GetPrimaryAssetId() const override
    {
        return FPrimaryAssetId("SOFLevel", LevelId);
    }
};