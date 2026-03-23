// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/Tasks/BTTask_ChaseTarget.h"
#include "DogfightPawn.h"
#include "DogfightAIController.h"

ECustomBTNodeResult UBTTask_ChaseTarget::Execute(ADogfightAIController* Controller, float DeltaTime)
{
	if(!Controller)
	{
		return ECustomBTNodeResult::Failure;
	}

	ADogfightPawn* ControlledPawn = Controller->GetControlledPawn();
	AActor* TargetActor = Controller->GetTargetActor();

	if(!ControlledPawn || !TargetActor)
	{
		return ECustomBTNodeResult::Failure;
	}

	const FVector ToTarget = (TargetActor->GetActorLocation() - ControlledPawn->GetActorLocation()).GetSafeNormal();

	const float Turn = FVector::DotProduct(ControlledPawn->GetActorRightVector(), ToTarget);
	const float Pitch = FVector::DotProduct(ControlledPawn->GetActorUpVector(), ToTarget) * -1.f;

	Controller->SetMovementInput(0.1f, FMath::Clamp(Turn, -1.f, 1.f), FMath::Clamp(-Pitch, -1.f, 1.f));

	Controller->SetFire(false);

	if (Controller->getDebug())
		UE_LOG(LogTemp, Warning, TEXT("Chasing target..."));

	return ECustomBTNodeResult::Running;
}
