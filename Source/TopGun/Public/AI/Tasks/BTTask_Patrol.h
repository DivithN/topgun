// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AI/BehaviorTreeNode.h"
#include "BTTask_Patrol.generated.h"

/**
 * 
 */
UCLASS()
class TOPGUN_API UBTTask_Patrol : public UBehaviorTreeNode
{
	GENERATED_BODY()

public:

	virtual ECustomBTNodeResult Execute(ADogfightAIController* Controller, float DeltaTime) override;
};
