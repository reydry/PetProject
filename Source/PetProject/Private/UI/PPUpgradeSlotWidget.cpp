#include "UI/PPUpgradeSlotWidget.h"
#include "Components/Button.h"

void UPPUpgradeSlotWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	SelectButton->OnClicked.AddDynamic(this, &ThisClass::HandleButtonClicked);
}

void UPPUpgradeSlotWidget::Init(int32 InSlotIndex)
{
	SlotIndex = InSlotIndex;
}

void UPPUpgradeSlotWidget::FocusSlot()
{
	SelectButton->SetUserFocus(GetOwningPlayer());
}

void UPPUpgradeSlotWidget::HandleButtonClicked()
{
	OnClicked.Broadcast(SlotIndex);
}
