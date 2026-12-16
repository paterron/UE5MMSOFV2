#pragma once

#include "CoreMinimal.h"
#include "INTERACTABLES/SOFInteractableActor.h"
#include "SOFDoor.generated.h"

UCLASS()
class SPACEOPERAFRAMEWORK_API ASOFDoor : public ASOFInteractableActor
{
	GENERATED_BODY()

public:
	ASOFDoor();

	virtual void OnInteract_Implementation(AActor* Interactor) override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Door")
	bool bIsOpen = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Door")
	float OpenAngle = 90.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Door")
	float OpenSpeed = 2.f;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	FRotator ClosedRotation;
	FRotator TargetRotation;
	bool bIsMoving = false;
};