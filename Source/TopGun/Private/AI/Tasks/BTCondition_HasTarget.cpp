// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/Tasks/BTCondition_HasTarget.h"
#include "DogfightAIController.h"

ECustomBTNodeResult UBTCondition_HasTarget::Execute(ADogfightAIController* Controller, float DeltaTime)
{
	if(!Controller)
	{
		return ECustomBTNodeResult::Failure;
	}
	if (Controller->getDebug())
		UE_LOG(LogTemp, Warning, TEXT("Checking for target..."));

	return Controller->GetTargetActor() ? ECustomBTNodeResult::Success : ECustomBTNodeResult::Failure;
}
