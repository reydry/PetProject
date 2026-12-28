#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PPUpgradeSlotWidget.generated.h"

class UButton;

DECLARE_MULTICAST_DELEGATE_OneParam(FOnUpgradeSlotClicked, int32 /*SlotIndex*/);

/** One upgrade in the level up window. Empty until upgrades are added to the game. */
UCLASS(Abstract)
class PETPROJECT_API UPPUpgradeSlotWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void Init(int32 InSlotIndex);
	void FocusSlot();

	FOnUpgradeSlotClicked OnClicked;

protected:
	virtual void NativeOnInitialized() override;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UButton* SelectButton;

private:
	UFUNCTION()
	void HandleButtonClicked();

	int32 SlotIndex = INDEX_NONE;
};
