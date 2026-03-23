// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AI/BehaviorTreeNode.h"
#include "BTSequence.generated.h"

class ADogfightAIController;

/**
 * 
 */
UCLASS()
class TOPGUN_API UBTSequence : public UBehaviorTreeNode
{
	GENERATED_BODY()
	
public:

	UPROPERTY()
	TArray<UBehaviorTreeNode*> Children;

	virtual ECustomBTNodeResult Execute(ADogfightAIController* Controller, float DeltaTime) override;
};
