#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PPLevelUpComponent.generated.h"

class UPPLevelUpWidget;
class UPPRogueSet;
class UPPUpgradeData;
class UPPUpgradeManagerComponent;

/** Lives on the player controller. Pauses the game on level up and lets the player pick one of the upgrades offered by the upgrade manager. */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class PETPROJECT_API UPPLevelUpComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPPLevelUpComponent();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UPPLevelUpWidget> LevelUpWidgetClass;

private:
	UFUNCTION()
	void HandleLevelUp();

	UFUNCTION()
	void HandleSlotSelected(int32 SlotIndex);

	/** False if there is nothing to offer */
	bool ShowNextChoice();

	UPROPERTY()
	UPPRogueSet* RogueSet = nullptr;

	UPROPERTY()
	UPPLevelUpWidget* LevelUpWidget = nullptr;

	UPROPERTY()
	UPPUpgradeManagerComponent* UpgradeManager = nullptr;

	UPROPERTY()
	TArray<UPPUpgradeData*> OfferedUpgrades;

	int32 PendingChoices = 0;
};
