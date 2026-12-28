#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "PPLevelUpWidget.generated.h"

class UPPUpgradeData;
class UPPUpgradeSlotWidget;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnUpgradeSlotSelectedSignature, int32, SlotIndex);

/** Level up window, only one of the shown upgrades can be picked */
UCLASS(Abstract)
class PETPROJECT_API UPPLevelUpWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:
	static constexpr int32 SlotCount = 3;

	/** Slots that have no upgrade are hidden */
	void SetUpgrades(const TArray<UPPUpgradeData*>& Upgrades);

	virtual TOptional<FUIInputConfig> GetDesiredInputConfig() const override;

	UPROPERTY(BlueprintAssignable)
	FOnUpgradeSlotSelectedSignature OnSlotSelected;

protected:
	virtual void NativeOnInitialized() override;
	virtual UWidget* NativeGetDesiredFocusTarget() const override;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UPPUpgradeSlotWidget* UpgradeSlot0;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UPPUpgradeSlotWidget* UpgradeSlot1;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UPPUpgradeSlotWidget* UpgradeSlot2;

private:
	TStaticArray<UPPUpgradeSlotWidget*, SlotCount> GetSlots() const;

	void HandleSlotClicked(int32 SlotIndex);

	bool bIsSlotSelected = false;
};
