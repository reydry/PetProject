#include "AbilitySystem/PPFireIntervalCalculation.h"
#include "Attributes/PPWeaponSet.h"
#include "Utils/PPTuning.h"

UPPFireIntervalCalculation::UPPFireIntervalCalculation()
{
	FireRateDefinition = FGameplayEffectAttributeCaptureDefinition(UPPWeaponSet::GetFireRateMultiplierAttribute(), EGameplayEffectAttributeCaptureSource::Source, false);
	RelevantAttributesToCapture.Add(FireRateDefinition);
}

float UPPFireIntervalCalculation::CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const
{
	const float FireRateScale = FMath::Max(PPTuning::CVarWeaponFireRateScale.GetValueOnGameThread(), 0.01f);
	float FireRate = 1.0f;

	// Characters without the weapon attributes shoot with the base interval
	if (!GetCapturedAttributeMagnitude(FireRateDefinition, Spec, FAggregatorEvaluateParameters(), FireRate) || FireRate <= 0.0f)
	{
		return 1.0f / FireRateScale;
	}

	return 1.0f / (FireRate * FireRateScale);
}
