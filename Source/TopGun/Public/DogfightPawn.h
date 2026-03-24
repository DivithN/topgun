// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"

#include "DamageableInterface.h"

#include "DogfightPawn.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UBoxComponent;
class UArrowComponent;
class UDogfightWeaponComponent;
class UHealthComponent;

UENUM(BlueprintType)
enum class WeaponType : uint8
{
	Gatling UMETA(DisplayName = "Gatling"),
	Missile UMETA(DisplayName = "Missile")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSwitchWeaponSignature, WeaponType, NewWeaponType);

UCLASS()
class TOPGUN_API ADogfightPawn : public APawn, public IDamageableInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ADogfightPawn();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USceneComponent* Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USceneComponent* MeshRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	USpringArmComponent* SpringArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	UCameraComponent* ThirdPersonCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	UCameraComponent* FirstPersonCamera;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	bool bUseFirstPersonView = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	UBoxComponent* CollisionBox;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Components")
	WeaponType CurrentWeapon = WeaponType::Gatling;

	//Gatling weapon Arrow Component

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon")
	UArrowComponent* GatlingMuzzle1;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon")
	UArrowComponent* GatlingMuzzle2;

	//weapon component
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon")
	UDogfightWeaponComponent* WeaponComponent;

	//health component
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Health")
	UHealthComponent* HealthComponent;


	UPROPERTY(BlueprintAssignable, Category = "Weapon")
	FOnSwitchWeaponSignature OnSwitchWeapon;

	UFUNCTION()
	void HandleDeath(AActor* DeadActor);

	UFUNCTION()
	void HandleBulletFired(int bulletCount, int totalBullets);

	//isAlive


	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

public:
	UFUNCTION(BlueprintCallable, Category = "Camera")
	void SetFirstPersonView(bool bFirstPerson);

	UFUNCTION(BlueprintCallable, Category = "Camera")
	void ToggleCameraView();

	//damage Interface
	virtual void ReceiveDamage_Implementation(float DamageAmount, AActor* DamageCauser) override;


protected:

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	float CurrentThrottleInput = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	float CurrentPitchInput = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	float CurrentTurnInput = 0.f;

	UPROPERTY(EditAnyWhere, BlueprintReadOnly, Category = "Input")
	float CurrentRollInput = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	bool bIsFiring = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat")
	bool bIsDestroyed = false;

public:

	UFUNCTION(BlueprintCallable, Category = "Input")
	void SetJetThrottleInput(float Throttle);

	UFUNCTION(BlueprintCallable, Category = "Input")
	void SetJetPitchInput(float Pitch);

	UFUNCTION(BlueprintCallable, Category = "Input")
	void SetTurnInput(float Turn);

	UFUNCTION(BlueprintCallable, Category = "Input")
	void SetJetRollInput(float Roll);

	UFUNCTION(BlueprintCallable, Category = "Input")
	void SetIsFiring(bool bFiring);

	UFUNCTION(BlueprintCallable, Category = "Input")
	void LookBack(float angle);

	UFUNCTION(BlueprintImplementableEvent, Category = "Jet")
	void Destroyed_BP();

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void StartFiring();

	UFUNCTION(BlueprintImplementableEvent, Category = "Combat")
	void StartFiring_BP();


	UFUNCTION(BlueprintCallable, Category = "Combat")
	void StopFiring();

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void TryFireMissile();

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void SwitchWeapon();

	UFUNCTION(BlueprintCallable, Category = "Combat")
	bool getIsDestroyed() {
		return bIsDestroyed;
	}




protected:

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	float MinSpeed = 1200.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	float MaxSpeed = 3500.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	float Acceleration = 1400.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	float Deceleration = 1000.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	float TurnSpeedYaw = 75.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	float TurnSpeedPitch = 60.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	float TurnSpeedRoll = 50.f;



	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")	
	float CurrentSpeed = 0.f;





protected:
	
	void UpdateMovement(float DeltaTime);
	void UpdateJetRotation(float DeltaTime);
	void UpdateVisualRoll(float DeltaTime);
	void UpdateWeapons(float DeltaTime);




	void DestroyJet();

};
