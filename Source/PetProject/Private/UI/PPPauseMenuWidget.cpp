#include "UI/PPPauseMenuWidget.h"
#include "CommonButtonBase.h"
#include "InputCoreTypes.h"
#include "UI/ViewModels/PPPauseMenuViewModel.h"
#include "UI/ViewModels/PPViewModelCollection.h"

UPPPauseMenuWidget::UPPPauseMenuWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bIsBackHandler = true;
	CloseKeys = { EKeys::P, EKeys::Gamepad_Special_Right };
}

void UPPPauseMenuWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	ViewModel = PPViewModelCollection::Find<UPPPauseMenuViewModel>(*this, UPPPauseMenuViewModel::Name);

	if (IsValid(ViewModel))
	{
		ResumeButton->OnClicked().AddUObject(ViewModel, &UPPPauseMenuViewModel::Resume);
		MainMenuButton->OnClicked().AddUObject(ViewModel, &UPPPauseMenuViewModel::ExitToMenu);
	}
}

UWidget* UPPPauseMenuWidget::NativeGetDesiredFocusTarget() const
{
	// Only menu buttons can be highlighted, other buttons need a target too
	UWidget* FocusTarget = Super::NativeGetDesiredFocusTarget();
	return IsValid(FocusTarget) ? FocusTarget : ResumeButton;
}

FReply UPPPauseMenuWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	// The key that opened the menu may still be held, so its repeats are ignored
	if (!InKeyEvent.IsRepeat() && CloseKeys.Contains(InKeyEvent.GetKey()))
	{
		Resume();
		return FReply::Handled();
	}

	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

bool UPPPauseMenuWidget::NativeOnHandleBackAction()
{
	Resume();
	return true;
}

void UPPPauseMenuWidget::Resume()
{
	if (IsValid(ViewModel))
	{
		ViewModel->Resume();
	}
}
