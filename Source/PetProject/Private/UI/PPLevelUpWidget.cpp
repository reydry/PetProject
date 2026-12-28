#include "UI/PPLevelUpWidget.h"
#include "UI/PPUpgradeSlotWidget.h"
#include "Input/CommonUIInputTypes.h"
#include "Input/UIActionBindingHandle.h"

void UPPLevelUpWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	UPPUpgradeSlotWidget* UpgradeSlots[] = { UpgradeSlot0, UpgradeSlot1, UpgradeSlot2 };

	for (int32 Index = 0; Index < UE_ARRAY_COUNT(UpgradeSlots); ++Index)
	{
		UpgradeSlots[Index]->OnClicked().AddUObject(this, &ThisClass::HandleSlotClicked, Index);
	}
}

TOptional<FUIInputConfig> UPPLevelUpWidget::GetDesiredInputConfig() const
{
	return FUIInputConfig(ECommonInputMode::Menu, EMouseCaptureMode::NoCapture);
}

UWidget* UPPLevelUpWidget::NativeGetDesiredFocusTarget() const
{
	return UpgradeSlot0;
}

void UPPLevelUpWidget::HandleSlotClicked(int32 SlotIndex)
{
	if (bIsSlotSelected)
	{
		return;
	}

	bIsSlotSelected = true;
	OnSlotSelected.Broadcast(SlotIndex);
}
