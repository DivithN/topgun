// Fill out your copyright notice in the Description page of Project Settings.


#include "DogfightAIController.h"
#include "DogfightPawn.h"
#include "AI/BehaviorTreeNode.h"
#include "AI/BTSelector.h"
#include "AI/BTSequence.h"

//tasks headers
#include "AI/Tasks/BTTask_Patrol.h"
#include "AI/Tasks/BTTask_ChaseTarget.h"
#include "AI/Tasks/BTTask_AttackTarget.h"

#include "AI/Tasks/BTTask_DefendPlayer.h"
#include "AI/Tasks/BTTask_FollowPlayer.h"

//conditions headers
#include "AI/Tasks/BTCondition_HasTarget.h"
#include "AI/Tasks/BTCondition_CanAttackTarget.h"

#include "AI/Tasks/BTCondition_IsPlayerThreatened.h"

ADogfightAIController::ADogfightAIController()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ADogfightAIController::BeginPlay()
{
	Super::BeginPlay();
	/*ControlledPawn = Cast<ADogfightPawn>(GetPawn());
	InitializeBehaviorTree();*/

	// For testing purposes

	/*ADogfightPawn* PlayerPawn = Cast<ADogfightPawn>(GetWorld()->GetFirstPlayerController()->GetPawn());
	if (PlayerPawn)
	{
		SetTargetActor(PlayerPawn);
	}*/
}

void ADogfightAIController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (bBTInitialized)
	{
		if (RootNode)
		{
			RootNode->Execute(this, DeltaTime);
		}
	}

	/*if (!ControlledPawn || !TargetActor)
	{
		return;
	}

	FVector ToTarget = (TargetActor->GetActorLocation() - ControlledPawn->GetActorLocation()).GetSafeNormal();

	float Turn = FVector::DotProduct(ControlledPawn->GetActorRightVector(), ToTarget);
	float Pitch = FVector::DotProduct(ControlledPawn->GetActorUpVector(), ToTarget) * -1.f;

	SetMovementInput(0.f, Turn, -Pitch);

	float ForwardDot = FVector::DotProduct(ControlledPawn->GetActorForwardVector(), ToTarget);

	SetFire(ForwardDot > 0.9f);*/
}

void ADogfightAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	ControlledPawn = Cast<ADogfightPawn>(InPawn);
	if (ControlledPawn && !bBTInitialized)
	{
		switch (AIType)
		{
		case DogfightAIType::Enemy:
			InitializeEnemyBehaviorTree();
			break;
		case DogfightAIType::Ally:
			if(!ProtectedActor)
			{
				SetProtectedActor(GetWorld()->GetFirstPlayerController()->GetPawn());
			}
			InitializeAllyBehaviorTree();
			break;
		}
	}
}

void ADogfightAIController::SetTargetActor(AActor* NewTargetActor)
{
	TargetActor = NewTargetActor;
}

void ADogfightAIController::SetProtectedActor(AActor* NewProtectedActor)
{
	ProtectedActor = NewProtectedActor;
}

void ADogfightAIController::InitializeEnemyBehaviorTree()
{
	UBTSelector* Root = NewObject<UBTSelector>(this);

	UBTSequence* CombatSequence = NewObject<UBTSequence>(this);
	UBTCondition_HasTarget* HasTarget = NewObject<UBTCondition_HasTarget>(this);

	UBTSelector* CombatSelector = NewObject<UBTSelector>(this);

	UBTSequence* AttackSequence = NewObject<UBTSequence>(this);
	UBTCondition_CanAttackTarget* CanAttackTarget = NewObject<UBTCondition_CanAttackTarget>(this);
	UBTTask_AttackTarget* AttackTask = NewObject<UBTTask_AttackTarget>(this);

	UBTTask_ChaseTarget* ChaseTask = NewObject<UBTTask_ChaseTarget>(this);
	UBTTask_Patrol* PatrolTask = NewObject<UBTTask_Patrol>(this);

	AttackSequence->Children = { CanAttackTarget, AttackTask };
	CombatSelector->Children = { AttackSequence, ChaseTask };
	CombatSequence->Children = { HasTarget, CombatSelector };
	Root->Children = { CombatSequence, PatrolTask };

	RootNode = Root;
	bBTInitialized = true;


}

void ADogfightAIController::InitializeAllyBehaviorTree()
{
	UBTSelector* Root = NewObject<UBTSelector>(this);

	UBTSequence* DefendSequence = NewObject<UBTSequence>(this);
	UBTCondition_IsPlayerThreatened* IsPlayerThreatened = NewObject<UBTCondition_IsPlayerThreatened>(this);
	UBTTask_DefendPlayer* DefendPlayerTask = NewObject<UBTTask_DefendPlayer>(this);

	UBTSequence* CombatSequence = NewObject<UBTSequence>(this);
	UBTCondition_HasTarget* HasTarget = NewObject<UBTCondition_HasTarget>(this);

	UBTSelector* CombatSelector = NewObject<UBTSelector>(this);

	UBTSequence* AttackSequence = NewObject<UBTSequence>(this);
	UBTCondition_CanAttackTarget* CanAttackTarget = NewObject<UBTCondition_CanAttackTarget>(this);
	UBTTask_AttackTarget* AttackTask = NewObject<UBTTask_AttackTarget>(this);

	UBTTask_ChaseTarget* ChaseTask = NewObject<UBTTask_ChaseTarget>(this);
	UBTTask_FollowPlayer* FollowPlayerTask = NewObject<UBTTask_FollowPlayer>(this);

	DefendSequence->Children = { IsPlayerThreatened, DefendPlayerTask };
	AttackSequence->Children = { CanAttackTarget, AttackTask };
	CombatSelector->Children = { AttackSequence, ChaseTask };
	CombatSequence->Children = { HasTarget, CombatSelector };

	Root->Children = { DefendSequence, CombatSequence, FollowPlayerTask };

	RootNode = Root;
	bBTInitialized = true;
}

void ADogfightAIController::SetMovementInput(float Throttle, float Turn, float Pitch)
{
	if (!ControlledPawn) return;

	ControlledPawn->SetJetThrottleInput(Throttle);
	ControlledPawn->SetTurnInput(Turn);
	ControlledPawn->SetJetPitchInput(Pitch);
}

void ADogfightAIController::SetFire(bool bFire)
{
	if (!ControlledPawn) return;

	if (bFire)
	{
		ControlledPawn->StartFiring();
	}
	else
	{
		ControlledPawn->StopFiring();
	}
}
