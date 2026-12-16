#pragma once

#include "CoreMinimal.h"
#include "INTERACTABLES/SOFInteractableActor.h"
#include "SOFVehicle.generated.h"

UENUM(BlueprintType)
enum class ESOFVehicleType : uint8
{
	Car,
	Boat,
	Spaceship
};

UCLASS()
class SPACEOPERAFRAMEWORK_API ASOFVehicle : public ASOFInteractableActor
{
	GENERATED_BODY()

public:
	ASOFVehicle();

	virtual void OnInteract_Implementation(AActor* Interactor) override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Vehicle")
	ESOFVehicleType VehicleType = ESOFVehicleType::Car;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Vehicle")
	float MaxSpeed = 1200.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Vehicle")
	bool bIsOccupied = false;

protected:
	virtual void BeginPlay() override;
};