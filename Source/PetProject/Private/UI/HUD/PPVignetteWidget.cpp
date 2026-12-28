#include "UI/HUD/PPVignetteWidget.h"
#include "Rendering/DrawElements.h"
#include "UI/HUD/PPHUDColors.h"
#include "Widgets/SLeafWidget.h"

class SPPVignette : public SLeafWidget
{
public:
	SLATE_BEGIN_ARGS(SPPVignette) {}
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs)
	{
		SetCanTick(false);
	}

	void SetStyle(const FLinearColor& NewColor, float NewWidth)
	{
		Color = NewColor;
		Width = NewWidth;
		Invalidate(EInvalidateWidgetReason::Paint);
	}

	virtual int32 OnPaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry, const FSlateRect& MyCullingRect, FSlateWindowElementList& OutDrawElements, int32 LayerId, const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const override
	{
		const FVector2f Size(AllottedGeometry.GetLocalSize());
		const FLinearColor EdgeColor = Color * InWidgetStyle.GetColorAndOpacityTint();
		const FLinearColor InnerColor = EdgeColor.CopyWithNewOpacity(0.0f);

		auto DrawGradient = [&](const FVector2f& Position, const FVector2f& GradientSize, bool bAlongX, bool bEdgeIsFirst)
		{
			TArray<FSlateGradientStop> Stops;
			Stops.Emplace(FVector2f::ZeroVector, bEdgeIsFirst ? EdgeColor : InnerColor);
			Stops.Emplace(GradientSize, bEdgeIsFirst ? InnerColor : EdgeColor);

			// Orient_Vertical means vertical stripes, so the color changes along X
			FSlateDrawElement::MakeGradient(OutDrawElements, LayerId, AllottedGeometry.ToPaintGeometry(GradientSize, FSlateLayoutTransform(Position)), MoveTemp(Stops), bAlongX ? Orient_Vertical : Orient_Horizontal);
		};

		const FVector2f SideSize(FMath::Min(Width, Size.X), Size.Y);
		const FVector2f TopSize(Size.X, FMath::Min(Width, Size.Y));

		DrawGradient(FVector2f::ZeroVector, SideSize, true, true);
		DrawGradient(FVector2f(Size.X - SideSize.X, 0.0f), SideSize, true, false);
		DrawGradient(FVector2f::ZeroVector, TopSize, false, true);
		DrawGradient(FVector2f(0.0f, Size.Y - TopSize.Y), TopSize, false, false);

		return LayerId;
	}

protected:
	virtual FVector2D ComputeDesiredSize(float LayoutScaleMultiplier) const override
	{
		return FVector2D::ZeroVector;
	}

private:
	FLinearColor Color = FLinearColor::Transparent;
	float Width = 0.0f;
};

UPPVignetteWidget::UPPVignetteWidget()
	: Color(PPHUDColors::Vignette())
{
	SetVisibilityInternal(ESlateVisibility::HitTestInvisible);
}

TSharedRef<SWidget> UPPVignetteWidget::RebuildWidget()
{
	MyVignette = SNew(SPPVignette);
	return MyVignette.ToSharedRef();
}

void UPPVignetteWidget::SynchronizeProperties()
{
	Super::SynchronizeProperties();

	if (MyVignette.IsValid())
	{
		MyVignette->SetStyle(Color, Width);
	}
}

void UPPVignetteWidget::ReleaseSlateResources(bool bReleaseChildren)
{
	Super::ReleaseSlateResources(bReleaseChildren);
	MyVignette.Reset();
}

#if WITH_EDITOR
const FText UPPVignetteWidget::GetPaletteCategory()
{
	return NSLOCTEXT("PPHUD", "PaletteCategory", "PetProject");
}
#endif
