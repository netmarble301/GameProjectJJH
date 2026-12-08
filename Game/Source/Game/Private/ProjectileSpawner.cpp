// ProjectileSpawner.cpp
#include "ProjectileSpawner.h"
#include "DodgeProjectile.h"
#include "DodgeGameMode.h"
#include "DodgeStageComponent.h"
#include "Engine/World.h"
#include "TimerManager.h"

AProjectileSpawner::AProjectileSpawner()
{
	PrimaryActorTick.bCanEverTick = false;
	StageSpawnIntervals = { 0.2f, 0.1f, 0.07f };
}

void AProjectileSpawner::BeginPlay()
{
	Super::BeginPlay();

	if (StageSpawnIntervals.Num() == 0)
	{
		StageSpawnIntervals = { 0.2f, 0.1f, 0.07f };
	}

	if (!ProjectileClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("ProjectileClass is not set on %s"), *GetName());
		return;
	}

	if (UWorld* World = GetWorld())
	{
		CachedGameMode = World->GetAuthGameMode<ADodgeGameMode>();
		if (CachedGameMode)
		{
			CachedGameMode->OnGameStateChanged.AddUniqueDynamic(this, &AProjectileSpawner::HandleGameStateChanged);
			HandleGameStateChanged(CachedGameMode->GetCurrentGameState());

			if (UDodgeStageComponent* StageComp = CachedGameMode->GetStageComponent())
			{
				StageComp->OnStageChanged.AddUniqueDynamic(this, &AProjectileSpawner::HandleStageChanged);
				ApplySpawnIntervalForStage(StageComp->GetCurrentStage());
				return;
			}
		}
	}

	bIsPlaying = true;
	ApplySpawnIntervalForStage(1);
}

void AProjectileSpawner::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(SpawnTimerHandle);
	}

	if (CachedGameMode)
	{
		CachedGameMode->OnGameStateChanged.RemoveDynamic(this, &AProjectileSpawner::HandleGameStateChanged);

		if (UDodgeStageComponent* StageComp = CachedGameMode->GetStageComponent())
		{
			StageComp->OnStageChanged.RemoveDynamic(this, &AProjectileSpawner::HandleStageChanged);
		}

		CachedGameMode = nullptr;
	}

	Super::EndPlay(EndPlayReason);
}

void AProjectileSpawner::HandleGameStateChanged(EDodgeGameState NewState)
{
	bIsPlaying = (NewState == EDodgeGameState::Playing);
}

void AProjectileSpawner::HandleStageChanged(int32 NewStage, int32 MaxStage)
{
	ApplySpawnIntervalForStage(NewStage);
}

void AProjectileSpawner::ApplySpawnIntervalForStage(int32 StageNumber)
{
	if (!ProjectileClass || !GetWorld())
	{
		return;
	}

	static const TArray<float> DefaultStageIntervals = { 0.2f, 0.1f, 0.07f };
	const int32 ClampedStage = FMath::Max(1, StageNumber);
	const int32 StageIndex = ClampedStage - 1;

	float TargetInterval = SpawnInterval;
	if (StageSpawnIntervals.IsValidIndex(StageIndex))
	{
		TargetInterval = StageSpawnIntervals[StageIndex];
	}
	else if (DefaultStageIntervals.IsValidIndex(StageIndex))
	{
		TargetInterval = DefaultStageIntervals[StageIndex];
	}
	else if (StageSpawnIntervals.Num() > 0)
	{
		TargetInterval = StageSpawnIntervals.Last();
	}

	TargetInterval = FMath::Max(0.01f, TargetInterval);

	GetWorldTimerManager().SetTimer(
		SpawnTimerHandle,
		this,
		&AProjectileSpawner::SpawnRandomProjectile,
		TargetInterval,
		true,
		0.5f
	);
}

void AProjectileSpawner::GetSpawnPointAndDirection(FVector& OutLocation, FVector& OutDirection) const
{
	const FVector Center = GetActorLocation();
	const int32 EdgeIndex = FMath::RandRange(0, 3);
	const ESpawnEdge ChosenEdge = static_cast<ESpawnEdge>(EdgeIndex);

	const float RandX = FMath::FRandRange(-ArenaHalfSizeX, ArenaHalfSizeX);
	const float RandY = FMath::FRandRange(-ArenaHalfSizeY, ArenaHalfSizeY);

	switch (ChosenEdge)
	{
	case ESpawnEdge::Top:
		OutLocation = FVector(Center.X + ArenaHalfSizeX, Center.Y + RandY, Center.Z + SpawnHeightZ);
		OutDirection = -FVector::ForwardVector;
		break;

	case ESpawnEdge::Bottom:
		OutLocation = FVector(Center.X - ArenaHalfSizeX, Center.Y + RandY, Center.Z + SpawnHeightZ);
		OutDirection = FVector::ForwardVector;
		break;

	case ESpawnEdge::Left:
		OutLocation = FVector(Center.X + RandX, Center.Y - ArenaHalfSizeY, Center.Z + SpawnHeightZ);
		OutDirection = FVector::RightVector;
		break;

	case ESpawnEdge::Right:
	default:
		OutLocation = FVector(Center.X + RandX, Center.Y + ArenaHalfSizeY, Center.Z + SpawnHeightZ);
		OutDirection = -FVector::RightVector;
		break;
	}

	if (AimSpreadAngle > 0.f)
	{
		const float YawJitter = FMath::FRandRange(-AimSpreadAngle, AimSpreadAngle);
		OutDirection = OutDirection.RotateAngleAxis(YawJitter, FVector::UpVector).GetSafeNormal();
	}
}

void AProjectileSpawner::SpawnRandomProjectile()
{
	if (!bIsPlaying || !ProjectileClass)
	{
		return;
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	FVector SpawnLocation;
	FVector MoveDirection;
	GetSpawnPointAndDirection(SpawnLocation, MoveDirection);

	const FRotator SpawnRotation = MoveDirection.Rotation();

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	ADodgeProjectile* Projectile = World->SpawnActor<ADodgeProjectile>(
		ProjectileClass,
		SpawnLocation,
		SpawnRotation,
		SpawnParams
	);

	if (Projectile)
	{
		Projectile->InitializeVelocity(MoveDirection, ProjectileSpeed);
		Projectile->SetArenaBounds(GetActorLocation(), ArenaHalfSizeX, ArenaHalfSizeY, 100.f);
	}
}