#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PPLevelUpComponent.generated.h"

class UPPLevelUpWidget;
class UPPRogueSet;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnUpgradeSelectedSignature, int32, SlotIndex);

/** Lives on the player controller. Pauses the game on level up and lets the player pick one upgrade. */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class PETPROJECT_API UPPLevelUpComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPPLevelUpComponent();

	/** Called after the player picks an upgrade slot, the upgrade itself should be applied here */
	UPROPERTY(BlueprintAssignable)
	FOnUpgradeSelectedSignature OnUpgradeSelected;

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

	void ShowNextChoice();
	void FinishChoices();

	UPROPERTY()
	UPPRogueSet* RogueSet = nullptr;

	UPROPERTY()
	UPPLevelUpWidget* LevelUpWidget = nullptr;

	int32 PendingChoices = 0;
};
