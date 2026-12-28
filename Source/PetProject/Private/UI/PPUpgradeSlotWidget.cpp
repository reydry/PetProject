#include "UI/PPUpgradeSlotWidget.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Upgrades/PPUpgradeData.h"

void UPPUpgradeSlotWidget::SetUpgrade(const UPPUpgradeData* Upgrade)
{
	NameText->SetText(Upgrade->DisplayName);
	RarityText->SetText(UEnum::GetDisplayValueAsText(Upgrade->Rarity));
	DescriptionText->SetText(Upgrade->Description);

	// The image set in the widget blueprint stays as a placeholder
	if (IsValid(Upgrade->Icon))
	{
		IconImage->SetBrushFromTexture(Upgrade->Icon);
	}
}
