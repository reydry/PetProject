#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "PPMenuScreenWidget.generated.h"

class UPPMenuButton;

/** Base of the screens with menu buttons. Exactly one button is highlighted: the last one that got the focus, hovering a button moves the focus to it. */
UCLASS(Abstract)
class PETPROJECT_API UPPMenuScreenWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:
	virtual TOptional<FUIInputConfig> GetDesiredInputConfig() const override;

protected:
	virtual TSharedRef<SWidget> RebuildWidget() override;
	virtual void NativeOnInitialized() override;
	virtual void NativeOnActivated() override;
	virtual UWidget* NativeGetDesiredFocusTarget() const override;
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

private:
	void HandleButtonHovered(UPPMenuButton* Button);
	void HighlightButton(UPPMenuButton* Button);

	UPROPERTY()
	TArray<UPPMenuButton*> MenuButtons;

	UPROPERTY()
	UPPMenuButton* HighlightedButton = nullptr;
};
