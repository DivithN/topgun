#pragma once

#include "WeaponTypes.generated.h"

UENUM(BlueprintType)
enum class EWeaponType : uint8
{
	None UMETA(DisplayName = "None"),
	Gatling UMETA(DisplayName = "Gatling"),
	Missile UMETA(DisplayName = "Missile"),
};