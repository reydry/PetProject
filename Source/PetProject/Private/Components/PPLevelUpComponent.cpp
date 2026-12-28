#include "Components/PPLevelUpComponent.h"
#include "Attributes/PPRogueSet.h"
#include "Blueprint/UserWidget.h"
#include "Controllers/PPPlayerController.h"
#include "PlayerState/PPRLPlayerState.h"
#include "UI/PPLevelUpWidget.h"
#include "Upgrades/PPUpgradeManagerComponent.h"

namespace
{
	constexpr int32 LevelUpWidgetZOrder = 100;
}

UPPLevelUpComponent::UPPLevelUpComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UPPLevelUpComponent::BeginPlay()
{
	Super::BeginPlay();

	const APlayerController* Controller = GetOwner<APlayerController>();
	APPRLPlayerState* State = IsValid(Controller) ? Controller->GetPlayerState<APPRLPlayerState>() : nullptr;

	if (!IsValid(State))
	{
		return;
	}

	RogueSet = State->GetRogueSet();
	UpgradeManager = State->GetUpgradeManager();

	if (IsValid(RogueSet))
	{
		RogueSet->OnLevelUpDelegate.AddDynamic(this, &ThisClass::HandleLevelUp);
	}
}

void UPPLevelUpComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (IsValid(RogueSet))
	{
		RogueSet->OnLevelUpDelegate.RemoveDynamic(this, &ThisClass::HandleLevelUp);
	}

	Super::EndPlay(EndPlayReason);
}

void UPPLevelUpComponent::HandleLevelUp()
{
	if (!IsValid(LevelUpWidgetClass) || !IsValid(UpgradeManager) || RogueSet->GetHealth() <= 0.0f)
	{
		return;
	}

	++PendingChoices;

	if (!IsValid(LevelUpWidget))
	{
		ShowNextChoice();
	}
}

bool UPPLevelUpComponent::ShowNextChoice()
{
	OfferedUpgrades = UpgradeManager->RollUpgrades(UPPLevelUpWidget::SlotCount);

	if (OfferedUpgrades.IsEmpty())
	{
		PendingChoices = 0;
		return false;
	}

	APPPlayerController* Controller = GetOwner<APPPlayerController>();

	LevelUpWidget = CreateWidget<UPPLevelUpWidget>(Controller, LevelUpWidgetClass);

	if (!IsValid(LevelUpWidget))
	{
		PendingChoices = 0;
		return false;
	}

	LevelUpWidget->SetUpgrades(OfferedUpgrades);
	LevelUpWidget->OnSlotSelected.AddDynamic(this, &ThisClass::HandleSlotSelected);
	LevelUpWidget->AddToViewport(LevelUpWidgetZOrder);

	Controller->PauseForMenu();

	// Shows the cursor and focuses the first slot, see GetDesiredInputConfig of the widget
	LevelUpWidget->ActivateWidget();

	return true;
}

void UPPLevelUpComponent::HandleSlotSelected(int32 SlotIndex)
{
	--PendingChoices;

	LevelUpWidget->DeactivateWidget();
	LevelUpWidget->RemoveFromParent();
	LevelUpWidget = nullptr;

	UpgradeManager->GrantUpgrade(OfferedUpgrades[SlotIndex]);

	if (PendingChoices <= 0 || !ShowNextChoice())
	{
		GetOwner<APPPlayerController>()->ResumeFromMenu();
	}
}
