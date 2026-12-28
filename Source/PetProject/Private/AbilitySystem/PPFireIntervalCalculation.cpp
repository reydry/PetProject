#include "AbilitySystem/PPFireIntervalCalculation.h"
#include "Attributes/PPWeaponSet.h"

UPPFireIntervalCalculation::UPPFireIntervalCalculation()
{
	FireRateDefinition = FGameplayEffectAttributeCaptureDefinition(UPPWeaponSet::GetFireRateMultiplierAttribute(), EGameplayEffectAttributeCaptureSource::Source, false);
	RelevantAttributesToCapture.Add(FireRateDefinition);
}

float UPPFireIntervalCalculation::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	float FireRate = 1.0f;

	// Characters without the weapon attributes shoot with the base interval
	if (!GetCapturedAttributeMagnitude(FireRateDefinition, Spec, FAggregatorEvaluateParameters(), FireRate) || FireRate <= 0.0f)
	{
		return 1.0f;
	}

	return 1.0f / FireRate;
}
