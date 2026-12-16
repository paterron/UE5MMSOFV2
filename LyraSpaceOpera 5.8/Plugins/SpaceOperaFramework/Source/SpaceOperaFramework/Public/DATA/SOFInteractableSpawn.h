#pragma once

#include "CoreMinimal.h"
#include "SOFInteractableSpawn.generated.h"

USTRUCT(BlueprintType)
struct FSOFInteractableSpawn
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName InteractableId;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector Location = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FRotator Rotation = FRotator::ZeroRotator;
};