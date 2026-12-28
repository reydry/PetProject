#include "UI/HUD/PPSegmentBar.h"
#include "UI/HUD/PPHUDColors.h"
#include "UI/HUD/SPPSegmentBar.h"

UPPSegmentBar::UPPSegmentBar()
	: FillColor(PPHUDColors::TextMain())
	, BackColor(PPHUDColors::Back())
{
	SetVisibilityInternal(ESlateVisibility::HitTestInvisible);
}

void UPPSegmentBar::SetPercent(float NewPercent)
{
	if (Percent != NewPercent)
	{
		Percent = NewPercent;
		UpdateSlate();
	}
}

void UPPSegmentBar::SetSegmentCount(int32 NewSegmentCount)
{
	if (SegmentCount != NewSegmentCount)
	{
		SegmentCount = NewSegmentCount;
		UpdateSlate();
	}
}

void UPPSegmentBar::SetFilledCount(int32 NewFilledCount)
{
	if (FilledCount != NewFilledCount)
	{
		FilledCount = NewFilledCount;
		UpdateSlate();
	}
}

void UPPSegmentBar::SetFillColor(FLinearColor NewFillColor)
{
	if (FillColor != NewFillColor)
	{
		FillColor = NewFillColor;
		UpdateSlate();
	}
}

void UPPSegmentBar::UpdateSlate()
{
	if (!MySegmentBar.IsValid())
	{
		return;
	}

	FPPSegmentBarState State;
	State.SegmentGap = SegmentGap;
	State.BackExtent = BackExtent;
	State.SlantAngle = SlantAngle;
	State.bFillFromRight = bFillFromRight;
	State.FillColor = FillColor;
	State.BackColor = BackColor;
	State.DesiredSize = BarSize;

	const bool bIsSolid = SegmentCount <= 0 || (Mode == EPPSegmentBarMode::Pieces && SegmentCount > MaxSegments);
	State.SegmentCount = bIsSolid ? 1 : SegmentCount;

	float Fraction = Percent;

	if (Mode == EPPSegmentBarMode::Pieces)
	{
		Fraction = SegmentCount > 0 ? static_cast<float>(FilledCount) / SegmentCount : 0.0f;
	}

	State.FilledSegments = FMath::Clamp(Fraction, 0.0f, 1.0f) * State.SegmentCount;

	// Whole items must not get a partially filled segment because of the division
	if (Mode == EPPSegmentBarMode::Pieces && !bIsSolid)
	{
		State.FilledSegments = FMath::RoundToFloat(State.FilledSegments);
	}

	MySegmentBar->SetState(State);
}

TSharedRef<SWidget> UPPSegmentBar::RebuildWidget()
{
	MySegmentBar = SNew(SPPSegmentBar);
	return MySegmentBar.ToSharedRef();
}

void UPPSegmentBar::SynchronizeProperties()
{
	Super::SynchronizeProperties();
	UpdateSlate();
}

void UPPSegmentBar::ReleaseSlateResources(bool bReleaseChildren)
{
	Super::ReleaseSlateResources(bReleaseChildren);
	MySegmentBar.Reset();
}

#if WITH_EDITOR
const FText UPPSegmentBar::GetPaletteCategory()
{
	return NSLOCTEXT("PPHUD", "PaletteCategory", "PetProject");
}
#endif
