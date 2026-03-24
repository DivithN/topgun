// Fill out your copyright notice in the Description page of Project Settings.


#include "DogfightPawn.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/BoxComponent.h"
#include "Components/ArrowComponent.h"
#include "DogfightWeaponComponent.h"
#include "HealthComponent.h"
#include "Missile.h"




// Sets default values
ADogfightPawn::ADogfightPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	MeshRoot = CreateDefaultSubobject<USceneComponent>(TEXT("MeshRoot"));
	MeshRoot->SetupAttachment(Root);

	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
	CollisionBox->SetupAttachment(Root);
	CollisionBox->SetBoxExtent(FVector(700.f, 700.f, 200.f));

	CollisionBox->SetCollisionProfileName(FName("BlockAllDynamic"));
	CollisionBox->SetGenerateOverlapEvents(true);


	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(Root);

	SpringArm->TargetArmLength = 1500.f;
	SpringArm->bUsePawnControlRotation = false;
	SpringArm->bEnableCameraLag = true;
	SpringArm->CameraLagSpeed = 10.f;

	ThirdPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("ThirdPersonCamera"));
	ThirdPersonCamera->SetupAttachment(SpringArm);

	FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	FirstPersonCamera->SetupAttachment(Root);

	bUseFirstPersonView = false;

	//weapon stuff

	WeaponComponent = CreateDefaultSubobject<UDogfightWeaponComponent>(TEXT("WeaponComponent"));

	GatlingMuzzle1 = CreateDefaultSubobject<UArrowComponent>(TEXT("GatlingMuzzle1"));
	GatlingMuzzle1->SetupAttachment(MeshRoot);
	GatlingMuzzle1->ComponentTags.Add(FName("GatlingMuzzle"));

	GatlingMuzzle2 = CreateDefaultSubobject<UArrowComponent>(TEXT("GatlingMuzzle2"));
	GatlingMuzzle2->SetupAttachment(MeshRoot);
	GatlingMuzzle2->ComponentTags.Add(FName("GatlingMuzzle"));

	//health stuff
	HealthComponent = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComponent"));

}

// Called when the game starts or when spawned
void ADogfightPawn::BeginPlay()
{
	Super::BeginPlay();

	SetFirstPersonView(bUseFirstPersonView);

	if(CollisionBox)
	{
		CollisionBox->OnComponentBeginOverlap.AddDynamic(this, &ADogfightPawn::OnOverlapBegin);
	}

	if(HealthComponent)
	{
		HealthComponent->OnDeath.AddDynamic(this, &ADogfightPawn::HandleDeath);
	}

	if(WeaponComponent)
	{
		WeaponComponent->OnBulletFired.AddDynamic(this, &ADogfightPawn::HandleBulletFired);
	}
	
}

// Called every frame
void ADogfightPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);


	if (!bIsDestroyed)
	{
		//movement stuff
		UpdateMovement(DeltaTime);
		UpdateJetRotation(DeltaTime);
		UpdateVisualRoll(DeltaTime);

		//Weapons stuff
		UpdateWeapons(DeltaTime);
	}
}

// Called to bind functionality to input
void ADogfightPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void ADogfightPawn::HandleDeath(AActor* DeadActor)
{
	DestroyJet();
}

void ADogfightPawn::HandleBulletFired(int bulletCount, int totalBullets)
{
	StartFiring_BP();

}

void ADogfightPawn::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AMissile* Missile = Cast<AMissile>(OtherActor);
	if (Missile && Missile->GetOwner() == this)
	{
		return;
	}
	DestroyJet();
}

void ADogfightPawn::SetFirstPersonView(bool bFirstPerson)
{
	bUseFirstPersonView = bFirstPerson;

	if (FirstPersonCamera)
	{
		FirstPersonCamera->SetActive(bUseFirstPersonView);
	}

	if (ThirdPersonCamera)
	{
		ThirdPersonCamera->SetActive(!bUseFirstPersonView);
	}
}

void ADogfightPawn::ToggleCameraView()
{
	SetFirstPersonView(!bUseFirstPersonView);
}

void ADogfightPawn::ReceiveDamage_Implementation(float DamageAmount, AActor* DamageCauser)
{
	if(HealthComponent)
	{
		HealthComponent->ApplyDamage(DamageAmount, DamageCauser);
	}
}

