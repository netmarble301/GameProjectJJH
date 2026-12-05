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

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnGameStateChangedSignature OnGameStateChanged;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnSurvivalTimeChangedSignature OnSurvivalTimeChanged;

protected:
	virtual void BeginPlay() override;

	void SetPlayerInputEnabled(bool bEnabled);
	void SetGameState(EDodgeGameState NewState);
	void ClearActiveProjectiles();
	void ResetControlledPlayer();

protected:
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "GameFlow")
	EDodgeGameState CurrentGameState = EDodgeGameState::WaitingToStart;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "GameFlow")
	float SurvivalTime = 0.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GameFlow")
	bool bStartInWaitingState = true;
};