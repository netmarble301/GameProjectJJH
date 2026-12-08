// DodgeGameMode.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "DodgeGameMode.generated.h"

UENUM(BlueprintType)
enum class EDodgeGameState : uint8
{
	WaitingToStart UMETA(DisplayName = "Waiting To Start"),
	Playing        UMETA(DisplayName = "Playing"),
	GameOver       UMETA(DisplayName = "Game Over")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGameStateChangedSignature, EDodgeGameState, NewState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSurvivalTimeChangedSignature, float, SurvivalTimeSeconds);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnStageChangedSignature, int32, NewStage, int32, MaxStage);

UCLASS()
class GAME_API ADodgeGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ADodgeGameMode();

	virtual void Tick(float DeltaSeconds) override;

	UFUNCTION(BlueprintCallable, Category = "GameFlow")
	void StartGame();

	UFUNCTION(BlueprintCallable, Category = "GameFlow")
	void HandlePlayerDied();

	UFUNCTION(BlueprintPure, Category = "GameFlow")
	EDodgeGameState GetCurrentGameState() const { return CurrentGameState; }

	UFUNCTION(BlueprintPure, Category = "GameFlow")
	float GetSurvivalTime() const { return SurvivalTime; }

	UFUNCTION(BlueprintPure, Category = "GameFlow")
	int32 GetCurrentStage() const { return CurrentStage; }

	UFUNCTION(BlueprintPure, Category = "GameFlow")
	int32 GetMaxStage() const { return MaxStage; }

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnGameStateChangedSignature OnGameStateChanged;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnSurvivalTimeChangedSignature OnSurvivalTimeChanged;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnStageChangedSignature OnStageChanged;

protected:
	virtual void BeginPlay() override;

	void SetPlayerInputEnabled(bool bEnabled);
	void SetGameState(EDodgeGameState NewState);
	void ClearActiveProjectiles();
	void ResetControlledPlayer();
	void UpdateStageFromSurvivalTime();
	void SetStage(int32 NewStage, bool bForceBroadcast = false);

protected:
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "GameFlow")
	EDodgeGameState CurrentGameState = EDodgeGameState::WaitingToStart;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "GameFlow")
	float SurvivalTime = 0.f;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "GameFlow")
	int32 CurrentStage = 1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GameFlow", meta = (ClampMin = "1"))
	int32 MaxStage = 3;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GameFlow", meta = (ClampMin = "1.0"))
	float StageAdvanceInterval = 15.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GameFlow")
	bool bStartInWaitingState = true;
};