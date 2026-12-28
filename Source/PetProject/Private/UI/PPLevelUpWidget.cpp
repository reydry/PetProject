#include "UI/PPLevelUpWidget.h"
#include "UI/PPUpgradeSlotWidget.h"
#include "Input/CommonUIInputTypes.h"
#include "Input/UIActionBindingHandle.h"

void UPPLevelUpWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	const TStaticArray<UPPUpgradeSlotWidget*, SlotCount> UpgradeSlots = GetSlots();

	for (int32 Index = 0; Index < SlotCount; ++Index)
	{
		UpgradeSlots[Index]->OnClicked().AddUObject(this, &ThisClass::HandleSlotClicked, Index);
	}
}

void UPPLevelUpWidget::SetUpgrades(const TArray<UPPUpgradeData*>& Upgrades)
{
	const TStaticArray<UPPUpgradeSlotWidget*, SlotCount> UpgradeSlots = GetSlots();

	for (int32 Index = 0; Index < SlotCount; ++Index)
	{
		if (Upgrades.IsValidIndex(Index))
		{
			UpgradeSlots[Index]->SetUpgrade(Upgrades[Index]);
		}
		else
		{
			UpgradeSlots[Index]->SetVisibility(ESlateVisibility::Collapsed);
		}
	}
}

TStaticArray<UPPUpgradeSlotWidget*, UPPLevelUpWidget::SlotCount> UPPLevelUpWidget::GetSlots() const
{
	TStaticArray<UPPUpgradeSlotWidget*, SlotCount> UpgradeSlots;
	UpgradeSlots[0] = UpgradeSlot0;
	UpgradeSlots[1] = UpgradeSlot1;
	UpgradeSlots[2] = UpgradeSlot2;

	return UpgradeSlots;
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
