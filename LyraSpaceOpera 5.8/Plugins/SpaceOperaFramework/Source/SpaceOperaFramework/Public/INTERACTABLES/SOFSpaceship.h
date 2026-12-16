#pragma once

#include "CoreMinimal.h"
#include "INTERACTABLES/SOFVehicle.h"
#include "SOFSpaceship.generated.h"

UCLASS()
class SPACEOPERAFRAMEWORK_API ASOFSpaceship : public ASOFVehicle
{
	GENERATED_BODY()

public:
	ASOFSpaceship();

	// Modul-Grid: -5 bis +5 in X/Y/Z (11x11x11)
	static constexpr int32 GridMin = -5;
	static constexpr int32 GridMax = 5;
	static constexpr int32 GridSize = 11;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SOF|Spaceship")
	TMap<FIntVector, TSoftObjectPtr<UStaticMesh>> Modules;

	UFUNCTION(BlueprintCallable, Category = "SOF|Spaceship")
	void AddModule(FIntVector GridPosition, TSoftObjectPtr<UStaticMesh> Mesh);

	UFUNCTION(BlueprintCallable, Category = "SOF|Spaceship")
	void BuildShip();

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> ModuleComponents;
};