#include "UI/Menu/PPInputHintWidget.h"
#include "Brushes/SlateRoundedBoxBrush.h"
#include "CommonInputBaseTypes.h"
#include "CommonInputSettings.h"
#include "CommonInputSubsystem.h"
#include "CommonTextBlock.h"
#include "CommonUITypes.h"
#include "Components/Border.h"
#include "Components/Image.h"
#include "ICommonInputModule.h"
#include "UI/HUD/PPHUDColors.h"
#include "UI/Menu/PPMenuStyles.h"

void UPPInputHintWidget::NativePreConstruct()
{
	Super::NativePreConstruct();

	KeyFrame->SetBrush(FSlateRoundedBoxBrush(FLinearColor::Transparent, 0.0f, PPHUDColors::TextDim(), 3.0f));
	KeyFrame->SetPadding(FMargin(15.0f, 3.0f));
	KeyText->SetStyle(UPPMenuTextStyle_Key::StaticClass());
	HintText->SetStyle(UPPMenuTextStyle_Hint::StaticClass());
	HintText->SetText(Text);

	ShowKey(ECommonInputType::MouseAndKeyboard);
}

void UPPInputHintWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (UCommonInputSubsystem* InputSubsystem = GetInputSubsystem())
	{
		InputSubsystem->OnInputMethodChangedNative.AddUObject(this, &ThisClass::ShowKey);
		ShowKey(InputSubsystem->GetCurrentInputType());
	}
}

void UPPInputHintWidget::NativeDestruct()
{
	if (UCommonInputSubsystem* InputSubsystem = GetInputSubsystem())
	{
		InputSubsystem->OnInputMethodChangedNative.RemoveAll(this);
	}

	Super::NativeDestruct();
}

void UPPInputHintWidget::ShowKey(ECommonInputType InputType)
{
	const UCommonInputSettings& Settings = ICommonInputModule::GetSettings();
	const FDataTableRowHandle Row = Action == EPPInputHintAction::Confirm ? Settings.GetDefaultClickAction() : Settings.GetDefaultBackAction();
	const FCommonInputActionDataBase* ActionData = CommonUI::GetInputActionData(Row);

	if (!ActionData)
	{
		return;
	}

	const UCommonInputSubsystem* InputSubsystem = GetInputSubsystem();
	const FName GamepadName = IsValid(InputSubsystem) ? InputSubsystem->GetCurrentGamepadName() : NAME_None;
	const FKey Key = ActionData->GetInputTypeInfo(InputType, GamepadName).GetKey();

	FSlateBrush Icon;
	const bool bHasIcon = InputType == ECommonInputType::Gamepad && UCommonInputPlatformSettings::Get()->TryGetInputBrush(Icon, Key, InputType, GamepadName);

	if (bHasIcon)
	{
		KeyIcon->SetBrush(Icon);
	}

	KeyText->SetText(Key.GetDisplayName(false));
	KeyIcon->SetVisibility(bHasIcon ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
	KeyFrame->SetVisibility(bHasIcon ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
}
