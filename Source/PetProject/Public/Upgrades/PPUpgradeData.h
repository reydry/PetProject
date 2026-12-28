#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "PPUpgradeData.generated.h"

class UGameplayAbility;
class UGameplayEffect;
class UTexture2D;

UENUM(BlueprintType)
enum class EPPUpgradeRarity : uint8
{
	Common,
	Rare,
	Epic,
	Legendary
};

/** One upgrade that can be offered on level up: how it looks in the window and what the player gets */
UCLASS(BlueprintType)
class PETPROJECT_API UPPUpgradeData : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Display")
	FText DisplayName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Display", meta = (MultiLine = true))
	FText Description;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Display")
	UTexture2D* Icon = nullptr;

	/** Decides how often the upgrade is offered, see the rarity weights of the upgrade manager */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Upgrade")
	EPPUpgradeRarity Rarity = EPPUpgradeRarity::Common;

	/** How many times the upgrade can be taken during one run */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Upgrade", meta = (ClampMin = 1))
	int32 MaxStacks = 1;

	/** Applied every time the upgrade is taken, should have an infinite duration */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Upgrade")
	TArray<TSubclassOf<UGameplayEffect>> GrantedEffects;

	/** Given only when the upgrade is taken for the first time */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Upgrade")
	TArray<TSubclassOf<UGameplayAbility>> GrantedAbilities;
};
