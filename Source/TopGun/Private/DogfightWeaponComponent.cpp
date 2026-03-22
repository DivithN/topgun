// Fill out your copyright notice in the Description page of Project Settings.


#include "DogfightWeaponComponent.h"
#include "Components/ArrowComponent.h"
#include "DamageableInterface.h"
#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Missile.h"



// Sets default values for this component's properties
UDogfightWeaponComponent::UDogfightWeaponComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...

}


// Called when the game starts
void UDogfightWeaponComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
	OwningActor = Cast<AActor>(GetOwner());

	if(OwningActor)
	{
		TArray<UArrowComponent*> ArrowComponents;
		OwningActor->GetComponents<UArrowComponent>(ArrowComponents);
		for(UArrowComponent* ArrowComp : ArrowComponents)
		{
			if(ArrowComp->ComponentTags.Contains(FName("GatlingMuzzle")))
			{
				if(!GatlingMuzzles1)
				{
					GatlingMuzzles1 = ArrowComp;
				}
				else if(!GatlingMuzzles2)
				{
					GatlingMuzzles2 = ArrowComp;
				}
			}
			if(ArrowComp->ComponentTags.Contains(FName("MissileMuzzle")))
			{
				MissileMuzzleLocations.Add(ArrowComp);
			}
		}
	}


}


// Called every frame
void UDogfightWeaponComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...

	if (bIsFiringGatling)
	{
		UpdateGatlingFire(DeltaTime);
	}

	if(CurrentCooldown > 0.f)
	{
		CurrentCooldown -= DeltaTime;
		if(CurrentCooldown < 0.f)
		{
			CurrentCooldown = 0.f;
			OnCoolDown.Broadcast(true);
		}
	}
}

void UDogfightWeaponComponent::StartFiringGatling()
{
	bIsFiringGatling = true;

	if(GatlingShotsFired >= GatlingMaxAmmo)
	{
		if (GatlingEmptySound)
		{
			if (!OwningActor)
			{
				return;
			}
			FVector Location = OwningActor->GetActorLocation();
			UGameplayStatics::PlaySoundAtLocation(this, GatlingEmptySound, Location);
		}
	}
}

void UDogfightWeaponComponent::StopFiringGatling()
{
	bIsFiringGatling = false;
	if (GatlingFireAudioComponent)
	{
		GatlingFireAudioComponent->Stop();
		GatlingFireAudioComponent = nullptr;
	}
}

