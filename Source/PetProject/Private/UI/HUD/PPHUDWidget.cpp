#include "UI/HUD/PPHUDWidget.h"

UPPHUDWidget::UPPHUDWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	SetVisibilityInternal(ESlateVisibility::HitTestInvisible);
	SetIsFocusable(false);
}
