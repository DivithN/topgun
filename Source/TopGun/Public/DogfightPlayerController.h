// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"

#include "InputActionValue.h"

#include "DogfightPlayerController.generated.h"


class ADogfightPawn;

class UInputMappingContext;
class UInputAction;

/**
 * 
 */
UCLASS()
class TOPGUN_API ADogfightPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ADogfightPlayerController();

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TObjectPtr<UInputAction> IA_Throttle;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TObjectPtr<UInputAction> IA_Turn;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TObjectPtr<UInputAction> IA_Pitch;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TObjectPtr<UInputAction> IA_Roll;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TObjectPtr<UInputAction> IA_Fire;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TObjectPtr<UInputAction> IA_ToggleCamera;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	TObjectPtr<UInputAction> IA_SwitchWeapon;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> IA_LookBack;

	ADogfightPawn* DogfightPawn = nullptr;

protected:

	ADogfightPawn* GetDogfightPawn() const;

	// Input handlers
	//Movement
	void Throttle(const FInputActionValue& Value);
	void ThrottleCompleted(const FInputActionValue& Value);

	void Turn(const FInputActionValue& Value);
	void TurnCompleted(const FInputActionValue& Value);

	void Pitch(const FInputActionValue& Value);
	void PitchCompleted(const FInputActionValue& Value);

	void Roll(const FInputActionValue& Value);
	void RollCompleted(const FInputActionValue& Value);

	//Combat
	void StartFire(const FInputActionValue& Value);
	void StopFire(const FInputActionValue& Value);
	void SwitchWeapon(const FInputActionValue& Value);

	//Camera
	void ToggleCamera(const FInputActionValue& Value);

	void StarLookBack();
	void StopLookBack();



	
};
