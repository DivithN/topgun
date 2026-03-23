// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AI/BehaviorTreeNode.h"
#include "BTCondition_CanAttackTarget.generated.h"

/**
 * 
 */
UCLASS()
class TOPGUN_API UBTCondition_CanAttackTarget : public UBehaviorTreeNode
{
	GENERATED_BODY()
	
public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float AttackRange = 20000.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float AttackDotThreshold = 0.9f;

	virtual ECustomBTNodeResult Execute(ADogfightAIController* Controller, float DeltaTime) override;
};
