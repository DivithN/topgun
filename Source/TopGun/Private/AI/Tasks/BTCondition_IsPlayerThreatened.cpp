// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/Tasks/BTCondition_IsPlayerThreatened.h"
#include "DogfightAIController.h"

ECustomBTNodeResult UBTCondition_IsPlayerThreatened::Execute(ADogfightAIController* Controller, float DeltaTime)
{
	if(!Controller)
	{
		return ECustomBTNodeResult::Failure;
	}

	AActor* ProtectedActor = Controller->GetProtectedActor();
	AActor* TargetActor = Controller->GetTargetActor();

	if(!ProtectedActor || !TargetActor)
	{
		return ECustomBTNodeResult::Failure;
	}

	const float distanceToTarget = FVector::DistSquared(ProtectedActor->GetActorLocation(), TargetActor->GetActorLocation());

	if (Controller->getDebug())
		UE_LOG(LogTemp, Warning, TEXT("Checking if player is threatened... "));

	if(distanceToTarget <= FMath::Square(ThreatDistance))
	{
		return ECustomBTNodeResult::Success;
	}
	else
	{
		return ECustomBTNodeResult::Failure;
	}
}
