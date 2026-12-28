#pragma once

#include "CoreMinimal.h"
#include "CommonButtonBase.h"
#include "PPMenuButton.generated.h"

class UCommonTextBlock;

/** Button of the menus. The screen decides which button is highlighted, see UPPMenuScreenWidget. */
UCLASS(Abstract)
class PETPROJECT_API UPPMenuButton : public UCommonButtonBase
{
	GENERATED_BODY()

public:
	void SetIsHighlighted(bool bNewIsHighlighted);

protected:
	virtual void NativePreConstruct() override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Menu Button")
	FText Text;

	/** How far the text moves to the right in the highlighted button */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Menu Button")
	float HighlightedTextOffset = 48.0f;

	/** Shown only in the highlighted button */
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UWidget* Plate;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UCommonTextBlock* Label;

private:
	void UpdateLook();

	bool bIsHighlighted = false;
};
