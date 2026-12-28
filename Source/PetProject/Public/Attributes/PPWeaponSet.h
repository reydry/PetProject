// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Attributes/PPAttributeSet.h"
#include "AbilitySystemComponent.h"
#include "PPWeaponSet.generated.h"

UCLASS()
class PETPROJECT_API UPPWeaponSet : public UPPAttributeSet
{
	GENERATED_BODY()
	
public:
	UPPWeaponSet();

	ATTRIBUTE_ACCESSORS(UPPWeaponSet, PrimaryAmmo);
	ATTRIBUTE_ACCESSORS(UPPWeaponSet, MaxPrimaryAmmo);

	ATTRIBUTE_ACCESSORS(UPPWeaponSet, SecondaryAmmo);
	ATTRIBUTE_ACCESSORS(UPPWeaponSet, MaxSecondaryAmmo);

	ATTRIBUTE_ACCESSORS(UPPWeaponSet, Damage);

	ATTRIBUTE_ACCESSORS(UPPWeaponSet, MaxRicochets);
	ATTRIBUTE_ACCESSORS(UPPWeaponSet, RicochetDamageMultiplier);

	ATTRIBUTE_ACCESSORS(UPPWeaponSet, PenetrationDamageMultiplier);
	ATTRIBUTE_ACCESSORS(UPPWeaponSet, ExplosionsPerBullet);
	ATTRIBUTE_ACCESSORS(UPPWeaponSet, ExplosionDamageMultiplier);
	ATTRIBUTE_ACCESSORS(UPPWeaponSet, ExplosionRadius);
	ATTRIBUTE_ACCESSORS(UPPWeaponSet, SplitBullets);
	ATTRIBUTE_ACCESSORS(UPPWeaponSet, SplitDamageMultiplier);
	ATTRIBUTE_ACCESSORS(UPPWeaponSet, SplitAngle);
	ATTRIBUTE_ACCESSORS(UPPWeaponSet, SplitBulletSize);
	ATTRIBUTE_ACCESSORS(UPPWeaponSet, FireRateMultiplier);

	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayAttributeData PrimaryAmmo;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayAttributeData MaxPrimaryAmmo;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayAttributeData SecondaryAmmo;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayAttributeData MaxSecondaryAmmo;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayAttributeData Damage;

	/** How many times a bullet bounces off walls */
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayAttributeData MaxRicochets;

	/** The damage is multiplied by it after every ricochet */
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayAttributeData RicochetDamageMultiplier;

	/** The damage is multiplied by it after every enemy the bullet goes through. 0 if bullets do not go through enemies */
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayAttributeData PenetrationDamageMultiplier;

	/** How many times one bullet can explode */
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayAttributeData ExplosionsPerBullet;

	/** Damage of the explosion relative to the base damage of the weapon */
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayAttributeData ExplosionDamageMultiplier;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayAttributeData ExplosionRadius;

	/** How many smaller bullets appear when a bullet hits an enemy */
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayAttributeData SplitBullets;

	/** Damage of a smaller bullet relative to the base damage of the weapon */
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayAttributeData SplitDamageMultiplier;

	/** The smaller bullets fly from -SplitAngle to SplitAngle degrees */
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayAttributeData SplitAngle;

	/** Size of the smaller bullet tracer relative to the usual one */
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayAttributeData SplitBulletSize;

	/** Shots per second are multiplied by it */
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayAttributeData FireRateMultiplier;
};
