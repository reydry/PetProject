#include "Components/PPLevelUpComponent.h"
#include "Attributes/PPRogueSet.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "GameFramework/PlayerController.h"
#include "PlayerState/PPRLPlayerState.h"
#include "UI/PPLevelUpWidget.h"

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
	if (!IsValid(LevelUpWidgetClass) || RogueSet->GetHealth() <= 0.0f)
	{
		return;
	}

	++PendingChoices;

	if (!IsValid(LevelUpWidget))
	{
		ShowNextChoice();
	}
}

void UPPLevelUpComponent::ShowNextChoice()
{
	APlayerController* Controller = GetOwner<APlayerController>();

	LevelUpWidget = CreateWidget<UPPLevelUpWidget>(Controller, LevelUpWidgetClass);

	if (!IsValid(LevelUpWidget))
	{
		PendingChoices = 0;
		return;
	}

	LevelUpWidget->OnSlotSelected.AddDynamic(this, &ThisClass::HandleSlotSelected);
	LevelUpWidget->AddToViewport(LevelUpWidgetZOrder);

	// The window takes the focus, so the game would never see the release of a button that is held now
	Controller->FlushPressedKeys();
	Controller->SetPause(true);

	LevelUpWidget->FocusFirstSlot();
}

void UPPLevelUpComponent::HandleSlotSelected(int32 SlotIndex)
{
	--PendingChoices;

	LevelUpWidget->RemoveFromParent();
	LevelUpWidget = nullptr;

	OnUpgradeSelected.Broadcast(SlotIndex);

	if (PendingChoices > 0)
	{
		ShowNextChoice();
	}
	else
	{
		FinishChoices();
	}
}

void UPPLevelUpComponent::FinishChoices()
{
	GetOwner<APlayerController>()->SetPause(false);
	UWidgetBlueprintLibrary::SetFocusToGameViewport();
}
