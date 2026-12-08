#include "ProjectileSpawner.h"
#include "DodgeProjectile.h"
#include "DodgeGameMode.h"
#include "Engine/World.h"
#include "TimerManager.h"

AProjectileSpawner::AProjectileSpawner()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AProjectileSpawner::BeginPlay()
{
	Super::BeginPlay();

	if (!ProjectileClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("ProjectileClass is not set on %s"), *GetName());
		return;
	}

	GetWorldTimerManager().SetTimer(
		SpawnTimerHandle,
		this,
		&AProjectileSpawner::SpawnRandomProjectile,
		SpawnInterval,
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
		OutDirection = -FVector::ForwardVector; // -X 방향
		break;

	case ESpawnEdge::Bottom:
		OutLocation = FVector(Center.X - ArenaHalfSizeX, Center.Y + RandY, Center.Z + SpawnHeightZ);
		OutDirection = FVector::ForwardVector;  // +X 방향
		break;

	case ESpawnEdge::Left:
		OutLocation = FVector(Center.X + RandX, Center.Y - ArenaHalfSizeY, Center.Z + SpawnHeightZ);
		OutDirection = FVector::RightVector;    // +Y 방향
		break;

	case ESpawnEdge::Right:
	default:
		OutLocation = FVector(Center.X + RandX, Center.Y + ArenaHalfSizeY, Center.Z + SpawnHeightZ);
		OutDirection = -FVector::RightVector;   // -Y 방향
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
	if (!ProjectileClass)
	{
		return;
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	ADodgeGameMode* DodgeGM = World->GetAuthGameMode<ADodgeGameMode>();
	if (!DodgeGM || DodgeGM->GetCurrentGameState() != EDodgeGameState::Playing)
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