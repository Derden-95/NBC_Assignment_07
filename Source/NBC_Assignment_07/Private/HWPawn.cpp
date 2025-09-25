// Fill out your copyright notice in the Description page of Project Settings.


#include "HWPawn.h"
#include "Components/CapsuleComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputComponent.h"
#include "HWPawnController.h"
#include "DrawDebugHelpers.h"

// Sets default values
AHWPawn::AHWPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SceneRoot = CreateDefaultSubobject<UCapsuleComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	SkeletalComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMesh"));
	SkeletalComp->SetupAttachment(SceneRoot);
	SkeletalComp->SetSimulatePhysics(false);

	static ConstructorHelpers::FObjectFinder<USkeletalMesh> SkeletalAsset(TEXT("/Engine/Tutorial/SubEditors/TutorialAssets/Character/TutorialTPP.TutorialTPP"));
	if (SkeletalAsset.Succeeded())
	{
		SkeletalComp->SetSkeletalMesh(SkeletalAsset.Object);
	}

	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArmComp->SetupAttachment(SceneRoot);
	SpringArmComp->TargetArmLength = 300.0f;
	SpringArmComp->bUsePawnControlRotation = true;

	CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	CameraComp->SetupAttachment(SpringArmComp, USpringArmComponent::SocketName);
	CameraComp->bUsePawnControlRotation = false;

	ZVelocity = 0.0f;
	bIsGrounded = false;
}

// Called when the game starts or when spawned
void AHWPawn::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AHWPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	bIsGrounded = GroundTrace();
	if (!bIsGrounded)
	{
		ZVelocity += -500.f * DeltaTime; 
	}
	else
	{
		ZVelocity = 0;
	}

	if (TerminalVelocity < ZVelocity)
	{
		ZVelocity = TerminalVelocity;
	}
	AddActorWorldOffset(FVector(0.f, 0.f, ZVelocity * DeltaTime), true);
}

// Called to bind functionality to input
void AHWPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (AHWPawnController* PlayerController = Cast<AHWPawnController>(GetController()))
		{
			if (PlayerController->MoveAction)
			{
				EnhancedInput->BindAction(
					PlayerController->MoveAction,
					ETriggerEvent::Triggered,
					this,
					&AHWPawn::Move
				);
			}
		}

		if (AHWPawnController* PlayerController = Cast<AHWPawnController>(GetController()))
		{
			if (PlayerController->LookAction)
			{
				EnhancedInput->BindAction(
					PlayerController->LookAction,
					ETriggerEvent::Triggered,
					this,
					&AHWPawn::Look
				);
			}
		}

		if (AHWPawnController* PlayerController = Cast<AHWPawnController>(GetController()))
		{
			if (PlayerController->RollAction)
			{
				EnhancedInput->BindAction(
					PlayerController->RollAction,
					ETriggerEvent::Triggered,
					this,
					&AHWPawn::Roll
				);
			}
		}
	}
}

void AHWPawn::Move(const FInputActionValue& value)
{
	if (!Controller) return;

	const FVector MoveInput = value.Get<FVector>();
	float MoveSpeed = 1000.0f;
	if (bIsGrounded)
	{
		MoveSpeed *= 0.7f;
	}

	if (!FMath::IsNearlyZero(MoveInput.X))
	{
		AddActorLocalOffset(FVector::ForwardVector * MoveInput.X * MoveSpeed * GetWorld()->GetDeltaSeconds(), true);
	}

	if (!FMath::IsNearlyZero(MoveInput.Y))
	{
		AddActorLocalOffset(FVector::RightVector * MoveInput.Y * MoveSpeed * GetWorld()->GetDeltaSeconds(), true);
	}

	if (!FMath::IsNearlyZero(MoveInput.Z))
	{
		AddActorLocalOffset(FVector::UpVector * MoveInput.Z * MoveSpeed * GetWorld()->GetDeltaSeconds(), true);
	}
}

void AHWPawn::Look(const FInputActionValue& value)
{
	FVector2D LookInput = value.Get<FVector2D>();
	const float LookSpeed = 100.0f;

	AddActorLocalRotation(FRotator(LookInput.Y, LookInput.X, 0) * LookSpeed * GetWorld()->GetDeltaSeconds());
}

void AHWPawn::Roll(const FInputActionValue& value)
{
	float RollInput = value.Get<float>();
	const float LookSpeed = 100.0f;

	AddActorLocalRotation(FRotator(0, 0, RollInput) * LookSpeed * GetWorld()->GetDeltaSeconds());
}

bool AHWPawn::GroundTrace()
{
	FVector Start = GetActorLocation() + FVector(0, 0, - Cast<UCapsuleComponent>(SceneRoot)->GetScaledCapsuleHalfHeight() - 1.0f);
	FVector End = Start + FVector(0, 0, -10.f);
	FHitResult Hit;
	DrawDebugLine(GetWorld(), Start, End, FColor::Red, false, 0.f, 0, 1.f);
	return GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_WorldStatic);
}