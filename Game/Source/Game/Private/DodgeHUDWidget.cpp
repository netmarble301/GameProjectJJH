// DodgeHUDWidget.cpp
#include "DodgeHUDWidget.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Components/PanelWidget.h"
#include "Engine/World.h"
#include "TimerManager.h"

void UDodgeHUDWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (StartButton)
	{
		StartButton->OnClicked.AddUniqueDynamic(this, &UDodgeHUDWidget::HandleStartButtonClicked);
	}

	if (RestartButton)
	{
		RestartButton->OnClicked.AddUniqueDynamic(this, &UDodgeHUDWidget::HandleRestartButtonClicked);
	}

	if (StageAlertText)
	{
		StageAlertText->SetVisibility(ESlateVisibility::Collapsed);
	}

	LastDisplayedTenths = -1;
	UpdateGameState(EDodgeGameState::WaitingToStart);
	UpdateSurvivalTime(0.f);
}

void UDodgeHUDWidget::UpdateLives(int32 CurrentLives, int32 MaxLives)
{
	if (LivesText)
	{
		const FString Formatted = FString::Printf(TEXT("Lives: %d / %d"), CurrentLives, MaxLives);
		LivesText->SetText(FText::FromString(Formatted));
	}
}

void UDodgeHUDWidget::UpdateSurvivalTime(float SurvivalTimeSeconds)
{
	if (!SurvivalTimeText)
	{
		return;
	}

	// 1. 누적 생존 시간(초)을 0.1초 눈금 단위로 반올림 변환
	const float ClampedSeconds = FMath::Max(0.f, SurvivalTimeSeconds);
	const int32 RoundedTenths = FMath::RoundToInt(ClampedSeconds * 10.f);

	// 2. 직전 화면 표시 단위와 같으면 SetText 생략
	if (RoundedTenths == LastDisplayedTenths)
	{
		return;
	}

	LastDisplayedTenths = RoundedTenths;
	const float DisplaySeconds = static_cast<float>(RoundedTenths) * 0.1f;
	const FString Formatted = FString::Printf(TEXT("Time: %.1fs"), DisplaySeconds);
	SurvivalTimeText->SetText(FText::FromString(Formatted));
}

void UDodgeHUDWidget::UpdateGameState(EDodgeGameState NewState)
{
	if (NewState == EDodgeGameState::Playing)
	{
		LastDisplayedTenths = -1;
	}

	const ESlateVisibility StartVis = (NewState == EDodgeGameState::WaitingToStart)
		? ESlateVisibility::Visible
		: ESlateVisibility::Collapsed;

	const ESlateVisibility PlayVis = (NewState == EDodgeGameState::Playing)
		? ESlateVisibility::HitTestInvisible
		: ESlateVisibility::Collapsed;

	const ESlateVisibility OverVis = (NewState == EDodgeGameState::GameOver)
		? ESlateVisibility::Visible
		: ESlateVisibility::Collapsed;

	if (StartMenuPanel)
	{
		StartMenuPanel->SetVisibility(StartVis);
	}
	if (GameplayPanel)
	{
		GameplayPanel->SetVisibility(PlayVis);
	}
	if (GameOverPanel)
	{
		GameOverPanel->SetVisibility(OverVis);
	}
}

void UDodgeHUDWidget::UpdateStage(int32 NewStage, int32 MaxStage)
{
	if (StageText)
	{
		const FString StageLabel = FString::Printf(TEXT("Stage %d / %d"), NewStage, MaxStage);
		StageText->SetText(FText::FromString(StageLabel));
	}

	if (StageAlertText)
	{
		const FString AlertLabel = (NewStage <= 1)
			? FString::Printf(TEXT("STAGE %d START!"), NewStage)
			: FString::Printf(TEXT("STAGE %d UP!"), NewStage);

		StageAlertText->SetText(FText::FromString(AlertLabel));
		StageAlertText->SetVisibility(ESlateVisibility::HitTestInvisible);

		if (UWorld* World = GetWorld())
		{
			World->GetTimerManager().SetTimer(
				StageAlertTimerHandle,
				this,
				&UDodgeHUDWidget::HideStageAlert,
				StageAlertDuration,
				false
			);
		}
	}
}

void UDodgeHUDWidget::HideStageAlert()
{
	if (StageAlertText)
	{
		StageAlertText->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void UDodgeHUDWidget::HandleStartButtonClicked()
{
	OnStartRequested.Broadcast();
}

void UDodgeHUDWidget::HandleRestartButtonClicked()
{
	OnRestartRequested.Broadcast();
}