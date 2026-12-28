#pragma once

#include "CoreMinimal.h"
#include "Components/Widget.h"
#include "PPSegmentBar.generated.h"

class SPPSegmentBar;

UENUM(BlueprintType)
enum class EPPSegmentBarMode : uint8
{
	/** Percent is spread over SegmentCount segments, the last one is filled partially */
	Fraction,

	/** One segment is one item, FilledCount of SegmentCount are filled */
	Pieces
};

/** Slanted bar made of segments, used for health and ammo */
UCLASS(meta = (DisplayName = "PP Segment Bar"))
class PETPROJECT_API UPPSegmentBar : public UWidget
{
	GENERATED_BODY()

public:
	UPPSegmentBar();

	float GetPercent() const { return Percent; }
	void SetPercent(float NewPercent);

	int32 GetSegmentCount() const { return SegmentCount; }
	void SetSegmentCount(int32 NewSegmentCount);

	int32 GetFilledCount() const { return FilledCount; }
	void SetFilledCount(int32 NewFilledCount);

	FLinearColor GetFillColor() const { return FillColor; }
	void SetFillColor(FLinearColor NewFillColor);

	virtual void SynchronizeProperties() override;
	virtual void ReleaseSlateResources(bool bReleaseChildren) override;

#if WITH_EDITOR
	virtual const FText GetPaletteCategory() override;
#endif

protected:
	virtual TSharedRef<SWidget> RebuildWidget() override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Segment Bar")
	EPPSegmentBarMode Mode = EPPSegmentBarMode::Fraction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Getter, Setter, Category = "Segment Bar", meta = (ClampMin = 0.0, ClampMax = 1.0, EditCondition = "Mode == EPPSegmentBarMode::Fraction"))
	float Percent = 0.78f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Getter, Setter, Category = "Segment Bar", meta = (ClampMin = 0))
	int32 SegmentCount = 10;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Getter, Setter, Category = "Segment Bar", meta = (ClampMin = 0, EditCondition = "Mode == EPPSegmentBarMode::Pieces"))
	int32 FilledCount = 0;

	/** With more items than this the bar is solid */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Segment Bar", meta = (ClampMin = 1, EditCondition = "Mode == EPPSegmentBarMode::Pieces"))
	int32 MaxSegments = 40;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Getter, Setter, Category = "Segment Bar")
	FLinearColor FillColor;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Segment Bar")
	FLinearColor BackColor;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Segment Bar")
	bool bFillFromRight = false;

	/** Degrees. Positive: the top is shifted to the right, negative: to the left */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Segment Bar", meta = (ClampMin = -60.0, ClampMax = 60.0))
	float SlantAngle = 18.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Segment Bar", meta = (ClampMin = 0.0))
	float SegmentGap = 6.0f;

	/** How far the back goes beyond a segment */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Segment Bar", meta = (ClampMin = 0.0))
	float BackExtent = 3.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Segment Bar")
	FVector2D BarSize = FVector2D(495.0, 30.0);

private:
	void UpdateSlate();

	TSharedPtr<SPPSegmentBar> MySegmentBar;
};
