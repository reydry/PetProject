#include "AbilitySystem/PPBulletDamageCalculation.h"
#include "Utils/PPTuning.h"

float UPPBulletDamageCalculation::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	const float DamageMultiplier = Spec.GetSetByCallerMagnitude(FGameplayTag::RequestGameplayTag("Data.DamageMultiplier"), false, 1.0f);
	return DamageMultiplier * FMath::Max(PPTuning::CVarWeaponDamageScale.GetValueOnGameThread(), 0.0f);
}
