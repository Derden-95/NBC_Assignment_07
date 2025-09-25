// Fill out your copyright notice in the Description page of Project Settings.


#include "HWPawnController.h"
#include "HWPawn.h"
#include "EnhancedInputSubsystems.h"

AHWPawnController::AHWPawnController()
	:InputMappingContext(nullptr),
	MoveAction(nullptr),
	LookAction(nullptr),
	RollAction(nullptr)
{
}

void AHWPawnController::BeginPlay()
{
	Super::BeginPlay();

	if (ULocalPlayer* LocalPlayer = GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* SubSystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			if (InputMappingContext)
			{
				SubSystem->AddMappingContext(InputMappingContext, 0);
			}
		}
	}
}
