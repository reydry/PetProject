#pragma once

#include "CoreMinimal.h"
#include "GameplayModMagnitudeCalculation.h"
#include "PPFireIntervalCalculation.generated.h"

/**
 * Makes the fire cooldown shorter when FireRateMultiplier of the shooter grows.
 * The base interval is the coefficient of the duration in the gameplay effect.
 */
UCLASS()
class PETPROJECT_API UPPFireIntervalCalculation : public UGameplayModMagnitudeCalculation
{
	GENERATED_BODY()

public:
	UPPFireIntervalCalculation();

	virtual float CalculateBaseMagnitude_Implementation(const FGameplayEffectSpec& Spec) const override;

private:
	FGameplayEffectAttributeCaptureDefinition FireRateDefinition;
};
