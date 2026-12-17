#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "SOFLevelDefinition.generated.h"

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


    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF")
    bool bIsPlanet = false;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF")
    FVector StreamingOffset = FVector::ZeroVector;


    virtual FPrimaryAssetId GetPrimaryAssetId() const override
    {
        return FPrimaryAssetId("SOFLevel", LevelId);
    }
};