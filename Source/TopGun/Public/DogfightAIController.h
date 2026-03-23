// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "DogfightAIController.generated.h"

UENUM(BlueprintType)
enum class DogfightAIType : uint8
{
	Enemy,
	Ally
};


class ADogfightPawn;
class UBehaviorTreeNode;
/**
 * 
 */
UCLASS()
class TOPGUN_API ADogfightAIController : public AAIController
{
	GENERATED_BODY()

public:
	ADogfightAIController();

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	virtual void OnPossess(APawn* InPawn) override;

protected:
	UPROPERTY()
	TObjectPtr<ADogfightPawn> ControlledPawn;

public:
	UFUNCTION(BlueprintCallable, Category = "DogfightAIController")
	ADogfightPawn* GetControlledPawn() const { return ControlledPawn; }

protected:
	UPROPERTY()
	TObjectPtr<AActor> TargetActor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	DogfightAIType AIType = DogfightAIType::Enemy;

	UPROPERTY()
	TObjectPtr<AActor> ProtectedActor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	bool bShowDebug = false;

public:
	UFUNCTION(BlueprintCallable, Category = "DogfightAIController")
	AActor* GetTargetActor() const { return TargetActor; }

	UFUNCTION(BlueprintCallable, Category = "DogfightAIController")
	void SetTargetActor(AActor* NewTargetActor);

	UFUNCTION(BlueprintCallable, Category = "DogfightAIController")
	AActor* GetProtectedActor() const { return ProtectedActor; }

	UFUNCTION(BlueprintCallable, Category = "DogfightAIController")
	void SetProtectedActor(AActor* NewProtectedActor);




protected:
	UPROPERTY()
	TObjectPtr<UBehaviorTreeNode> RootNode;

	void InitializeEnemyBehaviorTree();

	void InitializeAllyBehaviorTree();

	bool bBTInitialized = false;

public:
	void SetMovementInput(float Throttle, float Turn, float Pitch);

	void SetFire(bool bFire);

	bool getDebug() const { return bShowDebug; }

};
