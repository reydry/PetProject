#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "PPUpgradeCollection.generated.h"

class UPPUpgradeData;

/** All upgrades of the game, the upgrade manager offers only the ones listed here */
UCLASS(BlueprintType)
class PETPROJECT_API UPPUpgradeCollection : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Upgrades")
	TArray<UPPUpgradeData*> Upgrades;
};