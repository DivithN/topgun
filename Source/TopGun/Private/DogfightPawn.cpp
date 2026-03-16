// Fill out your copyright notice in the Description page of Project Settings.


#include "DogfightPawn.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"

// Sets default values
ADogfightPawn::ADogfightPawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	MeshRoot = CreateDefaultSubobject<USceneComponent>(TEXT("MeshRoot"));
	MeshRoot->SetupAttachment(Root);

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

}

// Called when the game starts or when spawned
void ADogfightPawn::BeginPlay()
{
	Super::BeginPlay();

	SetFirstPersonView(bUseFirstPersonView);
	
}

// Called every frame
void ADogfightPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ADogfightPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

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