void ADogfightPawn::SetJetThrottleInput(float Throttle)
{
	CurrentThrottleInput = FMath::Clamp(Throttle, -1.f, 1.f);
}

void ADogfightPawn::SetJetPitchInput(float Pitch)
{
	CurrentPitchInput = FMath::Clamp(Pitch, -1.f, 1.f);
}

void ADogfightPawn::SetTurnInput(float Turn)
{
	CurrentTurnInput = FMath::Clamp(Turn, -1.f, 1.f);
}

void ADogfightPawn::SetJetRollInput(float Roll)
{
	CurrentRollInput = FMath::Clamp(Roll, -1.f, 1.f);
}

void ADogfightPawn::SetIsFiring(bool bFiring)
{
	bIsFiring = bFiring;

}

void ADogfightPawn::LookBack(float angle)
{
	SpringArm->SetRelativeRotation(FRotator(0.f, angle, 0.f));
}

void ADogfightPawn::UpdateMovement(float DeltaTime)
{
	if (CurrentThrottleInput > 0.f)
	{
		CurrentSpeed += CurrentThrottleInput * Acceleration * DeltaTime;
	}
	else if (CurrentThrottleInput < 0.f)
	{
		CurrentSpeed += CurrentThrottleInput * Deceleration * DeltaTime;
	}
	else
	{
		CurrentSpeed = FMath::FInterpTo(CurrentSpeed, MinSpeed, DeltaTime, 0.5);
	}

	CurrentSpeed = FMath::Clamp(CurrentSpeed, MinSpeed, MaxSpeed);

	const FVector ForwardMovement = GetActorForwardVector() * CurrentSpeed * DeltaTime;
	AddActorWorldOffset(ForwardMovement, true);
}

void ADogfightPawn::UpdateJetRotation(float DeltaTime)
{
	/*FRotator CurrentRotation = GetActorRotation();

	const float YawRotation = CurrentTurnInput * TurnSpeedYaw * DeltaTime;
	const float PitchRotation = CurrentPitchInput * TurnSpeedPitch * DeltaTime;
	const float RollRotation = CurrentRollInput * TurnSpeedRoll * DeltaTime;

	CurrentRotation.Yaw += YawRotation;
	CurrentRotation.Pitch += PitchRotation;
	CurrentRotation.Roll += RollRotation;

	SetActorRotation(CurrentRotation);*/

	const float PitchRotation = CurrentPitchInput * TurnSpeedPitch * DeltaTime;
	const float RollRotation = CurrentRollInput * TurnSpeedRoll * DeltaTime;

	AddActorLocalRotation(FRotator(PitchRotation, 0.f, RollRotation), true);

	const float YawRotation = CurrentTurnInput * TurnSpeedYaw * DeltaTime;

	AddActorLocalRotation(FRotator(0.f, YawRotation, 0.f), true);

}

void ADogfightPawn::UpdateVisualRoll(float DeltaTime)
{
}

void ADogfightPawn::UpdateWeapons(float DeltaTime)
{
}

void ADogfightPawn::StartFiring()
{
	SetIsFiring(true);
	switch (CurrentWeapon)
	{
	case WeaponType::Gatling:
		if (WeaponComponent && bIsFiring)
		{
			WeaponComponent->StartFiringGatling();
		}
		break;
	case WeaponType::Missile:
		if (WeaponComponent && bIsFiring)
		{
			WeaponComponent->FireMissile();
		}
		break;
	}
}

void ADogfightPawn::StopFiring()
{
	SetIsFiring(false);
	if(WeaponComponent && !bIsFiring)
	{
		WeaponComponent->StopFiringGatling();
	}
}

void ADogfightPawn::TryFireMissile()
{
	if(WeaponComponent)
	{
		WeaponComponent->FireMissile();
	}
}

void ADogfightPawn::SwitchWeapon()
{
	CurrentWeapon = (CurrentWeapon == WeaponType::Gatling) ? WeaponType::Missile : WeaponType::Gatling;
	OnSwitchWeapon.Broadcast(CurrentWeapon);
}

void ADogfightPawn::DestroyJet()
{
	bIsDestroyed = true;
	Destroyed_BP();
}

