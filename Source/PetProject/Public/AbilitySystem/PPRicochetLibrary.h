#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "PPRicochetLibrary.generated.h"

class UGameplayAbility;
class UGameplayEffect;

UCLASS()
class PETPROJECT_API UPPRicochetLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/**
	 * Continues a shot that hit a wall. Does nothing if the shooter has no ricochets.
	 * Bounces and damage happen when the visible bullet gets there, so they match the tracer.
	 */
	UFUNCTION(BlueprintCallable, Category = "Weapon", meta = (DefaultToSelf = "Ability"))
	static void StartRicochets(UGameplayAbility* Ability, const FHitResult& FirstHit, TSubclassOf<UGameplayEffect> DamageEffect);
};
