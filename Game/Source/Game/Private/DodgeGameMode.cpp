// DodgeGameMode.cpp
#include "DodgeGameMode.h"
#include "DodgeProjectile.h"
#include "TopDownPlayer.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"

ADodgeGameMode::ADodgeGameMode()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
}

void ADodgeGameMode::BeginPlay()
{
	Super::BeginPlay();

	SurvivalTime = 0.f;
	CurrentStage = 1;

	if (bStartInWaitingState)
	{
		SetGameState(EDodgeGameState::WaitingToStart);
		SetPlayerInputEnabled(false);
	}
	else
	{
		StartGame();
	}

	OnSurvivalTimeChanged.Broadcast(SurvivalTime);
	OnStageChanged.Broadcast(CurrentStage, MaxStage);
}

void ADodgeGameMode::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (CurrentGameState == EDodgeGameState::Playing)
	{
		SurvivalTime += DeltaSeconds;
		OnSurvivalTimeChanged.Broadcast(SurvivalTime);
		UpdateStageFromSurvivalTime();
	}
}

void ADodgeGameMode::StartGame()
{
	ClearActiveProjectiles();
	ResetControlledPlayer();

	SurvivalTime = 0.f;
	OnSurvivalTimeChanged.Broadcast(SurvivalTime);

	SetPlayerInputEnabled(true);
	SetGameState(EDodgeGameState::Playing);
	SetStage(1, true);
}

void ADodgeGameMode::HandlePlayerDied()
{
	if (CurrentGameState == EDodgeGameState::GameOver)
	{
		return;
	}

	SetPlayerInputEnabled(false);
	SetGameState(EDodgeGameState::GameOver);
}

void ADodgeGameMode::SetGameState(EDodgeGameState NewState)
{
	if (CurrentGameState == NewState)
	{
		return;
	}

	CurrentGameState = NewState;
	OnGameStateChanged.Broadcast(CurrentGameState);
}

void ADodgeGameMode::SetPlayerInputEnabled(bool bEnabled)
{
	if (APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0))
	{
		if (APawn* ControlledPawn = PC->GetPawn())
		{
			if (bEnabled)
			{
				ControlledPawn->EnableInput(PC);
			}
			else
			{
				ControlledPawn->DisableInput(PC);
			}
		}
	}
}

void ADodgeGameMode::ClearActiveProjectiles()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	for (TActorIterator<ADodgeProjectile> It(World); It; ++It)
	{
		ADodgeProjectile* Projectile = *It;
		if (IsValid(Projectile) && !Projectile->IsActorBeingDestroyed())
		{
			Projectile->Destroy();
		}
	}
}

void ADodgeGameMode::ResetControlledPlayer()
{
	if (const APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0))
	{
		if (ATopDownPlayer* DodgePlayer = Cast<ATopDownPlayer>(PC->GetPawn()))
		{
			DodgePlayer->ResetPlayer();
		}
	}
}

void ADodgeGameMode::UpdateStageFromSurvivalTime()
{
	const int32 CalculatedStage = FMath::Clamp(
		FMath::FloorToInt(SurvivalTime / StageAdvanceInterval) + 1,
		1,
		MaxStage
	);

	SetStage(CalculatedStage, false);
}

void ADodgeGameMode::SetStage(int32 NewStage, bool bForceBroadcast)
{
	const int32 ClampedStage = FMath::Clamp(NewStage, 1, MaxStage);
	if (!bForceBroadcast && CurrentStage == ClampedStage)
	{
		return;
	}

	CurrentStage = ClampedStage;
	OnStageChanged.Broadcast(CurrentStage, MaxStage);
}