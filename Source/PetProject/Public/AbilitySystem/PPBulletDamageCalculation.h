#pragma once

#include "CoreMinimal.h"
#include "GameplayModMagnitudeCalculation.h"
#include "PPBulletDamageCalculation.generated.h"

/**
 * Damage multiplier of the bullet, 1 if the shot did not set Data.DamageMultiplier.
 * The base damage is the coefficient of the modifier in the gameplay effect.
 */
UCLASS()
class PETPROJECT_API UPPBulletDamageCalculation : public UGameplayModMagnitudeCalculation
{
	GENERATED_BODY()

public:
	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;
};
