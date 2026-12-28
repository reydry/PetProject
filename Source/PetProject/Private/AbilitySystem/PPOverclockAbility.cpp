#include "AbilitySystem/PPOverclockAbility.h"
#include "AbilitySystemComponent.h"
#include "Attributes/PPRogueSet.h"
#include "Engine/World.h"

UPPOverclockAbility::UPPOverclockAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

void UPPOverclockAbility::OnAvatarSet(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec)
{
	Super::OnAvatarSet(ActorInfo, Spec);

	if (!Spec.IsActive())
	{
		ActorInfo->AbilitySystemComponent->TryActivateAbility(Spec.Handle);
	}
}

void UPPOverclockAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	CommitHandle = ActorInfo->AbilitySystemComponent->AbilityCommittedCallbacks.AddUObject(this, &ThisClass::OnAbilityCommitted);
}

void UPPOverclockAbility::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	if (IsEndAbilityValid(Handle, ActorInfo))
	{
		if (UAbilitySystemComponent* AbilitySystem = GetAbilitySystemComponentFromActorInfo())
		{
			AbilitySystem->AbilityCommittedCallbacks.Remove(CommitHandle);
			ResetStacks();
		}
	}

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

bool UPPOverclockAbility::IsTickable() const
{
	return IsActive();
}

ETickableTickType UPPOverclockAbility::GetTickableTickType() const
{
	return IsTemplate() ? ETickableTickType::Never : ETickableTickType::Conditional;
}

UWorld* UPPOverclockAbility::GetTickableGameObjectWorld() const
{
	return GetWorld();
}

TStatId UPPOverclockAbility::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(UPPOverclockAbility, STATGROUP_Tickables);
}

void UPPOverclockAbility::Tick(float DeltaTime)
{
	const double Time = GetWorld()->GetTimeSeconds();
	FrameTime = DeltaTime;

	if (IsReloading())
	{
		KeepStacksUntil = Time + ReloadGraceTime;
	}

	const FGameplayAbilitySpec* FireAbility = FindHeldFireAbility();

	if (!FireAbility)
	{
		if (Time >= KeepStacksUntil)
		{
			ResetStacks();
		}

		return;
	}

	// Fails until the cooldown or the reload ends
	if (!FireAbility->IsActive())
	{
		GetAbilitySystemComponentFromActorInfo()->TryActivateAbility(FireAbility->Handle);
	}

	if (LastShotTime < 0.0 || Time - LastShotTime > MaxShotInterval)
	{
		return;
	}

	ShootingTime += FrameTime;

	while (ShootingTime >= TimePerStack)
	{
		ShootingTime -= TimePerStack;

		if (StackEffect)
		{
			StackHandle = ApplyGameplayEffectToOwner(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, StackEffect.GetDefaultObject(), 1.0f);
		}
	}
}

void UPPOverclockAbility::OnAbilityCommitted(UGameplayAbility* Ability)
{
	if (!IsValid(Ability) || !Ability->GetAssetTags().HasTag(FireAbilityTag))
	{
		return;
	}

	LastShotTime = GetWorld()->GetTimeSeconds();

	// The cooldown ended between two frames and the shot had to wait for the second one.
	// The next cooldown is shorter by this delay, so the fire rate does not depend on the frame rate
	const double Delay = LastShotTime - CooldownEndTime;

	if (Delay > 0.0 && Delay <= FrameTime)
	{
		ShortenCooldown(*Ability, Delay);
	}

	CooldownEndTime = LastShotTime + Ability->GetCooldownTimeRemaining(Ability->GetCurrentActorInfo());
}

void UPPOverclockAbility::ShortenCooldown(const UGameplayAbility& Ability, float Seconds)
{
	const FGameplayTagContainer* CooldownTags = Ability.GetCooldownTags();

	if (!CooldownTags)
	{
		return;
	}

	UAbilitySystemComponent* AbilitySystem = GetAbilitySystemComponentFromActorInfo();

	for (const FActiveGameplayEffectHandle& Cooldown : AbilitySystem->GetActiveEffects(FGameplayEffectQuery::MakeQuery_MatchAnyOwningTags(*CooldownTags)))
	{
		AbilitySystem->ModifyActiveEffectStartTime(Cooldown, -Seconds);
	}
}

void UPPOverclockAbility::ResetStacks()
{
	if (StackHandle.IsValid())
	{
		GetAbilitySystemComponentFromActorInfo()->RemoveActiveGameplayEffect(StackHandle);
		StackHandle.Invalidate();
	}

	ShootingTime = 0.0f;
	LastShotTime = -1.0;
}

const FGameplayAbilitySpec* UPPOverclockAbility::FindHeldFireAbility() const
{
	const UAbilitySystemComponent* AbilitySystem = GetAbilitySystemComponentFromActorInfo();

	// The release of the button does not come after death because the input is disabled
	if (!IsValid(AbilitySystem) || AbilitySystem->GetNumericAttribute(UPPRogueSet::GetHealthAttribute()) <= 0.0f)
	{
		return nullptr;
	}

	return AbilitySystem->GetActivatableAbilities().FindByPredicate([this](const FGameplayAbilitySpec& Spec)
	{
		return Spec.InputPressed && IsValid(Spec.Ability) && Spec.Ability->GetAssetTags().HasTag(FireAbilityTag);
	});
}

bool UPPOverclockAbility::IsReloading() const
{
	return GetAbilitySystemComponentFromActorInfo()->GetActivatableAbilities().ContainsByPredicate([this](const FGameplayAbilitySpec& Spec)
	{
		return Spec.IsActive() && IsValid(Spec.Ability) && Spec.Ability->GetAssetTags().HasTag(ReloadAbilityTag);
	});
}
