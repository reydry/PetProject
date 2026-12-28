#pragma once

#include "CoreMinimal.h"
#include "Widgets/SLeafWidget.h"

struct FPPSegmentBarState
{
	/** How many segments are drawn */
	int32 SegmentCount = 1;

	/** How many of them are filled, the last one can be filled partially */
	float FilledSegments = 0.0f;

	float SegmentGap = 0.0f;
	float BackExtent = 0.0f;

	/** Positive: the top is shifted to the right, negative: to the left */
	float SlantAngle = 0.0f;
	bool bFillFromRight = false;

	FLinearColor FillColor = FLinearColor::White;
	FLinearColor BackColor = FLinearColor::Black;
	FVector2D DesiredSize = FVector2D::ZeroVector;
};

/** Slanted bar made of segments, everything is drawn in one element */
class PETPROJECT_API SPPSegmentBar : public SLeafWidget
{
public:
	SLATE_BEGIN_ARGS(SPPSegmentBar) {}
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

	void SetState(const FPPSegmentBarState& NewState);

	virtual int32 OnPaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry, const FSlateRect& MyCullingRect, FSlateWindowElementList& OutDrawElements, int32 LayerId, const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const override;

protected:
	virtual FVector2D ComputeDesiredSize(float LayoutScaleMultiplier) const override;

private:
	FPPSegmentBarState State;
};
