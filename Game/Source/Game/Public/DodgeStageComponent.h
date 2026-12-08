// DodgeStageComponent.h
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DodgeStageComponent.generated.h"

USTRUCT(BlueprintType)
struct FStageRule
{
	GENERATED_BODY()

	// 해당 스테이지가 유지되는 시간(초). 0 이하이면 마지막 단계로 유지
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stage", meta = (ClampMin = "0.0"))
	float DurationSeconds = 15.f;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnStageSurvivalTimeChangedSignature, float, SurvivalTimeSeconds);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnStageChangedSignature, int32, NewStage, int32, MaxStage);

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class GAME_API UDodgeStageComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UDodgeStageComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category = "Stage")
	void StartStageProgression();

	UFUNCTION(BlueprintCallable, Category = "Stage")
	void PauseStageProgression();

	UFUNCTION(BlueprintCallable, Category = "Stage")
	void ResetStageProgression(bool bNotifyInitialStage = true);

	UFUNCTION(BlueprintPure, Category = "Stage")
	bool IsRunning() const { return bIsRunning; }

	UFUNCTION(BlueprintPure, Category = "Stage")
	float GetSurvivalTime() const { return SurvivalTime; }

	UFUNCTION(BlueprintPure, Category = "Stage")
	int32 GetCurrentStage() const { return CurrentStage; }

	UFUNCTION(BlueprintPure, Category = "Stage")
	int32 GetMaxStage() const;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnStageSurvivalTimeChangedSignature OnSurvivalTimeChanged;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnStageChangedSignature OnStageChanged;

protected:
	virtual void BeginPlay() override;

	int32 CalculateStageForTime(float ElapsedSeconds) const;
	void SetCurrentStage(int32 NewStage, bool bForceBroadcast);

protected:
	// 스테이지별 유지 시간 목록 (비어 있으면 MaxStage와 DefaultStageDuration 사용)
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Stage")
	TArray<FStageRule> StageRules;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Stage", meta = (ClampMin = "1"))
	int32 MaxStage = 3;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Stage", meta = (ClampMin = "1.0"))
	float DefaultStageDuration = 15.f;

private:
	bool bIsRunning = false;
	float SurvivalTime = 0.f;
	int32 CurrentStage = 1;
};