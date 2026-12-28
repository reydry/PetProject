#include "UI/HUD/SPPSegmentBar.h"
#include "Rendering/DrawElements.h"

namespace
{
	/** Collects slanted quads, their left and right edges are smoothed because Slate does not smooth custom vertices */
	struct FSlantedQuads
	{
		TArray<FSlateVertex> Vertices;
		TArray<SlateIndex> Indexes;

		FSlateRenderTransform Transform;
		float Height = 0.0f;
		float Slope = 0.0f;
		float Smoothing = 0.0f;

		/** Left and Right are positions along the narrowest side, Extent makes the quad bigger in all directions */
		void Add(float Left, float Right, float Extent, const FLinearColor& Color)
		{
			Left -= Extent;
			Right += Extent;

			if (Right <= Left)
			{
				return;
			}

			const float Edge = FMath::Min(Smoothing, (Right - Left) * 0.5f);
			const float Columns[] = { Left - Edge, Left + Edge, Right - Edge, Right + Edge };
			// The shader of custom vertices takes the color as it is, without the conversion that other elements get
			const FColor Solid = Color.ToFColor(true);
			const FColor Transparent = Solid.WithAlpha(0);
			const SlateIndex First = Vertices.Num();

			for (int32 Column = 0; Column < 4; ++Column)
			{
				const FColor VertexColor = Column == 1 || Column == 2 ? Solid : Transparent;

				for (const float Y : { -Extent, Height + Extent })
				{
					const float Shift = Slope > 0.0f ? Slope * (Height - Y) : -Slope * Y;
					Vertices.Add(FSlateVertex::Make<ESlateVertexRounding::Disabled>(Transform, FVector2f(Columns[Column] + Shift, Y), FVector2f::ZeroVector, VertexColor));
				}
			}

			for (SlateIndex Quad = 0; Quad < 3; ++Quad)
			{
				const SlateIndex Start = First + Quad * 2;
				Indexes.Append({ Start, Start + 1, Start + 2, Start + 2, Start + 1, Start + 3 });
			}
		}
	};
}

void SPPSegmentBar::Construct(const FArguments& InArgs)
{
	SetCanTick(false);
}

void SPPSegmentBar::SetState(const FPPSegmentBarState& NewState)
{
	const bool bSizeChanged = State.DesiredSize != NewState.DesiredSize;

	State = NewState;
	Invalidate(bSizeChanged ? EInvalidateWidgetReason::Layout : EInvalidateWidgetReason::Paint);
}

FVector2D SPPSegmentBar::ComputeDesiredSize(float LayoutScaleMultiplier) const
{
	return State.DesiredSize;
}

int32 SPPSegmentBar::OnPaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry, const FSlateRect& MyCullingRect, FSlateWindowElementList& OutDrawElements, int32 LayerId, const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const
{
	const FVector2f Size(AllottedGeometry.GetLocalSize());

	FSlantedQuads Quads;
	Quads.Transform = AllottedGeometry.GetAccumulatedRenderTransform();
	Quads.Height = Size.Y;
	Quads.Slope = FMath::Tan(FMath::DegreesToRadians(State.SlantAngle));
	Quads.Smoothing = 0.5f / FMath::Max(AllottedGeometry.Scale, UE_KINDA_SMALL_NUMBER);

	// The slant is inside of the widget size
	const float Width = Size.X - FMath::Abs(Quads.Slope) * Size.Y;
	const int32 Count = FMath::Max(State.SegmentCount, 1);
	const float SegmentWidth = (Width - State.SegmentGap * (Count - 1)) / Count;

	if (SegmentWidth <= 0.0f || Size.Y <= 0.0f)
	{
		return LayerId;
	}

	const FLinearColor Tint = InWidgetStyle.GetColorAndOpacityTint();
	const FLinearColor BackColor = State.BackColor * Tint;
	const FLinearColor FillColor = State.FillColor * Tint;

	// Separate backs would overlap or leave seams if there is no space between them
	if (State.BackExtent * 2.0f >= State.SegmentGap)
	{
		Quads.Add(0.0f, Width, State.BackExtent, BackColor);
	}
	else
	{
		for (int32 Index = 0; Index < Count; ++Index)
		{
			const float Left = Index * (SegmentWidth + State.SegmentGap);
			Quads.Add(Left, Left + SegmentWidth, State.BackExtent, BackColor);
		}
	}

	for (int32 Index = 0; Index < Count; ++Index)
	{
		const float Filled = FMath::Clamp(State.FilledSegments - Index, 0.0f, 1.0f) * SegmentWidth;
		const float Start = Index * (SegmentWidth + State.SegmentGap);

		if (Filled <= 0.0f)
		{
			break;
		}

		if (State.bFillFromRight)
		{
			Quads.Add(Width - Start - Filled, Width - Start, 0.0f, FillColor);
		}
		else
		{
			Quads.Add(Start, Start + Filled, 0.0f, FillColor);
		}
	}

	FSlateDrawElement::MakeCustomVerts(OutDrawElements, LayerId, FSlateResourceHandle(), Quads.Vertices, Quads.Indexes, nullptr, 0, 0, ShouldBeEnabled(bParentEnabled) ? ESlateDrawEffect::None : ESlateDrawEffect::DisabledEffect);

	return LayerId;
}
