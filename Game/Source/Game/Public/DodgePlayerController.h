// DodgePlayerController.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "DodgeGameMode.h"
#include "DodgePlayerController.generated.h"

class UDodgeHUDWidget;

UCLASS()
class GAME_API ADodgePlayerController : public APlayerController
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* InPawn) override;

	void BindDelegates();
	void BindPawnDelegates(APawn* TargetPawn);

	UFUNCTION(BlueprintCallable, Category = "Game")
	void RequestRestartGame();

	UFUNCTION()
	void HandleGameStateChanged(EDodgeGameState NewState);

	UFUNCTION()
	void HandleStartRequested();

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
	TSubclassOf<UDodgeHUDWidget> HUDWidgetClass;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "UI")
	TObjectPtr<UDodgeHUDWidget> HUDWidgetInstance;

private:
	bool bBoundToGameMode = false;
};