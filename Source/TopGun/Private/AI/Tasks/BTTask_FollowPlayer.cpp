// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/Tasks/BTTask_FollowPlayer.h"
#include "DogfightAIController.h"
#include "DogfightPawn.h"


ECustomBTNodeResult UBTTask_FollowPlayer::Execute(ADogfightAIController* Controller, float DeltaTime)
{
	if(!Controller)
	{
		return ECustomBTNodeResult::Failure;
	}

	ADogfightPawn* DogfightPawn = Controller->GetControlledPawn();
	AActor* ProtectedActor = Controller->GetProtectedActor();

	if(!DogfightPawn || !ProtectedActor)
	{
		return ECustomBTNodeResult::Failure;
	}

	const FVector TargetLocation = ProtectedActor->GetActorLocation() - ProtectedActor->GetActorForwardVector() * followDistance;

	const FVector ToFollowLocation = (TargetLocation - DogfightPawn->GetActorLocation()).GetSafeNormal();

	const float Turn = FVector::DotProduct(DogfightPawn->GetActorRightVector(), ToFollowLocation);
	const float Pitch = FVector::DotProduct(DogfightPawn->GetActorUpVector(), ToFollowLocation) * -1.f;



	Controller->SetMovementInput(0.0f, FMath::Clamp(Turn, -1.f, 1.f), FMath::Clamp(Pitch, -1.f, 1.f)*-1);

	Controller->SetFire(false);

	if (Controller->getDebug())
		UE_LOG(LogTemp, Log, TEXT("Following player: Turn = %f, Pitch = %f"), Turn, Pitch);

	return ECustomBTNodeResult::Running;
}
