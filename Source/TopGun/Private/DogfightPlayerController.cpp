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
	EnhancedInputComponent->BindAction(IA_Throttle, ETriggerEvent::Completed, this, &ADogfightPlayerController::ThrottleCompleted);

	EnhancedInputComponent->BindAction(IA_Turn, ETriggerEvent::Triggered, this, &ADogfightPlayerController::Turn);
	EnhancedInputComponent->BindAction(IA_Turn, ETriggerEvent::Completed, this, &ADogfightPlayerController::TurnCompleted);

	EnhancedInputComponent->BindAction(IA_Pitch, ETriggerEvent::Triggered, this, &ADogfightPlayerController::Pitch);
	EnhancedInputComponent->BindAction(IA_Pitch, ETriggerEvent::Completed, this, &ADogfightPlayerController::PitchCompleted);

	EnhancedInputComponent->BindAction(IA_Roll, ETriggerEvent::Triggered, this, &ADogfightPlayerController::Roll);
	EnhancedInputComponent->BindAction(IA_Roll, ETriggerEvent::Completed, this, &ADogfightPlayerController::RollCompleted);

	EnhancedInputComponent->BindAction(IA_Fire, ETriggerEvent::Started, this, &ADogfightPlayerController::StartFire);
	EnhancedInputComponent->BindAction(IA_Fire, ETriggerEvent::Completed, this, &ADogfightPlayerController::StopFire);
	EnhancedInputComponent->BindAction(IA_SwitchWeapon, ETriggerEvent::Started, this, &ADogfightPlayerController::SwitchWeapon);

	EnhancedInputComponent->BindAction(IA_ToggleCamera, ETriggerEvent::Started, this, &ADogfightPlayerController::ToggleCamera);
	EnhancedInputComponent->BindAction(IA_LookBack, ETriggerEvent::Started, this, &ADogfightPlayerController::StarLookBack);
	EnhancedInputComponent->BindAction(IA_LookBack, ETriggerEvent::Completed, this, &ADogfightPlayerController::StopLookBack);
}

ADogfightPawn* ADogfightPlayerController::GetDogfightPawn() const
{
	return DogfightPawn;
}

void ADogfightPlayerController::Throttle(const FInputActionValue& Value)
{
	if(GetDogfightPawn())
	{
		GetDogfightPawn()->SetJetThrottleInput(Value.Get<float>());
	}
}

void ADogfightPlayerController::ThrottleCompleted(const FInputActionValue& Value)
{
	if(GetDogfightPawn())
	{
		GetDogfightPawn()->SetJetThrottleInput(0.f);
	}
}

void ADogfightPlayerController::Turn(const FInputActionValue& Value)
{
	if(GetDogfightPawn())
	{
		GetDogfightPawn()->SetTurnInput(Value.Get<float>());
	}
}

void ADogfightPlayerController::TurnCompleted(const FInputActionValue& Value)
{
	if(GetDogfightPawn())
	{
		GetDogfightPawn()->SetTurnInput(0.f);
	}
}

void ADogfightPlayerController::Pitch(const FInputActionValue& Value)
{
	if(GetDogfightPawn())
	{
		GetDogfightPawn()->SetJetPitchInput(Value.Get<float>());
	}
}

void ADogfightPlayerController::PitchCompleted(const FInputActionValue& Value)
{
	if(GetDogfightPawn())
	{
		GetDogfightPawn()->SetJetPitchInput(0.f);
	}
}

void ADogfightPlayerController::Roll(const FInputActionValue& Value)
{
	if(GetDogfightPawn())
	{
		GetDogfightPawn()->SetJetRollInput(Value.Get<float>());
	}
}

void ADogfightPlayerController::RollCompleted(const FInputActionValue& Value)
{
	if(GetDogfightPawn())
	{
		GetDogfightPawn()->SetJetRollInput(0.f);
	}
}

void ADogfightPlayerController::StartFire(const FInputActionValue& Value)
{
	if(GetDogfightPawn())
	{
		GetDogfightPawn()->StartFiring();
	}
}

void ADogfightPlayerController::StopFire(const FInputActionValue& Value)
{
	if(GetDogfightPawn())
	{
		GetDogfightPawn()->StopFiring();
	}
}

void ADogfightPlayerController::SwitchWeapon(const FInputActionValue& Value)
{
	if(GetDogfightPawn())
	{
		GetDogfightPawn()->SwitchWeapon();
	}
}

void ADogfightPlayerController::ToggleCamera(const FInputActionValue& Value)
{
	if(GetDogfightPawn())
	{
		GetDogfightPawn()->ToggleCameraView();
	}
}

void ADogfightPlayerController::StarLookBack()
{
	if(GetDogfightPawn())
	{
		GetDogfightPawn()->LookBack(180.f);
	}
}

void ADogfightPlayerController::StopLookBack()
{
	if(GetDogfightPawn())
	{
		GetDogfightPawn()->LookBack(0.f);
	}
}
