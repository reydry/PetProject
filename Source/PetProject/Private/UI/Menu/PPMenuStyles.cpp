#include "UI/Menu/PPMenuStyles.h"
#include "UI/HUD/PPHUDColors.h"

UPPMenuTextStyle_GameTitle::UPPMenuTextStyle_GameTitle()
{
	Setup(TEXT("ExtraBold"), 149.0f, PPHUDColors::TextMain(), true);

	// 162 between the lines instead of the natural height of the font
	LineHeightPercentage = 0.68f;
}

UPPMenuTextStyle_ScreenTitle::UPPMenuTextStyle_ScreenTitle()
{
	Setup(TEXT("ExtraBold"), 149.0f, PPHUDColors::TextMain(), false);
}

UPPMenuTextStyle_Message::UPPMenuTextStyle_Message()
{
	Setup(TEXT("SemiBold"), 36.0f, PPHUDColors::TextDim(), false);
}

UPPMenuTextStyle_Button::UPPMenuTextStyle_Button()
{
	Setup(TEXT("ExtraBold"), 68.0f, PPHUDColors::TextMain(), true);
}

UPPMenuTextStyle_ButtonHighlighted::UPPMenuTextStyle_ButtonHighlighted()
{
	Setup(TEXT("ExtraBold"), 68.0f, PPHUDColors::BadgeText(), false);
}

UPPMenuTextStyle_Key::UPPMenuTextStyle_Key()
{
	Setup(TEXT("ExtraBold"), 27.0f, PPHUDColors::TextMain(), false);
}

UPPMenuTextStyle_Hint::UPPMenuTextStyle_Hint()
{
	Setup(TEXT("SemiBold"), 27.0f, PPHUDColors::TextDim(), false);
}

UPPMenuButtonStyle::UPPMenuButtonStyle()
{
	for (FSlateBrush* Brush : { &NormalBase, &NormalHovered, &NormalPressed, &SelectedBase, &SelectedHovered, &SelectedPressed, &Disabled })
	{
		Brush->DrawAs = ESlateBrushDrawType::NoDrawType;
	}
}
