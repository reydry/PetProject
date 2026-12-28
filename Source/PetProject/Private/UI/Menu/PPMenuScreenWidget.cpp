#include "UI/Menu/PPMenuScreenWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Components/PanelWidget.h"
#include "Input/CommonUIInputTypes.h"
#include "UI/Menu/PPMenuButton.h"
#include "Widgets/Layout/SBox.h"

namespace
{
	/** Hides the frame that Slate draws around the focused widget, the highlighted button already shows the focus */
	class SPPNoFocusFrameBox : public SBox
	{
	public:
		virtual TOptional<bool> OnQueryShowFocus(const EFocusCause InFocusCause) const override
		{
			return false;
		}
	};
}

TSharedRef<SWidget> UPPMenuScreenWidget::RebuildWidget()
{
	return SNew(SPPNoFocusFrameBox)
	[
		Super::RebuildWidget()
	];
}

void UPPMenuScreenWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	WidgetTree->ForEachWidget([this](UWidget* Widget)
	{
		if (UPPMenuButton* Button = Cast<UPPMenuButton>(Widget))
		{
			MenuButtons.Add(Button);
			Button->OnFocusReceived().AddUObject(this, &ThisClass::HighlightButton, Button);
			Button->OnHovered().AddUObject(this, &ThisClass::HandleButtonHovered, Button);
		}
	});

	if (MenuButtons.IsEmpty())
	{
		return;
	}

	// The navigation goes around the list and never leaves it
	UPanelWidget* ButtonList = MenuButtons[0]->GetParent();
	ButtonList->SetNavigationRuleBase(EUINavigation::Up, EUINavigationRule::Wrap);
	ButtonList->SetNavigationRuleBase(EUINavigation::Down, EUINavigationRule::Wrap);
	ButtonList->SetNavigationRuleBase(EUINavigation::Left, EUINavigationRule::Stop);
	ButtonList->SetNavigationRuleBase(EUINavigation::Right, EUINavigationRule::Stop);
}

void UPPMenuScreenWidget::NativeOnActivated()
{
	if (!IsValid(HighlightedButton) && !MenuButtons.IsEmpty())
	{
		HighlightButton(MenuButtons[0]);
	}

	Super::NativeOnActivated();
}

TOptional<FUIInputConfig> UPPMenuScreenWidget::GetDesiredInputConfig() const
{
	return FUIInputConfig(ECommonInputMode::Menu, EMouseCaptureMode::NoCapture);
}

UWidget* UPPMenuScreenWidget::NativeGetDesiredFocusTarget() const
{
	return HighlightedButton;
}

FReply UPPMenuScreenWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	// A click on an empty place must not take the focus from the buttons
	FReply Reply = FReply::Handled();

	if (IsValid(HighlightedButton))
	{
		Reply.SetUserFocus(HighlightedButton->TakeWidget(), EFocusCause::Mouse);
	}

	return Reply;
}

void UPPMenuScreenWidget::HandleButtonHovered(UPPMenuButton* Button)
{
	// A screen under another one can still get the mouse
	if (IsActivated())
	{
		Button->SetFocus();
	}
}

void UPPMenuScreenWidget::HighlightButton(UPPMenuButton* Button)
{
	if (HighlightedButton == Button)
	{
		return;
	}

	if (IsValid(HighlightedButton))
	{
		HighlightedButton->SetIsHighlighted(false);
	}

	HighlightedButton = Button;
	HighlightedButton->SetIsHighlighted(true);
}
