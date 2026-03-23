// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/Tasks/BTTask_Patrol.h"
#include "DogfightAIController.h"

ECustomBTNodeResult UBTTask_Patrol::Execute(ADogfightAIController* Controller, float DeltaTime)
{
	if(!Controller)
	{
		return ECustomBTNodeResult::Failure;
	}

	if(Controller->getDebug())
		UE_LOG(LogTemp, Warning, TEXT("Patrolling..."));

	Controller->SetMovementInput(0.0f, 0.2f, 0.0f);
	Controller->SetFire(false);

	return ECustomBTNodeResult::Running;
}
