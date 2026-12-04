// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "EngineSimulationComponent.generated.h"

class UFuelTankComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(
	FOnRunningChanged,
	bool,
	bNewIsRunning
);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(
	FOnLoadChanged,
	float,
	NewLoadPercent
);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(
	FOnTemperatureChanged,
	float,
	NewTemperatureCelsius
);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(
	FOnOverheatChanged,
	bool,
	bNewIsOverheated
);


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class AVANTITEST_API UEngineSimulationComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UEngineSimulationComponent();

	UFUNCTION(BlueprintCallable, category = "Engine")
	void StartEngine();

	UFUNCTION(BlueprintCallable, Category = "Engine")
	void StopEngine();

	UFUNCTION(BlueprintCallable, Category = "Engine")
	void SetLoadPercent(float NewLoadPercent);

	UPROPERTY(BlueprintAssignable, Category = "Engine")
	FOnRunningChanged OnRunningChanged;

	UPROPERTY(BlueprintAssignable, Category = "Engine")
	FOnLoadChanged OnLoadChanged;

	UPROPERTY(BlueprintAssignable, Category = "Engine")
	FOnTemperatureChanged OnTemperatureChanged;

	UPROPERTY(BlueprintAssignable, Category = "Engine")
	FOnOverheatChanged OnOverheatChanged;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Engine|Temperature")
	float InitialTemperatureCelsius = 20.0f;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	UPROPERTY()
	TObjectPtr<UFuelTankComponent> FuelTank = nullptr;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Engine", meta = (AllowPrivateAccess = "true"))
	bool bIsRunning = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Engine", 
		meta = (AllowPrivateAccess = "true", ClampMin = "0.0", ClampMax = "100.0"))
	float LoadPercent = 0.0f;

	UPROPERTY(EditAnywhere, Category = "Engine|Fuel", meta = (ClampMin = "0.0"))
	float FuelConsumptionAtZeroLoad = 0.2f;

	UPROPERTY(EditAnywhere, Category = "Engine|Fuel", meta = (ClampMin = "0.0"))
	float FuelConsumptionAtFullLoad = 1.0f;

	UPROPERTY(EditAnywhere, Category = "Engine|Temperature")
	float MinTemperatureCelsius = 20.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Engine|Temperature", meta = (AllowPrivateAccess = "true"))
	float CurrentTemperatureCelsius = 20.0f;

	UPROPERTY(EditAnywhere, Category = "Engine|Temperature", meta = (ClampMin = "0.0"))
	float MaxHeatingRateCelsiusPerSecond = 10.0f;

	UPROPERTY(EditAnywhere, Category = "Engine|Temperature", meta = (ClampMin = "0.0"))
	float CoolingRateCelsiusPerSecond = 5.0f;

	UPROPERTY(EditAnywhere, Category = "Engine|Temperature")
	float OverheatTemperatureCelsius = 100.0f;

	UPROPERTY(EditAnywhere, Category = "Engine|Temperature")
	float RestartTemperatureCelsius = 80.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Engine|Temperature", meta = (AllowPrivateAccess = "true"))
	bool bIsOverheated = false;
};
