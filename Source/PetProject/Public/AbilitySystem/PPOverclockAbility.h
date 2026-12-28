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
	/** Fire rate bonus of one stack. Its stack limit is the maximum number of stacks */
	UPROPERTY(EditDefaultsOnly, Category = "Overclock")
	TSubclassOf<UGameplayEffect> StackEffect;

	UPROPERTY(EditDefaultsOnly, Category = "Overclock")
	FGameplayTag FireAbilityTag;

	UPROPERTY(EditDefaultsOnly, Category = "Overclock")
	FGameplayTag ReloadAbilityTag;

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
};
