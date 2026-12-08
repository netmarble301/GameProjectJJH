// DodgeHUDWidget.h
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DodgeGameMode.h"
#include "DodgeHUDWidget.generated.h"

class UTextBlock;
class UButton;
class UPanelWidget;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStartRequestedSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnRestartRequestedSignature);

UCLASS()
class GAME_API UDodgeHUDWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "HUD")
	void UpdateLives(int32 CurrentLives, int32 MaxLives);

	UFUNCTION(BlueprintCallable, Category = "HUD")
	void UpdateSurvivalTime(float SurvivalTimeSeconds);

	UFUNCTION(BlueprintCallable, Category = "HUD")
	void UpdateGameState(EDodgeGameState NewState);

	UFUNCTION(BlueprintCallable, Category = "HUD")
	void UpdateStage(int32 NewStage, int32 MaxStage);

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnStartRequestedSignature OnStartRequested;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnRestartRequestedSignature OnRestartRequested;

protected:
	virtual void NativeConstruct() override;

	UFUNCTION()
	void HandleStartButtonClicked();

	UFUNCTION()
	void HandleRestartButtonClicked();

	void HideStageAlert();

protected:
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> LivesText;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> SurvivalTimeText;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> StageText;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> StageAlertText;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UPanelWidget> StartMenuPanel;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UPanelWidget> GameplayPanel;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UPanelWidget> GameOverPanel;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UButton> StartButton;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UButton> RestartButton;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "HUD", meta = (ClampMin = "0.2"))
	float StageAlertDuration = 1.5f;

private:
	FTimerHandle StageAlertTimerHandle;
	int32 LastDisplayedTenths = -1;
};