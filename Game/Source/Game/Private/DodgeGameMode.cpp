// DodgeGameMode.cpp
#include "DodgeGameMode.h"
#include "DodgeStageComponent.h"
#include "DodgeProjectile.h"
#include "TopDownPlayer.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"

ADodgeGameMode::ADodgeGameMode()
{
	PrimaryActorTick.bCanEverTick = false;

	StageComponent = CreateDefaultSubobject<UDodgeStageComponent>(TEXT("StageComponent"));
}

void ADodgeGameMode::BeginPlay()
{
	Super::BeginPlay();

	if (StageComponent)
	{
		StageComponent->ResetStageProgression(true);
	}

	if (bStartInWaitingState)
	{
		SetGameState(EDodgeGameState::WaitingToStart);
		SetPlayerInputEnabled(false);
	}
	else
	{
		StartGame();
	}
}

void ADodgeGameMode::StartGame()
{
	ClearActiveProjectiles();
	ResetControlledPlayer();

	if (StageComponent)
	{
		StageComponent->ResetStageProgression(false);
	}

	SetPlayerInputEnabled(true);
	SetGameState(EDodgeGameState::Playing);

	if (StageComponent)
	{
		StageComponent->StartStageProgression();
		StageComponent->OnStageChanged.Broadcast(
			StageComponent->GetCurrentStage(),
			StageComponent->GetMaxStage()
		);
	}
}

void ADodgeGameMode::HandlePlayerDied()
{
	if (CurrentGameState == EDodgeGameState::GameOver)
	{
		return;
	}

	if (StageComponent)
	{
		StageComponent->PauseStageProgression();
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