// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "HWPawn.generated.h"

class USpringArmComponent;
class UCameraComponent;
struct FInputActionValue;

UCLASS()
class NBC_ASSIGNMENT_07_API AHWPawn : public APawn
{
	GENERATED_BODY()

public:
	AHWPawn();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UFUNCTION()
	void Move(const FInputActionValue& value);
	UFUNCTION()
	void Look(const FInputActionValue& value);
	UFUNCTION()
	void Roll(const FInputActionValue& value);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Root")
	USceneComponent* SceneRoot;
	UPROPERTY(VisibleAnywhere, Category = "Skeletal")
	USkeletalMeshComponent* SkeletalComp;
	UPROPERTY(VisibleAnywhere, Category = "Camera")
	USpringArmComponent* SpringArmComp;
	UPROPERTY(VisibleAnywhere, Category = "Camera")
	UCameraComponent* CameraComp;

private:
	bool GroundTrace();

	float ZVelocity;
	const float TerminalVelocity = 1000.0f;
	bool bIsGrounded;
};
