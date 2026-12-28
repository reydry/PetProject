#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Upgrades/PPUpgradeData.h"
#include "PPUpgradeManagerComponent.generated.h"

class UPPUpgradeCollection;

/** Lives on the player state. Picks upgrades to offer from the collection and gives the chosen one to the player. */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class PETPROJECT_API UPPUpgradeManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPPUpgradeManagerComponent();

	/** Random different upgrades that still can be taken, less than Count if there are not enough of them */
	UFUNCTION(BlueprintCallable, BlueprintPure = false)
	TArray<UPPUpgradeData*> RollUpgrades(int32 Count) const;

	UFUNCTION(BlueprintCallable)
	void GrantUpgrade(UPPUpgradeData* Upgrade);

	UFUNCTION(BlueprintPure)
	int32 GetUpgradeStacks(const UPPUpgradeData* Upgrade) const;

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UPPUpgradeCollection* UpgradeCollection = nullptr;

	/** The bigger the weight, the more often upgrades of this rarity are offered */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TMap<EPPUpgradeRarity, float> RarityWeights;

private:
	float GetWeight(const UPPUpgradeData* Upgrade) const;

	UPROPERTY()
	TMap<const UPPUpgradeData*, int32> TakenUpgrades;
};
