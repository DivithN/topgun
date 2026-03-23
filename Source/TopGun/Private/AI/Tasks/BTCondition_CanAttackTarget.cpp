// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/Tasks/BTCondition_CanAttackTarget.h"
#include "DogfightPawn.h"
#include "DogfightAIController.h"

ECustomBTNodeResult UBTCondition_CanAttackTarget::Execute(ADogfightAIController* Controller, float DeltaTime)
{
	if(!Controller)
	{
		return ECustomBTNodeResult::Failure;
	}

	ADogfightPawn* Pawn = Cast<ADogfightPawn>(Controller->GetPawn());
	AActor* Target = Controller->GetTargetActor();

	if(!Pawn || !Target)
	{
		return ECustomBTNodeResult::Failure;
	}

	const FVector ToTarget = Target->GetActorLocation() - Pawn->GetActorLocation();
	const float DistanceSquared = ToTarget.SizeSquared();

	if(DistanceSquared > FMath::Square(AttackRange))
	{
		return ECustomBTNodeResult::Failure;
	}

	const float Dot = FVector::DotProduct(Pawn->GetActorForwardVector(), ToTarget.GetSafeNormal());

	if (Controller->getDebug())
		UE_LOG(LogTemp, Warning, TEXT("Trying to attack "));

	if(Dot >= AttackDotThreshold)
	{
		return ECustomBTNodeResult::Success;
	}
	else
	{
		return ECustomBTNodeResult::Failure;
	}
}
