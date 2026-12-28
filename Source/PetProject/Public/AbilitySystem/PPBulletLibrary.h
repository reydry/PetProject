#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "PPBulletLibrary.generated.h"

class UGameplayAbility;
class UGameplayEffect;

UCLASS()
class PETPROJECT_API UPPBulletLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/**
	 * Applies the bullet upgrades of the shooter (ricochet, penetration, explosion, split) to a shot that hit something.
	 * The ability itself damages the first character. Does nothing if the shooter has no bullet upgrades.
	 * Everything happens when the visible bullet gets there, so it matches the tracer.
	 */
	UFUNCTION(BlueprintCallable, Category = "Weapon", meta = (DefaultToSelf = "Ability"))
	static void ContinueShot(UGameplayAbility* Ability, const FHitResult& FirstHit, TSubclassOf<UGameplayEffect> DamageEffect);
};
