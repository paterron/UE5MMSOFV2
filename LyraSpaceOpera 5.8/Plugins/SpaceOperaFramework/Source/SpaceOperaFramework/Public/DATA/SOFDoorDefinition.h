#pragma once

#include "CoreMinimal.h"
#include "DATA/SOFInteractableDefinition.h"
#include "SOFDoorDefinition.generated.h"

UCLASS()
class SPACEOPERAFRAMEWORK_API USOFDoorDefinition : public USOFInteractableDefinition
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Door")
	TSoftObjectPtr<UStaticMesh> DoorMesh;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Door")
	float OpenAngle = 90.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Door")
	float OpenSpeed = 2.f;
};