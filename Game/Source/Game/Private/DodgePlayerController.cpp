// DodgePlayerController.cpp
#include "DodgePlayerController.h"
#include "DodgeHUDWidget.h"
#include "DodgeStageComponent.h"
#include "TopDownPlayer.h"
#include "Blueprint/UserWidget.h"
#include "Engine/World.h"

void ADodgePlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (IsLocalController() && HUDWidgetClass && !HUDWidgetInstance)
	{
		HUDWidgetInstance = CreateWidget<UDodgeHUDWidget>(this, HUDWidgetClass);
		if (HUDWidgetInstance)
		{
			HUDWidgetInstance->AddToViewport();
		}
	}

	BindDelegates();
	BindPawnDelegates(GetPawn());

	if (const ADodgeGameMode* DodgeGM = GetWorld() ? GetWorld()->GetAuthGameMode<ADodgeGameMode>() : nullptr)
	{
		HandleGameStateChanged(DodgeGM->GetCurrentGameState());
		if (HUDWidgetInstance)
		{
			HUDWidgetInstance->UpdateGameState(DodgeGM->GetCurrentGameState());

			if (const UDodgeStageComponent* StageComp = DodgeGM->GetStageComponent())
			{
				HUDWidgetInstance->UpdateSurvivalTime(StageComp->GetSurvivalTime());
				HUDWidgetInstance->UpdateStage(StageComp->GetCurrentStage(), StageComp->GetMaxStage());
			}
		}
	}
}

void ADodgePlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	BindDelegates();
	BindPawnDelegates(InPawn);
}

void ADodgePlayerController::BindDelegates()
{
	if (!HUDWidgetInstance)
	{
		return;
	}

	HUDWidgetInstance->OnStartRequested.AddUniqueDynamic(this, &ADodgePlayerController::HandleStartRequested);
	HUDWidgetInstance->OnRestartRequested.AddUniqueDynamic(this, &ADodgePlayerController::RequestRestartGame);

	if (ADodgeGameMode* DodgeGM = GetWorld() ? GetWorld()->GetAuthGameMode<ADodgeGameMode>() : nullptr)
	{
		if (!bBoundToGameMode)
		{
			DodgeGM->OnGameStateChanged.AddUniqueDynamic(this, &ADodgePlayerController::HandleGameStateChanged);
			DodgeGM->OnGameStateChanged.AddUniqueDynamic(HUDWidgetInstance, &UDodgeHUDWidget::UpdateGameState);

			if (UDodgeStageComponent* StageComp = DodgeGM->GetStageComponent())
			{
				StageComp->OnSurvivalTimeChanged.AddUniqueDynamic(HUDWidgetInstance, &UDodgeHUDWidget::UpdateSurvivalTime);
				StageComp->OnStageChanged.AddUniqueDynamic(HUDWidgetInstance, &UDodgeHUDWidget::UpdateStage);
			}

			bBoundToGameMode = true;
		}
	}
}

void ADodgePlayerController::BindPawnDelegates(APawn* TargetPawn)
{
	ATopDownPlayer* TopDownPlayer = Cast<ATopDownPlayer>(TargetPawn);
	if (!TopDownPlayer)
	{
		return;
	}

	if (HUDWidgetInstance)
	{
		TopDownPlayer->OnLivesChanged.AddUniqueDynamic(HUDWidgetInstance, &UDodgeHUDWidget::UpdateLives);
		HUDWidgetInstance->UpdateLives(TopDownPlayer->GetCurrentLives(), TopDownPlayer->GetMaxLives());
	}

	if (ADodgeGameMode* DodgeGM = GetWorld() ? GetWorld()->GetAuthGameMode<ADodgeGameMode>() : nullptr)
	{
		TopDownPlayer->OnPlayerDied.AddUniqueDynamic(DodgeGM, &ADodgeGameMode::HandlePlayerDied);
	}
}

void ADodgePlayerController::HandleGameStateChanged(EDodgeGameState NewState)
{
	if (NewState == EDodgeGameState::Playing)
	{
		bShowMouseCursor = false;
		FInputModeGameOnly InputMode;
		SetInputMode(InputMode);
	}
	else
	{
		bShowMouseCursor = true;
		FInputModeUIOnly InputMode;
		if (HUDWidgetInstance)
		{
			InputMode.SetWidgetToFocus(HUDWidgetInstance->TakeWidget());
		}
		SetInputMode(InputMode);
	}
}

void ADodgePlayerController::HandleStartRequested()
{
	if (ADodgeGameMode* DodgeGM = GetWorld() ? GetWorld()->GetAuthGameMode<ADodgeGameMode>() : nullptr)
	{
		DodgeGM->StartGame();
	}
}

void ADodgePlayerController::RequestRestartGame()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	if (ADodgeGameMode* DodgeGM = World->GetAuthGameMode<ADodgeGameMode>())
	{
		DodgeGM->StartGame();
	}
}