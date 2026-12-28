#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "PPLevelUpWidget.generated.h"

class UPPUpgradeSlotWidget;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnUpgradeSlotSelectedSignature, int32, SlotIndex);

/** Level up window with three upgrade slots, only one of them can be picked */
UCLASS(Abstract)
class PETPROJECT_API UPPLevelUpWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:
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
	void HandleSlotClicked(int32 SlotIndex);

	bool bIsSlotSelected = false;
};
