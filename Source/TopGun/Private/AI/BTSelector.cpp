// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/BTSelector.h"

ECustomBTNodeResult UBTSelector::Execute(ADogfightAIController* Controller, float DeltaTime)
{
	for(UBehaviorTreeNode* Child : Children)
	{
		if(!Child)
		{
			continue;
		}
		const ECustomBTNodeResult Result = Child->Execute(Controller, DeltaTime);

		if(Result == ECustomBTNodeResult::Running || Result == ECustomBTNodeResult::Success)
		{
			return Result;
		}
	}
	return ECustomBTNodeResult::Failure;
}
