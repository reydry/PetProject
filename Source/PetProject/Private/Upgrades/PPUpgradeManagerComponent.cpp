#include "Upgrades/PPUpgradeManagerComponent.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "Upgrades/PPUpgradeCollection.h"
#include "Utils/PPTuning.h"

UPPUpgradeManagerComponent::UPPUpgradeManagerComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

	RarityWeights.Add(EPPUpgradeRarity::Common, 60.0f);
	RarityWeights.Add(EPPUpgradeRarity::Rare, 25.0f);
	RarityWeights.Add(EPPUpgradeRarity::Epic, 10.0f);
	RarityWeights.Add(EPPUpgradeRarity::Legendary, 5.0f);
}

TArray<UPPUpgradeData*> UPPUpgradeManagerComponent::RollUpgrades(int32 Count) const
{
	if (!IsValid(UpgradeCollection))
	{
		return {};
	}

	TArray<UPPUpgradeData*> Pool;
	float TotalWeight = 0.0f;

	for (UPPUpgradeData* Upgrade : UpgradeCollection->Upgrades)
	{
		if (IsValid(Upgrade) && GetWeight(Upgrade) > 0.0f && GetUpgradeStacks(Upgrade) < Upgrade->MaxStacks && !Pool.Contains(Upgrade))
		{
			Pool.Add(Upgrade);
			TotalWeight += GetWeight(Upgrade);
		}
	}

	TArray<UPPUpgradeData*> Result;

	while (Result.Num() < Count && !Pool.IsEmpty())
	{
		float Roll = FMath::FRandRange(0.0f, TotalWeight);
		int32 PickedIndex = 0;

		// The last upgrade takes what is left of the roll because of float errors
		while (PickedIndex < Pool.Num() - 1 && Roll > GetWeight(Pool[PickedIndex]))
		{
			Roll -= GetWeight(Pool[PickedIndex]);
			++PickedIndex;
		}

		TotalWeight -= GetWeight(Pool[PickedIndex]);
		Result.Add(Pool[PickedIndex]);
		Pool.RemoveAt(PickedIndex);
	}

	return Result;
}

void UPPUpgradeManagerComponent::GrantUpgrade(UPPUpgradeData* Upgrade)
{
	UAbilitySystemComponent* AbilitySystem = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(GetOwner());

	if (!IsValid(Upgrade) || !IsValid(AbilitySystem) || GetUpgradeStacks(Upgrade) >= Upgrade->MaxStacks)
	{
		return;
	}

	int32& Stacks = TakenUpgrades.FindOrAdd(Upgrade);
	++Stacks;

	FGameplayEffectContextHandle Context = AbilitySystem->MakeEffectContext();
	Context.AddSourceObject(Upgrade);

	for (const TSubclassOf<UGameplayEffect>& Effect : Upgrade->GrantedEffects)
	{
		if (Effect)
		{
			AbilitySystem->ApplyGameplayEffectToSelf(Effect.GetDefaultObject(), 1.0f, Context);
		}
	}

	if (Stacks == 1)
	{
		for (const TSubclassOf<UGameplayAbility>& Ability : Upgrade->GrantedAbilities)
		{
			if (Ability)
			{
				AbilitySystem->GiveAbility(FGameplayAbilitySpec(Ability, 1, INDEX_NONE, Upgrade));
			}
		}
	}
}

int32 UPPUpgradeManagerComponent::GetUpgradeStacks(const UPPUpgradeData* Upgrade) const
{
	return TakenUpgrades.FindRef(Upgrade);
}

float UPPUpgradeManagerComponent::GetWeight(const UPPUpgradeData* Upgrade) const
{
	const float Weight = RarityWeights.FindRef(Upgrade->Rarity);

	switch (Upgrade->Rarity)
	{
	case EPPUpgradeRarity::Common:
		return PPTuning::Get(PPTuning::CVarWeightCommon, Weight);
	case EPPUpgradeRarity::Rare:
		return PPTuning::Get(PPTuning::CVarWeightRare, Weight);
	case EPPUpgradeRarity::Epic:
		return PPTuning::Get(PPTuning::CVarWeightEpic, Weight);
	case EPPUpgradeRarity::Legendary:
		return PPTuning::Get(PPTuning::CVarWeightLegendary, Weight);
	default:
		return Weight;
	}
}
