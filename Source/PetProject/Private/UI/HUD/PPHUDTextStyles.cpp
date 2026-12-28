#include "UI/HUD/PPHUDTextStyles.h"
#include "Styling/CoreStyle.h"
#include "UI/HUD/PPHUDColors.h"

void UPPHUDTextStyle::Setup(float Size, const FLinearColor& TextColor, bool bShadow)
{
	Font = FCoreStyle::GetDefaultFontStyle("Bold", Size);
	Color = TextColor;
	bUsesDropShadow = bShadow;
	ShadowOffset = FVector2D(0.0, 3.0);
	ShadowColor = FLinearColor::Black.CopyWithNewOpacity(0.8f);
}

UPPHUDTextStyle_Number::UPPHUDTextStyle_Number()
{
	Setup(99.0f, PPHUDColors::TextMain());
}

UPPHUDTextStyle_Maximum::UPPHUDTextStyle_Maximum()
{
	Setup(36.0f, PPHUDColors::TextDim());
}

UPPHUDTextStyle_Label::UPPHUDTextStyle_Label()
{
	Setup(27.0f, PPHUDColors::TextDim());
}

UPPHUDTextStyle_Level::UPPHUDTextStyle_Level()
{
	Setup(36.0f, PPHUDColors::TextMain());
}

UPPHUDTextStyle_Experience::UPPHUDTextStyle_Experience()
{
	Setup(25.0f, PPHUDColors::XpText());
}

UPPHUDTextStyle_Badge::UPPHUDTextStyle_Badge()
{
	Setup(27.0f, PPHUDColors::BadgeText(), false);
}
