#include "AbilitySystem/PPBulletDamageCalculation.h"

float UPPBulletDamageCalculation::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	return Spec.GetSetByCallerMagnitude(FGameplayTag::RequestGameplayTag("Data.DamageMultiplier"), false, 1.0f);
}
