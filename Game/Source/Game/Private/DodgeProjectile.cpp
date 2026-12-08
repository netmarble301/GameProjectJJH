#include "DodgeProjectile.h"
#include "HitTarget.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "TimerManager.h"
#include "Engine/World.h"

ADodgeProjectile::ADodgeProjectile()
{
	PrimaryActorTick.bCanEverTick = false;

	CollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionSphere"));
	CollisionSphere->InitSphereRadius(20.f);
	CollisionSphere->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	CollisionSphere->SetGenerateOverlapEvents(true);
	RootComponent = CollisionSphere;

	ProjectileMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ProjectileMesh"));
	ProjectileMesh->SetupAttachment(CollisionSphere);
	ProjectileMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
	ProjectileMovement->UpdatedComponent = CollisionSphere;
	ProjectileMovement->InitialSpeed = DefaultSpeed;
	ProjectileMovement->MaxSpeed = DefaultSpeed;
	ProjectileMovement->bRotationFollowsVelocity = true;
	ProjectileMovement->ProjectileGravityScale = 0.f;

	InitialLifeSpan = LifeSpanSeconds;
}

void ADodgeProjectile::BeginPlay()
{
	Super::BeginPlay();

	CollisionSphere->OnComponentBeginOverlap.AddDynamic(this, &ADodgeProjectile::OnProjectileOverlap);

	if (bHasArenaBounds && GetWorld())
	{
		GetWorldTimerManager().SetTimer(
			BoundsCheckTimerHandle,
			this,
			&ADodgeProjectile::CheckArenaBounds,
			BoundsCheckInterval,
			true
		);
	}
}

void ADodgeProjectile::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (GetWorld())
	{
		GetWorldTimerManager().ClearTimer(BoundsCheckTimerHandle);
	}

	Super::EndPlay(EndPlayReason);
}

void ADodgeProjectile::InitializeVelocity(const FVector& Direction, float Speed)
{
	const FVector SafeDir = Direction.GetSafeNormal();
	if (SafeDir.IsNearlyZero())
	{
		return;
	}

	if (ProjectileMovement)
	{
		ProjectileMovement->InitialSpeed = Speed;
		ProjectileMovement->MaxSpeed = Speed;
		ProjectileMovement->Velocity = SafeDir * Speed;
	}
}

void ADodgeProjectile::SetArenaBounds(const FVector& InArenaCenter, float InHalfSizeX, float InHalfSizeY, float InPadding)
{
	ArenaCenter = InArenaCenter;
	ArenaHalfSizeX = FMath::Max(0.f, InHalfSizeX);
	ArenaHalfSizeY = FMath::Max(0.f, InHalfSizeY);
	ArenaPadding = FMath::Max(0.f, InPadding);
	bHasArenaBounds = true;

	// BeginPlay 이후에 호출되는 경우를 대비해 타이머 시작
	if (HasActorBegunPlay() && GetWorld() && !GetWorldTimerManager().IsTimerActive(BoundsCheckTimerHandle))
	{
		GetWorldTimerManager().SetTimer(
			BoundsCheckTimerHandle,
			this,
			&ADodgeProjectile::CheckArenaBounds,
			BoundsCheckInterval,
			true
		);
	}
}

void ADodgeProjectile::CheckArenaBounds()
{
	if (!bHasArenaBounds || IsPendingKillPending())
	{
		return;
	}

	const FVector CurrentLocation = GetActorLocation();
	const float MaxX = ArenaHalfSizeX + ArenaPadding;
	const float MaxY = ArenaHalfSizeY + ArenaPadding;

	const bool bOutOfX = FMath::Abs(CurrentLocation.X - ArenaCenter.X) > MaxX;
	const bool bOutOfY = FMath::Abs(CurrentLocation.Y - ArenaCenter.Y) > MaxY;

	if (bOutOfX || bOutOfY)
	{
		Destroy();
	}
}

void ADodgeProjectile::OnProjectileOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	if (!OtherActor || OtherActor == this || OtherActor == GetOwner())
	{
		return;
	}

	if (OtherActor->Implements<UHitTarget>())
	{
		const bool bWasDamaged = IHitTarget::Execute_HandleProjectileHit(OtherActor, this);
		if (bWasDamaged)
		{
			Destroy();
		}
	}
}