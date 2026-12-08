// DodgeHUDWidget.cpp
#include "DodgeHUDWidget.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Components/PanelWidget.h"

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
	if (SurvivalTimeText)
	{
		const FString Formatted = FString::Printf(TEXT("Time: %.1fs"), FMath::Max(0.f, SurvivalTimeSeconds));
		SurvivalTimeText->SetText(FText::FromString(Formatted));
	}
}

void UDodgeHUDWidget::UpdateGameState(EDodgeGameState NewState)
{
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

void UDodgeHUDWidget::HandleStartButtonClicked()
{
	OnStartRequested.Broadcast();
}

void UDodgeHUDWidget::HandleRestartButtonClicked()
{
	OnRestartRequested.Broadcast();
}