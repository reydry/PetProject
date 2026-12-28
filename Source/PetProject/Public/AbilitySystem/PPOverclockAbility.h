#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "Tickable.h"
#include "PPOverclockAbility.generated.h"

/**
 * Passive ability of the Overclock upgrade. While the fire button is held the weapon keeps shooting,
 * and the longer it shoots the faster it gets. Releasing the button resets everything,
 * except during a reload, because the quick reload uses the same button.
 * The time between shots is the cooldown of the fire ability, the stack effect makes it shorter.
 */
UCLASS(Abstract)
class PETPROJECT_API UPPOverclockAbility : public UGameplayAbility, public FTickableGameObject
{
	GENERATED_BODY()

public:
	UPPOverclockAbility();

	virtual void OnAvatarSet(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

	virtual void Tick(float DeltaTime) override;
	virtual bool IsTickable() const override;
	virtual ETickableTickType GetTickableTickType() const override;
	virtual UWorld* GetTickableGameObjectWorld() const override;
	virtual TStatId GetStatId() const override;

protected:
	/** Has one effect stack per Overclock stack, the bonus comes from Data.FireRateBonus */
	UPROPERTY(EditDefaultsOnly, Category = "Overclock")
	TSubclassOf<UGameplayEffect> StackEffect;

	UPROPERTY(EditDefaultsOnly, Category = "Overclock")
	FGameplayTag FireAbilityTag;

	UPROPERTY(EditDefaultsOnly, Category = "Overclock")
	FGameplayTag ReloadAbilityTag;

	/** Fire rate bonus of one stack, 0.05 is 5% */
	UPROPERTY(EditDefaultsOnly, Category = "Overclock", meta = (ClampMin = 0.0))
	float FireRateBonusPerStack = 0.05f;

	UPROPERTY(EditDefaultsOnly, Category = "Overclock", meta = (ClampMin = 1))
	int32 MaxStacks = 10;

	/** Seconds of shooting for one stack */
	UPROPERTY(EditDefaultsOnly, Category = "Overclock", meta = (ClampMin = 0.1))
	float TimePerStack = 5.0f;

	/** A longer pause between shots, like a reload, is not counted as shooting. It does not reset the stacks */
	UPROPERTY(EditDefaultsOnly, Category = "Overclock", meta = (ClampMin = 0.0))
	float MaxShotInterval = 0.3f;

	/** Seconds after a reload to press the fire button again without losing the stacks */
	UPROPERTY(EditDefaultsOnly, Category = "Overclock", meta = (ClampMin = 0.0))
	float ReloadGraceTime = 0.5f;

private:
	void OnAbilityCommitted(UGameplayAbility* Ability);
	void ShortenCooldown(const UGameplayAbility& Ability, float Seconds);
	void AddStack();

	/** The bonus and the limit can be changed from the console while the player has stacks */
	void UpdateStacks();
	void ResetStacks();

	const FGameplayAbilitySpec* FindHeldFireAbility() const;
	bool IsReloading() const;

	FDelegateHandle CommitHandle;
	FActiveGameplayEffectHandle StackHandle;

	double LastShotTime = -1.0;
	double KeepStacksUntil = 0.0;

	double CooldownEndTime = 0.0;
	float FrameTime = 0.0f;
	float ShootingTime = 0.0f;
	float AppliedBonus = 0.0f;
};
