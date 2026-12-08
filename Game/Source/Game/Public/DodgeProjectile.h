#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DodgeProjectile.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UProjectileMovementComponent;

UCLASS()
class GAME_API ADodgeProjectile : public AActor
{
	GENERATED_BODY()

public:
	ADodgeProjectile();

	// 스포너에서 이동 방향과 속도를 초기화할 때 호출
	void InitializeVelocity(const FVector& Direction, float Speed);

	// 아레나 중심과 반폭/반높이 범위를 설정해 범위 이탈 시 소멸하도록 구성
	void SetArenaBounds(const FVector& InArenaCenter, float InHalfSizeX, float InHalfSizeY, float InPadding = 100.f);

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UFUNCTION()
	void OnProjectileOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);

	void CheckArenaBounds();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USphereComponent> CollisionSphere;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> ProjectileMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UProjectileMovementComponent> ProjectileMovement;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Projectile")
	float DefaultSpeed = 900.f;

	// 아레나 이탈 검사를 놓칠 경우를 대비한 안전망 수명(초)
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Projectile")
	float LifeSpanSeconds = 8.f;

	// 범위 검사 주기(초) — 매 Tick 대신 가볍게 확인
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Projectile", meta = (ClampMin = "0.02"))
	float BoundsCheckInterval = 0.1f;

private:
	FVector ArenaCenter = FVector::ZeroVector;
	float ArenaHalfSizeX = 0.f;
	float ArenaHalfSizeY = 0.f;
	float ArenaPadding = 100.f;
	bool bHasArenaBounds = false;

	FTimerHandle BoundsCheckTimerHandle;
};