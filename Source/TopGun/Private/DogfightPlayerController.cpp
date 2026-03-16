// Fill out your copyright notice in the Description page of Project Settings.


#include "DogfightPlayerController.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"

#include "DogfightPawn.h"

ADogfightPlayerController::ADogfightPlayerController()
{
}

void ADogfightPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if(ULocalPlayer* LocalPlayer = GetLocalPlayer())
	{
		if(DefaultMappingContext)
		{
			LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>()->AddMappingContext(DefaultMappingContext, 0);
		}
	}

	DogfightPawn = Cast<ADogfightPawn>(GetPawn());
}

void ADogfightPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(InputComponent);
	if (!EnhancedInputComponent) return;

	EnhancedInputComponent->BindAction(IA_Throttle, ETriggerEvent::Triggered, this, &ADogfightPlayerController::Throttle);
	EnhancedInputComponent->BindAction(IA_Turn, ETriggerEvent::Triggered, this, &ADogfightPlayerController::Turn);
	EnhancedInputComponent->BindAction(IA_Pitch, ETriggerEvent::Triggered, this, &ADogfightPlayerController::Pitch);

	EnhancedInputComponent->BindAction(IA_Fire, ETriggerEvent::Started, this, &ADogfightPlayerController::StartFire);
	EnhancedInputComponent->BindAction(IA_Fire, ETriggerEvent::Completed, this, &ADogfightPlayerController::StopFire);

	EnhancedInputComponent->BindAction(IA_ToggleCamera, ETriggerEvent::Started, this, &ADogfightPlayerController::ToggleCamera);
}

ADogfightPawn* ADogfightPlayerController::GetDogfightPawn() const
{
	return DogfightPawn;
}

void ADogfightPlayerController::Throttle(const FInputActionValue& Value)
{
}

void ADogfightPlayerController::Turn(const FInputActionValue& Value)
{
}

void ADogfightPlayerController::Pitch(const FInputActionValue& Value)
{
}

void ADogfightPlayerController::StartFire(const FInputActionValue& Value)
{
}

void ADogfightPlayerController::StopFire(const FInputActionValue& Value)
{
}

void ADogfightPlayerController::ToggleCamera(const FInputActionValue& Value)
{
	if(GetDogfightPawn())
	{
		GetDogfightPawn()->ToggleCameraView();
	}
}