void UDogfightWeaponComponent::FireMissile()
{
	if(!OwningActor || !MissileProjectileClass || MissileMuzzleLocations.Num() == 0 || CurrentCooldown > 0.f)
	{
		return;
	}
	if(CurrentFiredMissiles >= MaxMissileAmmo)
	{
		return;
	}

	FHitResult HitResult;

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(OwningActor);

	//Sphere trace parameters
	bool bHit = GetWorld()->GetWorld()->SweepSingleByChannel(
		HitResult,
		OwningActor->GetActorLocation(),
		OwningActor->GetActorLocation() + OwningActor->GetActorForwardVector() * MissileLockOnRange,
		FQuat::Identity,
		ECC_Visibility,
		FCollisionShape::MakeSphere(500.f),
		QueryParams
	);

	// For debugging, draw the sphere trace
	DrawDebugSphere(GetWorld(), OwningActor->GetActorLocation() + OwningActor->GetActorForwardVector() * MissileLockOnRange, 500.f, 12, bHit ? FColor::Red : FColor::Green, false, 10.f);

	if(bHit)
	{
		AActor* HitActor = HitResult.GetActor();
		if(HitActor && CanLockOnTarget(HitActor))
		{
			FireMissileAtTarget(HitActor);
			return;
		}
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = OwningActor;
	SpawnParams.Instigator = OwningActor->GetInstigator();

	const int32 MuzzleIndex = currentFireLocationIndex % MissileMuzzleLocations.Num();

	FVector SpawnLocation = MissileMuzzleLocations[MuzzleIndex]->GetComponentLocation();
	FRotator SpawnRotation = MissileMuzzleLocations[MuzzleIndex]->GetComponentRotation();

	GetWorld()->SpawnActor<AMissile>(MissileProjectileClass, SpawnLocation, SpawnRotation, SpawnParams);
	CurrentCooldown = cooldownTime;
	if(currentFireLocationIndex >= MissileMuzzleLocations.Num())
	{
		currentFireLocationIndex = 0;
	}
	else
	{
		currentFireLocationIndex++;
	}

	CurrentFiredMissiles++;
	OnMissileFired.Broadcast(MaxMissileAmmo - CurrentFiredMissiles, MaxMissileAmmo);
}

void UDogfightWeaponComponent::FireMissileAtTarget(AActor* Target)
{
	if (!OwningActor || !MissileProjectileClass || MissileMuzzleLocations.Num() == 0 || CurrentCooldown > 0.f)
	{
		return;
	}
	if(!CanLockOnTarget(Target))
	{
		return;
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = OwningActor;
	SpawnParams.Instigator = OwningActor->GetInstigator();

	const int32 MuzzleIndex = currentFireLocationIndex % MissileMuzzleLocations.Num();

	FVector SpawnLocation = MissileMuzzleLocations[MuzzleIndex]->GetComponentLocation();
	FRotator SpawnRotation = MissileMuzzleLocations[MuzzleIndex]->GetComponentRotation();

	AMissile* Missile = GetWorld()->SpawnActor<AMissile>(
		MissileProjectileClass,
		SpawnLocation,
		SpawnRotation,
		SpawnParams
	);

	if (Missile)
	{
		Missile->SetNewTargetForMissile(Target);
		CurrentCooldown = cooldownTime;
	}

	if (currentFireLocationIndex >= MissileMuzzleLocations.Num())
	{
		currentFireLocationIndex = 0;
	}
	else
	{
		currentFireLocationIndex++;
	}

	CurrentFiredMissiles++;
	OnMissileFired.Broadcast(MaxMissileAmmo - CurrentFiredMissiles, MaxMissileAmmo);
}

void UDogfightWeaponComponent::UpdateGatlingFire(float DeltaTime)
{
	if (!OwningActor)
	{
		return;
	}

	if(!GatlingMuzzles1 || !GatlingMuzzles2)
	{
		return;
	}

	if (!bIsFiringGatling || GatlingFireRate <= 0.f)
	{
		return;
	}

	GatlingFireAccumulator += DeltaTime;

	const float TimeBetweenShots = 1.f / GatlingFireRate;

	while(GatlingFireAccumulator >= TimeBetweenShots)
	{
		FireGatlingShot();
		GatlingFireAccumulator -= TimeBetweenShots;
	}
	
}

void UDogfightWeaponComponent::FireGatlingShot()
{
	if(!GatlingMuzzles1 || !GatlingMuzzles2)
	{
		return;
	}
	if(!OwningActor)
	{
		return;
	}

	if(GatlingShotsFired >= GatlingMaxAmmo)
	{
		StopFiringGatling();

		return;
	}

	if (!GatlingFireAudioComponent)
	{
		if (!GatlingFireSound)
		{
			return;
		}
		if(!OwningActor)
		{
			return;
		}
		USceneComponent* RootComp = Cast<USceneComponent>(OwningActor->GetRootComponent());
		if(!RootComp)
		{
			return;
		}
		GatlingFireAudioComponent = UGameplayStatics::SpawnSoundAttached(GatlingFireSound, RootComp);
	}



	FVector Shot1Start = GatlingMuzzles1->GetComponentLocation();
	FVector Shot1End = Shot1Start + GatlingMuzzles1->GetForwardVector() * GatlingRange;

	FVector Shot2Start = GatlingMuzzles2->GetComponentLocation();
	FVector Shot2End = Shot2Start + GatlingMuzzles2->GetForwardVector() * GatlingRange;

	FHitResult HitResult1;
	FHitResult HitResult2;

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(OwningActor);

	bool bHit1 = GetWorld()->LineTraceSingleByChannel(HitResult1, Shot1Start, Shot1End, ECC_Visibility, QueryParams);

	bool bHit2 = GetWorld()->LineTraceSingleByChannel(HitResult2, Shot2Start, Shot2End, ECC_Visibility, QueryParams);

	// For debugging, draw the shot lines

	DrawDebugLine(GetWorld(), Shot1Start, Shot1End, bHit1 ? FColor::Red : FColor::Green, false, 1.f, 0, 1.f);
	DrawDebugLine(GetWorld(), Shot2Start, Shot2End, bHit2 ? FColor::Red : FColor::Green, false, 1.f, 0, 1.f);

	GatlingShotsFired += 2;

	OnBulletFired.Broadcast(GatlingMaxAmmo - GatlingShotsFired, GatlingMaxAmmo);

	

	if(bHit1 || bHit2)
	{

		UE_LOG(LogTemp, Log, TEXT("Gatling shot hit: %s and %s"), bHit1 ? *HitResult1.GetActor()->GetName() : TEXT("None"), bHit2 ? *HitResult2.GetActor()->GetName() : TEXT("None"));

		AActor* HitActor1 = bHit1 ? HitResult1.GetActor() : nullptr;
		AActor* HitActor2 = bHit2 ? HitResult2.GetActor() : nullptr;

		if(HitActor1 && HitActor1->Implements<UDamageableInterface>())
		{
			IDamageableInterface::Execute_ReceiveDamage(HitActor1, GatlingDamage, OwningActor);
		}
		if(HitActor2 && HitActor2->Implements<UDamageableInterface>())
		{
			IDamageableInterface::Execute_ReceiveDamage(HitActor2, GatlingDamage, OwningActor);
		}
	}

}

bool UDogfightWeaponComponent::CanLockOnTarget(AActor* Target) const
{
	if (!OwningActor || !Target)
	{
		return false;
	}

	if (Target == OwningActor)
	{
		return false;
	}

	const FVector OwnerLocation = OwningActor->GetActorLocation();
	const FVector TargetLocation = Target->GetActorLocation();

	const FVector ToTarget = (TargetLocation - OwnerLocation);
	const float DistanceSq = ToTarget.SizeSquared();

	if (DistanceSq > FMath::Square(MissileLockOnRange))
	{
		return false;
	}

	const FVector ToTargetDir = ToTarget.GetSafeNormal();
	const float Dot = FVector::DotProduct(OwningActor->GetActorForwardVector(), ToTargetDir);

	if (Dot < MissileLockDotThreshold)
	{
		return false;
	}

	return true;
}

