#include "UI/PPLevelUpWidget.h"
#include "UI/PPUpgradeSlotWidget.h"

void UPPLevelUpWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	UPPUpgradeSlotWidget* UpgradeSlots[] = { UpgradeSlot0, UpgradeSlot1, UpgradeSlot2 };

	for (int32 Index = 0; Index < UE_ARRAY_COUNT(UpgradeSlots); ++Index)
	{
		UpgradeSlots[Index]->Init(Index);
		UpgradeSlots[Index]->OnClicked.AddUObject(this, &ThisClass::HandleSlotClicked);
	}
}

void UPPLevelUpWidget::FocusFirstSlot()
{
	UpgradeSlot0->FocusSlot();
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
