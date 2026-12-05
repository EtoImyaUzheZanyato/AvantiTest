// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "FuelTankComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(
	FOnFuelChanged,
	float,
	NewFuelLiters
);


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class AVANTITEST_API UFuelTankComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UFuelTankComponent();

	UFUNCTION(BlueprintPure, Category = "Fuel")
	float GetCurrentLiters() const;

	UFUNCTION(BlueprintCallable, Category = "Fuel")
	float ConsumeFuel(float RequestedLiters);

	UPROPERTY(BlueprintAssignable, Category = "Fuel")
	FOnFuelChanged OnFuelChanged;

	UFUNCTION(BlueprintCallable, Category = "Fuel")
	void Refuel();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fuel", meta = (ClampMin = "0.0"))
	float CapacityLiters = 10.0f;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Fuel", meta = (ClampMin = "0.0"))
	float InitialFuelLiters = 10.0f;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	
private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Fuel", meta = (AllowPrivateAccess = "true"))
	float CurrentFuelLiters = 0.0f;
};
