#include "UI/HUD/PPHUDTextStyles.h"
#include "Engine/Font.h"
#include "Misc/PackageName.h"
#include "Styling/CoreStyle.h"
#include "UI/HUD/PPHUDColors.h"
#include "UObject/ConstructorHelpers.h"

void UPPHUDTextStyle::Setup(const TCHAR* Weight, float Size, const FLinearColor& TextColor, bool bShadow)
{
	const FString FontName = FString::Printf(TEXT("SofiaSansExtraCondensed-%s_Font"), Weight);
	const FString PackageName = TEXT("/Game/UI/Fonts/") + FontName;

	Font = FCoreStyle::GetDefaultFontStyle("Bold", Size);

	if (FPackageName::DoesPackageExist(PackageName))
	{
		const ConstructorHelpers::FObjectFinder<UFont> FontFinder(*(PackageName + TEXT(".") + FontName));

		if (FontFinder.Succeeded())
		{
			Font = FSlateFontInfo(FontFinder.Object, Size);
		}
	}

	Color = TextColor;
	bUsesDropShadow = bShadow;
	ShadowOffset = FVector2D(0.0, 3.0);
	ShadowColor = FLinearColor::Black.CopyWithNewOpacity(0.8f);
}

UPPHUDTextStyle_Number::UPPHUDTextStyle_Number()
{
	Setup(TEXT("ExtraBold"), 99.0f, PPHUDColors::TextMain());
}

UPPHUDTextStyle_Maximum::UPPHUDTextStyle_Maximum()
{
	Setup(TEXT("SemiBold"), 36.0f, PPHUDColors::TextDim());
}

UPPHUDTextStyle_Label::UPPHUDTextStyle_Label()
{
	Setup(TEXT("SemiBold"), 27.0f, PPHUDColors::TextDim());
}

UPPHUDTextStyle_Level::UPPHUDTextStyle_Level()
{
	Setup(TEXT("ExtraBold"), 36.0f, PPHUDColors::TextMain());
}

UPPHUDTextStyle_Experience::UPPHUDTextStyle_Experience()
{
	Setup(TEXT("SemiBold"), 25.0f, PPHUDColors::XpText());
}

UPPHUDTextStyle_Badge::UPPHUDTextStyle_Badge()
{
	Setup(TEXT("ExtraBold"), 27.0f, PPHUDColors::BadgeText(), false);
}
