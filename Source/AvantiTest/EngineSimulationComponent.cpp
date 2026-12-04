// Fill out your copyright notice in the Description page of Project Settings.


#include "EngineSimulationComponent.h"
#include "FuelTankComponent.h"
#include "GameFramework/Actor.h"

// Sets default values for this component's properties
UEngineSimulationComponent::UEngineSimulationComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UEngineSimulationComponent::BeginPlay()
{
	Super::BeginPlay();

	AActor* Owner = GetOwner();
	if (IsValid(Owner)) {
		FuelTank = Owner->FindComponentByClass<UFuelTankComponent>();
	}

	if (!FMath::IsFinite(LoadPercent))
	{
		LoadPercent = 0.0f;
	}

	if (!FMath::IsFinite(InitialTemperatureCelsius))
	{
		InitialTemperatureCelsius = 20.0f;
	}

	if (!FMath::IsFinite(CoolingRateCelsiusPerSecond))
	{
		CoolingRateCelsiusPerSecond = 5.0f;
	}

	if (!FMath::IsFinite(MaxHeatingRateCelsiusPerSecond))
	{
		MaxHeatingRateCelsiusPerSecond = 10.0f;
	}

	if (!FMath::IsFinite(FuelConsumptionAtZeroLoad))
	{
		FuelConsumptionAtZeroLoad = 0.2f;
	}

	if (!FMath::IsFinite(FuelConsumptionAtFullLoad))
	{
		FuelConsumptionAtFullLoad = 1.0f;
	}

	FuelConsumptionAtZeroLoad =
		FMath::Max(0.0f, FuelConsumptionAtZeroLoad);

	FuelConsumptionAtFullLoad =
		FMath::Max(0.0f, FuelConsumptionAtFullLoad);

	SetLoadPercent(LoadPercent);

	CoolingRateCelsiusPerSecond = FMath::Max(0.0f, CoolingRateCelsiusPerSecond);
	MaxHeatingRateCelsiusPerSecond = FMath::Max(0.0f, MaxHeatingRateCelsiusPerSecond);

	const bool bValidTemperatureThresholds =
		FMath::IsFinite(MinTemperatureCelsius) &&
		FMath::IsFinite(RestartTemperatureCelsius) &&
		FMath::IsFinite(OverheatTemperatureCelsius) &&
		MinTemperatureCelsius <= RestartTemperatureCelsius &&
		RestartTemperatureCelsius < OverheatTemperatureCelsius;

	if (!bValidTemperatureThresholds)
	{
		MinTemperatureCelsius = 20.0f;
		RestartTemperatureCelsius = 80.0f;
		OverheatTemperatureCelsius = 100.0f;

		UE_LOG(LogTemp, Warning,
			TEXT("Invalid temperature thresholds; using defaults."));
	}

	CurrentTemperatureCelsius = FMath::Max(InitialTemperatureCelsius, MinTemperatureCelsius);
	bIsOverheated = CurrentTemperatureCelsius >= OverheatTemperatureCelsius;
}


// Called every frame
void UEngineSimulationComponent::TickComponent(
	float DeltaTime, 
	ELevelTick TickType, 
	FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	const float PreviousTemperatureCelsius = CurrentTemperatureCelsius;
	const bool bWasOverheated = bIsOverheated;

	if (!IsValid(FuelTank))
	{
		StopEngine();
	}

	if (bIsRunning)
	{
		const float LoadFraction = LoadPercent / 100.0f;

		const float HeatingRateCelsiusPerSecond = FMath::Lerp(
			0.0f,
			MaxHeatingRateCelsiusPerSecond,
			LoadFraction
		);

		const float TemperatureChangeCelsius = HeatingRateCelsiusPerSecond * DeltaTime;
		CurrentTemperatureCelsius += TemperatureChangeCelsius;
		
		if (CurrentTemperatureCelsius >= OverheatTemperatureCelsius)
		{
			bIsOverheated = true;
			StopEngine();
		}

		const float LiterPerSecond = FMath::Lerp(
			FuelConsumptionAtZeroLoad,
			FuelConsumptionAtFullLoad,
			LoadFraction
		);

		const float RequestedLiters = LiterPerSecond * DeltaTime;

		FuelTank->ConsumeFuel(RequestedLiters);

		if (FuelTank->GetCurrentLiters() <= 0.0f)
		{
			StopEngine();
		}
	}
	else
	{
		const float HeatingRateCelsiusPerSecond = CoolingRateCelsiusPerSecond;
		const float TemperatureChangeCelsius = HeatingRateCelsiusPerSecond * DeltaTime;
		CurrentTemperatureCelsius = FMath::Max(CurrentTemperatureCelsius - TemperatureChangeCelsius, MinTemperatureCelsius);

		if (CurrentTemperatureCelsius <= RestartTemperatureCelsius)
		{
			bIsOverheated = false;
		}
	}

	if (CurrentTemperatureCelsius != PreviousTemperatureCelsius)
	{
		OnTemperatureChanged.Broadcast(CurrentTemperatureCelsius);
	}

	if (bIsOverheated != bWasOverheated)
	{
		OnOverheatChanged.Broadcast(bIsOverheated);
	}
}


void UEngineSimulationComponent::StartEngine()
{
	if (bIsRunning || bIsOverheated)
	{
		return;
	}

	if (!IsValid(FuelTank))
	{
		return;
	}

	if (FuelTank->GetCurrentLiters() <= 0.0f)
	{
		return;
	}

	bIsRunning = true;
	OnRunningChanged.Broadcast(bIsRunning);
}


void UEngineSimulationComponent::StopEngine()
{
	if (!bIsRunning)
	{
		return;
	}

	bIsRunning = false;
	OnRunningChanged.Broadcast(bIsRunning);
}

void UEngineSimulationComponent::SetLoadPercent(float NewLoadPercent)
{
	if (!FMath::IsFinite(NewLoadPercent))
	{
		return;
	}

	const float ClampedLoadPercent = FMath::Clamp(NewLoadPercent, 0.0f, 100.0f);

	if (LoadPercent == ClampedLoadPercent)
	{
		return;
	}

	LoadPercent = ClampedLoadPercent;
	OnLoadChanged.Broadcast(LoadPercent);
}
