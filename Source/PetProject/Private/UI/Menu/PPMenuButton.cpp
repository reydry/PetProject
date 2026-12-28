#include "UI/Menu/PPMenuButton.h"
#include "CommonTextBlock.h"
#include "UI/Menu/PPMenuStyles.h"

namespace
{
	constexpr int32 ButtonWidth = 600;
	constexpr int32 ButtonHeight = 114;
}

void UPPMenuButton::NativePreConstruct()
{
	Super::NativePreConstruct();

	SetStyle(UPPMenuButtonStyle::StaticClass());
	SetMinDimensions(ButtonWidth, ButtonHeight);

	Label->SetText(Text);
	UpdateLook();
}

void UPPMenuButton::SetIsHighlighted(bool bNewIsHighlighted)
{
	bIsHighlighted = bNewIsHighlighted;
	UpdateLook();
}

void UPPMenuButton::UpdateLook()
{
	Plate->SetVisibility(bIsHighlighted ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Hidden);

	if (bIsHighlighted)
	{
		Label->SetStyle(UPPMenuTextStyle_ButtonHighlighted::StaticClass());
	}
	else
	{
		Label->SetStyle(UPPMenuTextStyle_Button::StaticClass());
	}

	Label->SetRenderTranslation(FVector2D(bIsHighlighted ? HighlightedTextOffset : 0.0f, 0.0f));
}
