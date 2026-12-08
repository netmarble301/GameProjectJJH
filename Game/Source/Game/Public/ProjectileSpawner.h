// ProjectileSpawner.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ProjectileSpawner.generated.h"

class ADodgeGameMode;
class ADodgeProjectile;
enum class EDodgeGameState : uint8;

UENUM(BlueprintType)
enum class ESpawnEdge : uint8
{
	Top    UMETA(DisplayName = "Top (+X)"),
	Bottom UMETA(DisplayName = "Bottom (-X)"),
	Left   UMETA(DisplayName = "Left (-Y)"),
	Right  UMETA(DisplayName = "Right (+Y)")
};

UCLASS()
class GAME_API AProjectileSpawner : public AActor
{
	GENERATED_BODY()

public:
	AProjectileSpawner();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UFUNCTION()
	void HandleGameStateChanged(EDodgeGameState NewState);

	UFUNCTION()
	void HandleStageChanged(int32 NewStage, int32 MaxStage);

	void ApplySpawnIntervalForStage(int32 StageNumber);
	void GetSpawnPointAndDirection(FVector& OutLocation, FVector& OutDirection) const;
	void SpawnRandomProjectile();

protected:
	// 스폰할 투사체 블루프린트(또는 C++ 클래스)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawner")
	TSubclassOf<ADodgeProjectile> ProjectileClass;

	// 스테이지별 스폰 간격(초): 1단계 0.2s, 2단계 0.1s, 3단계 0.07s
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawner")
	TArray<float> StageSpawnIntervals = { 0.2f, 0.1f, 0.07f };

	// GameMode나 StageComponent를 못 찾았을 때만 쓰는 기본 스폰 간격(초)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawner", meta = (ClampMin = "0.01"))
	float SpawnInterval = 0.2f;

	// 투사체 이동 속도
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawner", meta = (ClampMin = "50.0"))
	float ProjectileSpeed = 900.f;

	// 아레나 반폭/반높이 (바닥 크기에 맞춰 에디터에서 조절)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Arena", meta = (ClampMin = "100.0"))
	float ArenaHalfSizeX = 1500.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Arena", meta = (ClampMin = "100.0"))
	float ArenaHalfSizeY = 1500.f;

	// 투사체가 날아오는 높이(Z)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Arena")
	float SpawnHeightZ = 100.f;

	// 직진 방향에 줄 최대 랜덤 각도 편차(도 단위, 0이면 완전 직각)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawner", meta = (ClampMin = "0.0", ClampMax = "35.0"))
	float AimSpreadAngle = 8.f;

private:
	UPROPERTY()
	TObjectPtr<ADodgeGameMode> CachedGameMode = nullptr;

	bool bIsPlaying = false;
	FTimerHandle SpawnTimerHandle;
};