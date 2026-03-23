// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/Tasks/BTCondition_HasTarget.h"
#include "DogfightAIController.h"
#include "DogfightPawn.h"

ECustomBTNodeResult UBTCondition_HasTarget::Execute(ADogfightAIController* Controller, float DeltaTime)
{
	if(!Controller)
	{
		return ECustomBTNodeResult::Failure;
	}
	if (Controller->getDebug())
		UE_LOG(LogTemp, Warning, TEXT("Checking for target..."));

	AActor* TargetActor = Controller->GetTargetActor();
	ADogfightPawn* TargetPawn = Cast<ADogfightPawn>(TargetActor);
	if (TargetPawn && TargetPawn->getIsDestroyed())
	{
		Controller->SetTargetActor(nullptr);
		return ECustomBTNodeResult::Failure;
	}

	return Controller->GetTargetActor() ? ECustomBTNodeResult::Success : ECustomBTNodeResult::Failure;
}
