// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "BehaviorTreeNode.generated.h"

/**
 * 
 */

UENUM()
enum class ECustomBTNodeResult : uint8
{
	Success,
	Failure,
	Running
};

class ADogfightAIController;

UCLASS()
class TOPGUN_API UBehaviorTreeNode : public UObject
{
	GENERATED_BODY()

public:

	virtual ECustomBTNodeResult Execute(ADogfightAIController* Controller, float DeltaTime);
	
};
