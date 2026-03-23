// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AI/BehaviorTreeNode.h"
#include "BTTask_FollowPlayer.generated.h"

/**
 * 
 */
UCLASS()
class TOPGUN_API UBTTask_FollowPlayer : public UBehaviorTreeNode
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float followDistance = 1000.f;

	virtual ECustomBTNodeResult Execute(ADogfightAIController* Controller, float DeltaTime) override;
	
};
