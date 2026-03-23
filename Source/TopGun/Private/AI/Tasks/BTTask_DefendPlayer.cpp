// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/Tasks/BTTask_DefendPlayer.h"
#include "DogfightAIController.h"
#include "DogfightPawn.h"

ECustomBTNodeResult UBTTask_DefendPlayer::Execute(ADogfightAIController* Controller, float DeltaTime)
{
	if(!Controller)
	{
		return ECustomBTNodeResult::Failure;
	}

	ADogfightPawn* Pawn = Controller->GetControlledPawn();

	AActor* TargetPlayer = Controller->GetTargetActor();

	if(!Pawn || !TargetPlayer)
	{
		return ECustomBTNodeResult::Failure;
	}

	const FVector ToTarget = (TargetPlayer->GetActorLocation() - Pawn->GetActorLocation()).GetSafeNormal();

	const float Turn = FVector::DotProduct(Pawn->GetActorRightVector(), ToTarget);
	const float Pitch = FVector::DotProduct(Pawn->GetActorUpVector(), ToTarget) * -1.f;
	const float ForwardDot = FVector::DotProduct(Pawn->GetActorForwardVector(), ToTarget);

	Controller->SetMovementInput(0.0f, FMath::Clamp(Turn, -1.f, 1.f), FMath::Clamp(Pitch, -1.f, 1.f)*-1);
	Controller->SetFire(ForwardDot > 0.9f);

	if (Controller->getDebug())
		UE_LOG(LogTemp, Log, TEXT("Defending player..."));

	return ECustomBTNodeResult::Success;
}
