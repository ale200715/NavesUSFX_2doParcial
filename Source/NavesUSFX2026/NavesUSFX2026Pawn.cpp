// Copyright Epic Games, Inc. All Rights Reserved.

#include "NavesUSFX2026Pawn.h"
#include "NavesUSFX2026Projectile.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"
#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Engine/CollisionProfile.h"
#include "Engine/StaticMesh.h"
#include "Kismet/GameplayStatics.h"
#include "ArmaFactory.h"
#include "Sound/SoundBase.h"

const FName ANavesUSFX2026Pawn::MoveForwardBinding("MoveForward");
const FName ANavesUSFX2026Pawn::MoveRightBinding("MoveRight");
const FName ANavesUSFX2026Pawn::FireForwardBinding("FireForward");
const FName ANavesUSFX2026Pawn::FireRightBinding("FireRight");

ANavesUSFX2026Pawn::ANavesUSFX2026Pawn()
{	
	MyArma = nullptr;
	static ConstructorHelpers::FObjectFinder<UStaticMesh> ShipMesh(TEXT("/Game/TwinStick/Meshes/TwinStickUFO.TwinStickUFO"));
	// Create the mesh component
	ShipMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ShipMesh"));
	RootComponent = ShipMeshComponent;
	ShipMeshComponent->SetCollisionProfileName(UCollisionProfile::Pawn_ProfileName);
	ShipMeshComponent->SetStaticMesh(ShipMesh.Object);
	
	// Cache our sound effect
	static ConstructorHelpers::FObjectFinder<USoundBase> FireAudio(TEXT("/Game/TwinStick/Audio/TwinStickFire.TwinStickFire"));
	FireSound = FireAudio.Object;

	// Create a camera boom...
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->SetUsingAbsoluteRotation(true); // Don't want arm to rotate when ship does
	CameraBoom->TargetArmLength = 1200.f;
	CameraBoom->SetRelativeRotation(FRotator(-80.f, 0.f, 0.f));
	CameraBoom->bDoCollisionTest = false; // Don't want to pull camera in when it collides with level

	// Create a camera...
	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("TopDownCamera"));
	CameraComponent->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	CameraComponent->bUsePawnControlRotation = false;	// Camera does not rotate relative to arm

	// Movement
	MoveSpeed = 1000.0f;
	// Weapon
	GunOffset = FVector(90.f, 0.f, 0.f);
	FireRate = 0.1f;
	bCanFire = true;
}

void ANavesUSFX2026Pawn::SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent)
{
	check(PlayerInputComponent);

	// set up gameplay key bindings
	PlayerInputComponent->BindAxis(MoveForwardBinding);
	PlayerInputComponent->BindAxis(MoveRightBinding);
	PlayerInputComponent->BindAxis(FireForwardBinding);
	PlayerInputComponent->BindAxis(FireRightBinding);

	PlayerInputComponent->BindAction("ArmaNormal", IE_Pressed, this,&ANavesUSFX2026Pawn::CambiarArmaNormal);
	PlayerInputComponent->BindAction("ArmaMisil", IE_Pressed, this,&ANavesUSFX2026Pawn::CambiarArmaMisil);
}

void ANavesUSFX2026Pawn::Tick(float DeltaSeconds)
{

	const float ForwardValue = GetInputAxisValue(MoveForwardBinding);
	const float RightValue = GetInputAxisValue(MoveRightBinding);

	const FVector MoveDirection = FVector(ForwardValue, RightValue, 0.f).GetClampedToMaxSize(1.0f);

	const FVector Movement = MoveDirection * MoveSpeed * DeltaSeconds;
	
	if (Movement.SizeSquared() > 0.0f)
	{
		const FRotator NewRotation = Movement.Rotation();
		FHitResult Hit(1.f);
		RootComponent->MoveComponent(Movement, NewRotation, true, &Hit);
		
		if (Hit.IsValidBlockingHit())
		{
			const FVector Normal2D = Hit.Normal.GetSafeNormal2D();
			const FVector Deflection = FVector::VectorPlaneProject(Movement, Normal2D) * (1.f - Hit.Time);
			RootComponent->MoveComponent(Deflection, NewRotation, true);
		}
	}
	
	const float FireForwardValue = GetInputAxisValue(FireForwardBinding);
	const float FireRightValue = GetInputAxisValue(FireRightBinding);
	const FVector FireDirection = FVector(FireForwardValue, FireRightValue, 0.f);

	FireShot(FireDirection);
}

void ANavesUSFX2026Pawn::FireShot(FVector FireDirection)
{
	if (bCanFire == true)
	{
		// If we are pressing fire stick in a direction
		if (FireDirection.SizeSquared() > 0.0f)
		{
			const FRotator FireRotation = FireDirection.Rotation();
			// Spawn projectile at an offset from this pawn
			const FVector SpawnLocation = GetActorLocation() + FireRotation.RotateVector(GunOffset);

			UWorld* const World = GetWorld();
			if (World != nullptr)
			{
				if (MyArma != nullptr)
				{
					MyArma->Disparar(World, SpawnLocation, FireRotation);
				}
				else
				{
					World->SpawnActor<ANavesUSFX2026Projectile>(SpawnLocation, FireRotation);
				}
			}

			bCanFire = false;

			GetWorld()->GetTimerManager().SetTimer(TimerHandle_ShotTimerExpired, this, &ANavesUSFX2026Pawn::ShotTimerExpired, FireRate);

			if (FireSound != nullptr)
			{
				UGameplayStatics::PlaySoundAtLocation(this, FireSound, GetActorLocation());
			}

			bCanFire = false;
		}
	}
}

void ANavesUSFX2026Pawn::ShotTimerExpired()
{
	bCanFire = true;
}

void ANavesUSFX2026Pawn::SetArma(CArma* NuevaArma)
{
	if (MyArma) delete MyArma;
	MyArma = NuevaArma;
}

ANavesUSFX2026Pawn::~ANavesUSFX2026Pawn()
{
	if (MyArma)
	{
		delete MyArma;
		MyArma = nullptr;
	}
}

void ANavesUSFX2026Pawn::CambiarArmaNormal()
{
	SetArma(new CArmaNormal());
	GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Cyan, TEXT("Cambio de arma a Bala Normal (rapida)"));
}

void ANavesUSFX2026Pawn::CambiarArmaMisil()
{
	SetArma(new CArmaMisil());
	GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Orange, TEXT("Cambio de arma a Misil(lento)"));
}