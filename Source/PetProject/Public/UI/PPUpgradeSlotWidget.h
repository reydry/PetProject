#pragma once

#include "CoreMinimal.h"
#include "CommonButtonBase.h"
#include "PPUpgradeSlotWidget.generated.h"

class UImage;
class UPPUpgradeData;
class UTextBlock;

/** One upgrade in the level up window */
UCLASS(Abstract)
class PETPROJECT_API UPPUpgradeSlotWidget : public UCommonButtonBase
{
	GENERATED_BODY()

public:
	void SetUpgrade(const UPPUpgradeData* Upgrade);

protected:
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UImage* IconImage;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UTextBlock* NameText;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UTextBlock* RarityText;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UTextBlock* DescriptionText;
};
