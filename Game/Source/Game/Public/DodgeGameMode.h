// DodgeGameMode.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "DodgeGameMode.generated.h"

class UDodgeStageComponent;

UENUM(BlueprintType)
enum class EDodgeGameState : uint8
{
	WaitingToStart UMETA(DisplayName = "Waiting To Start"),
	Playing        UMETA(DisplayName = "Playing"),
	GameOver       UMETA(DisplayName = "Game Over")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGameStateChangedSignature, EDodgeGameState, NewState);

UCLASS()
class GAME_API ADodgeGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ADodgeGameMode();

	UFUNCTION(BlueprintCallable, Category = "GameFlow")
	void StartGame();

	UFUNCTION(BlueprintCallable, Category = "GameFlow")
	void HandlePlayerDied();

	UFUNCTION(BlueprintPure, Category = "GameFlow")
	EDodgeGameState GetCurrentGameState() const { return CurrentGameState; }

	UFUNCTION(BlueprintPure, Category = "GameFlow")
	UDodgeStageComponent* GetStageComponent() const { return StageComponent; }

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnGameStateChangedSignature OnGameStateChanged;

protected:
	virtual void BeginPlay() override;

	void SetPlayerInputEnabled(bool bEnabled);
	void SetGameState(EDodgeGameState NewState);
	void ClearActiveProjectiles();
	void ResetControlledPlayer();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UDodgeStageComponent> StageComponent;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "GameFlow")
	EDodgeGameState CurrentGameState = EDodgeGameState::WaitingToStart;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GameFlow")
	bool bStartInWaitingState = true;
};