// TopDownPlayer.cpp
#include "TopDownPlayer.h"
#include "DodgeGameMode.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/World.h"
#include "TimerManager.h"

ATopDownPlayer::ATopDownPlayer()
{
	PrimaryActorTick.bCanEverTick = false;

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 720.f, 0.f);

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = CameraArmLength;
	CameraBoom->SetRelativeRotation(FRotator(CameraPitchAngle, 0.f, 0.f));

	CameraBoom->bUsePawnControlRotation = false;
	CameraBoom->bInheritPitch = false;
	CameraBoom->bInheritYaw = false;
	CameraBoom->bInheritRoll = false;
	CameraBoom->bDoCollisionTest = false;

	TopDownCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("TopDownCamera"));
	TopDownCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	TopDownCamera->bUsePawnControlRotation = false;

	CurrentLives = MaxLives;
}

void ATopDownPlayer::BeginPlay()
{
	Super::BeginPlay();

	InitialSpawnLocation = GetActorLocation();
	InitialSpawnRotation = GetActorRotation();

	CurrentLives = MaxLives;
	bIsInvincible = false;

	if (CameraBoom)
	{
		CameraBoom->TargetArmLength = CameraArmLength;
		CameraBoom->SetRelativeRotation(FRotator(CameraPitchAngle, 0.f, 0.f));
	}

	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			if (DefaultMappingContext)
			{
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}
	}

	OnLivesChanged.Broadcast(CurrentLives, MaxLives);
}

void ATopDownPlayer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (MoveAction)
		{
			EnhancedInput->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ATopDownPlayer::Move);
		}
	}
}

void ATopDownPlayer::Move(const FInputActionValue& Value)
{
	if (UWorld* World = GetWorld())
	{
		if (const ADodgeGameMode* DodgeGM = World->GetAuthGameMode<ADodgeGameMode>())
		{
			if (DodgeGM->GetCurrentGameState() != EDodgeGameState::Playing)
			{
				return;
			}
		}
	}

	const FVector2D MovementVector = Value.Get<FVector2D>();

	if (Controller && !MovementVector.IsNearlyZero())
	{
		AddMovementInput(FVector::ForwardVector, MovementVector.Y);
		AddMovementInput(FVector::RightVector, MovementVector.X);
	}
}

bool ATopDownPlayer::HandleProjectileHit_Implementation(AActor* ProjectileInstigator)
{
	if (bIsInvincible || CurrentLives <= 0)
	{
		return false;
	}

	CurrentLives = FMath::Max(0, CurrentLives - 1);
	OnLivesChanged.Broadcast(CurrentLives, MaxLives);

	if (CurrentLives <= 0)
	{
		if (UWorld* World = GetWorld())
		{
			World->GetTimerManager().ClearTimer(InvulnerabilityTimerHandle);
		}

		bIsInvincible = false;
		OnPlayerDied.Broadcast();
		return true;
	}

	if (InvulnerabilityDuration > 0.f)
	{
		if (UWorld* World = GetWorld())
		{
			bIsInvincible = true;
			World->GetTimerManager().SetTimer(
				InvulnerabilityTimerHandle,
				this,
				&ATopDownPlayer::EndInvulnerability,
				InvulnerabilityDuration,
				false
			);
		}
	}

	return true;
}

void ATopDownPlayer::ResetPlayer()
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(InvulnerabilityTimerHandle);
	}

	bIsInvincible = false;
	CurrentLives = MaxLives;

	SetActorLocationAndRotation(
		InitialSpawnLocation,
		InitialSpawnRotation,
		false,
		nullptr,
		ETeleportType::TeleportPhysics
	);

	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement())
	{
		MoveComp->StopMovementImmediately();
	}

	OnLivesChanged.Broadcast(CurrentLives, MaxLives);
}

void ATopDownPlayer::EndInvulnerability()
{
	bIsInvincible = false;
}