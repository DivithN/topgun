#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "DamageableInterface.generated.h"

UINTERFACE(BlueprintType)
class TOPGUN_API UDamageableInterface : public UInterface
{
	GENERATED_BODY()
};

class TOPGUN_API IDamageableInterface
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Damage")
	void ReceiveDamage(float DamageAmount, AActor* DamageCauser);
};