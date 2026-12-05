// Fill out your copyright notice in the Description page of Project Settings.


#include "FuelTankComponent.h"

// Sets default values for this component's properties
UFuelTankComponent::UFuelTankComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}

float UFuelTankComponent::GetCurrentLiters() const
{
	return CurrentFuelLiters;
}

float UFuelTankComponent::ConsumeFuel(float RequestedLiters)
{
	if (!FMath::IsFinite(RequestedLiters) || RequestedLiters <= 0.0f) 
	{
		return 0.0f;
	}

	const float ConsumedLiters = FMath::Min(RequestedLiters, CurrentFuelLiters);
	if (ConsumedLiters > 0.0f) {
		CurrentFuelLiters -= ConsumedLiters;
		OnFuelChanged.Broadcast(CurrentFuelLiters);
	}
	return ConsumedLiters;
}


void UFuelTankComponent::Refuel()
{
	if (CurrentFuelLiters == CapacityLiters)
	{
		return;
	}

	CurrentFuelLiters = CapacityLiters;
	OnFuelChanged.Broadcast(CurrentFuelLiters);
}

// Called when the game starts
void UFuelTankComponent::BeginPlay()
{
	Super::BeginPlay();

	if (!FMath::IsFinite(CapacityLiters))
	{
		CapacityLiters = 10.0f;
	}

	if (!FMath::IsFinite(InitialFuelLiters))
	{
		InitialFuelLiters = 10.0f;
	}

	CapacityLiters = FMath::Max(0.0f, CapacityLiters);
	InitialFuelLiters = FMath::Max(0.0f, InitialFuelLiters);
	
	if (InitialFuelLiters > CapacityLiters)
	{
		InitialFuelLiters = CapacityLiters;
	}

	CurrentFuelLiters = InitialFuelLiters;
}


// Called every frame
void UFuelTankComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

