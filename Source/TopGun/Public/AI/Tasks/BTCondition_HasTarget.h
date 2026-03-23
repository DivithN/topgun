// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AI/BehaviorTreeNode.h"
#include "BTCondition_HasTarget.generated.h"

/**
 * 
 */
UCLASS()
class TOPGUN_API UBTCondition_HasTarget : public UBehaviorTreeNode
{
	GENERATED_BODY()

public:
	virtual ECustomBTNodeResult Execute(ADogfightAIController* Controller, float DeltaTime) override;
	
};
