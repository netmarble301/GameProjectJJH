// DodgeStageComponent.cpp
#include "DodgeStageComponent.h"

UDodgeStageComponent::UDodgeStageComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = true;
}

void UDodgeStageComponent::BeginPlay()
{
	Super::BeginPlay();
	ResetStageProgression(true);
}

void UDodgeStageComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!bIsRunning)
	{
		return;
	}

	SurvivalTime += DeltaTime;
	OnSurvivalTimeChanged.Broadcast(SurvivalTime);

	const int32 EvaluatedStage = CalculateStageForTime(SurvivalTime);
	SetCurrentStage(EvaluatedStage, false);
}

void UDodgeStageComponent::StartStageProgression()
{
	bIsRunning = true;
}

void UDodgeStageComponent::PauseStageProgression()
{
	bIsRunning = false;
}

void UDodgeStageComponent::ResetStageProgression(bool bNotifyInitialStage)
{
	bIsRunning = false;
	SurvivalTime = 0.f;
	CurrentStage = 1;

	OnSurvivalTimeChanged.Broadcast(SurvivalTime);

	if (bNotifyInitialStage)
	{
		OnStageChanged.Broadcast(CurrentStage, GetMaxStage());
	}
}

int32 UDodgeStageComponent::GetMaxStage() const
{
	if (StageRules.Num() > 0)
	{
		return StageRules.Num();
	}

	return FMath::Max(1, MaxStage);
}

int32 UDodgeStageComponent::CalculateStageForTime(float ElapsedSeconds) const
{
	const int32 ResolvedMaxStage = GetMaxStage();
	if (ResolvedMaxStage <= 1)
	{
		return 1;
	}

	if (StageRules.Num() > 0)
	{
		float AccumulatedDuration = 0.f;
		for (int32 Index = 0; Index < StageRules.Num(); ++Index)
		{
			const float RuleDuration = StageRules[Index].DurationSeconds;
			if (RuleDuration <= 0.f)
			{
				return Index + 1;
			}

			AccumulatedDuration += RuleDuration;
			if (ElapsedSeconds < AccumulatedDuration)
			{
				return Index + 1;
			}
		}

		return StageRules.Num();
	}

	return FMath::Clamp(
		FMath::FloorToInt(ElapsedSeconds / DefaultStageDuration) + 1,
		1,
		ResolvedMaxStage
	);
}

void UDodgeStageComponent::SetCurrentStage(int32 NewStage, bool bForceBroadcast)
{
	const int32 ClampedStage = FMath::Clamp(NewStage, 1, GetMaxStage());
	if (!bForceBroadcast && CurrentStage == ClampedStage)
	{
		return;
	}

	CurrentStage = ClampedStage;
	OnStageChanged.Broadcast(CurrentStage, GetMaxStage());
}