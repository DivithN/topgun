// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "WeaponTypes.h"

#include "DogfightWeaponComponent.generated.h"

class UArrowComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnBulletFiredSignature, int32, remainingBullets, int32, totalBullets);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class TOPGUN_API UDogfightWeaponComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UDogfightWeaponComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

protected:

	UPROPERTY()
	AActor* OwningActor;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon | Gatling")
	float GatlingFireRate = 20.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon | Gatling")
	float GatlingRange = 20000.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon | Gatling")
	float GatlingFireAccumulator = 0.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon | Gatling")
	float GatlingDamage = 10.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon | Gatling")
	int32 GatlingShotsFired = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon | Gatling")
	int32 GatlingMaxAmmo = 250;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon | Gatling")
	UArrowComponent* GatlingMuzzles1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon | Gatling")
	UArrowComponent* GatlingMuzzles2;

	UPROPERTY(visibleAnywhere, BlueprintReadOnly, Category = "Weapon | Gatling")
	bool bIsFiringGatling = false;

	//store audio file
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon | Gatling")
	USoundBase* GatlingFireSound;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon | Gatling")
	USoundBase* GatlingEmptySound;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapons")
	UAudioComponent* GatlingFireAudioComponent;

public:

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	void StartFiringGatling();

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	void StopFiringGatling();

	UPROPERTY(BlueprintAssignable, Category = "Weapon")
	FOnBulletFiredSignature OnBulletFired;

	//UFUNCTION(BlueprintCallable, Category = "Weapon")
	//USoundBase* GetGatlingFireSound() const { return GatlingFireSound; }

	//UFUNCTION(BlueprintCallable, Category = "Weapon")
	//USoundBase* GetGatlingEmptySound() const { return GatlingEmptySound; }

protected:
	void UpdateGatlingFire(float DeltaTime);
	void FireGatlingShot();


};
