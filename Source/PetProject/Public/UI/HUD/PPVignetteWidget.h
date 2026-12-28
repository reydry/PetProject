#pragma once

#include "CoreMinimal.h"
#include "Components/Widget.h"
#include "PPVignetteWidget.generated.h"

class SPPVignette;

/** Colored gradients from the screen edges, drawn without a material */
UCLASS(meta = (DisplayName = "PP Vignette"))
class PETPROJECT_API UPPVignetteWidget : public UWidget
{
	GENERATED_BODY()

public:
	UPPVignetteWidget();

	virtual void SynchronizeProperties() override;
	virtual void ReleaseSlateResources(bool bReleaseChildren) override;

#if WITH_EDITOR
	virtual const FText GetPaletteCategory() override;
#endif

protected:
	virtual TSharedRef<SWidget> RebuildWidget() override;

	/** The opacity is the one at the very edge */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vignette")
	FLinearColor Color;

	/** Distance from the edge to the transparent end of the gradient */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vignette", meta = (ClampMin = 0.0))
	float Width = 210.0f;

private:
	TSharedPtr<SPPVignette> MyVignette;
};
