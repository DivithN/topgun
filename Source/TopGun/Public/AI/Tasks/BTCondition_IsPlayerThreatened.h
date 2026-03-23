// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AI/BehaviorTreeNode.h"
#include "BTCondition_IsPlayerThreatened.generated.h"

/**
 * 
 */
UCLASS()
class TOPGUN_API UBTCondition_IsPlayerThreatened : public UBehaviorTreeNode
{
	GENERATED_BODY()
	 
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float ThreatDistance = 15000.f;

	virtual ECustomBTNodeResult Execute(ADogfightAIController* Controller, float DeltaTime) override;
};
