#include "UI/PPPauseMenuWidget.h"
#include "CommonButtonBase.h"
#include "Input/CommonUIInputTypes.h"
#include "InputCoreTypes.h"
#include "Kismet/GameplayStatics.h"

UPPPauseMenuWidget::UPPPauseMenuWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bIsBackHandler = true;
	CloseKeys = { EKeys::P, EKeys::Gamepad_Special_Right };
}

void UPPPauseMenuWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	ResumeButton->OnClicked().AddUObject(this, &ThisClass::HandleResumeClicked);
	MainMenuButton->OnClicked().AddUObject(this, &ThisClass::HandleMainMenuClicked);
}

TOptional<FUIInputConfig> UPPPauseMenuWidget::GetDesiredInputConfig() const
{
	return FUIInputConfig(ECommonInputMode::Menu, EMouseCaptureMode::NoCapture);
}

UWidget* UPPPauseMenuWidget::NativeGetDesiredFocusTarget() const
{
	return ResumeButton;
}

FReply UPPPauseMenuWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	// The key that opened the menu may still be held, so its repeats are ignored
	if (!InKeyEvent.IsRepeat() && CloseKeys.Contains(InKeyEvent.GetKey()))
	{
		DeactivateWidget();
		return FReply::Handled();
	}

	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

void UPPPauseMenuWidget::HandleResumeClicked()
{
	DeactivateWidget();
}

void UPPPauseMenuWidget::HandleMainMenuClicked()
{
	UGameplayStatics::OpenLevelBySoftObjectPtr(this, MainMenuLevel);
}
