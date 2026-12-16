#pragma once

#include "CoreMinimal.h"
#include "INTERACTABLES/SOFInteractableActor.h"
#include "SOFElevator.generated.h"

UCLASS()
class SPACEOPERAFRAMEWORK_API ASOFElevator : public ASOFInteractableActor
{
	GENERATED_BODY()

public:
	ASOFElevator();

	virtual void OnInteract_Implementation(AActor* Interactor) override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Elevator")
	float FloorHeight = 400.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Elevator")
	float MoveSpeed = 150.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Elevator")
	int32 CurrentFloor = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Elevator")
	int32 MaxFloor = 1;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	FVector StartLocation;
	FVector TargetLocation;
	bool bIsMoving = false;
	int32 TargetFloor = 0;
};