// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/Tasks/BTTask_AttackTarget.h"
#include "DogfightPawn.h"
#include "DogfightAIController.h"

ECustomBTNodeResult UBTTask_AttackTarget::Execute(ADogfightAIController* Controller, float DeltaTime)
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
	

	float Turn = FVector::DotProduct(Pawn->GetActorRightVector(), ToTarget);
	float Pitch = FVector::DotProduct(Pawn->GetActorUpVector(), ToTarget) * -1.f;

	Controller->SetMovementInput(0.f, Turn, -Pitch);
	Controller->SetFire(true);

	if (Controller->getDebug())
		UE_LOG(LogTemp, Warning, TEXT("Attacking target..."));

	return ECustomBTNodeResult::Running;
}
