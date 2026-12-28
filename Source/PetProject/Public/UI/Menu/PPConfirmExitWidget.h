#pragma once

#include "CoreMinimal.h"
#include "UI/Menu/PPMenuScreenWidget.h"
#include "PPConfirmExitWidget.generated.h"

/** Asks before the run is lost. The back action cancels the exit. */
UCLASS(Abstract)
class PETPROJECT_API UPPConfirmExitWidget : public UPPMenuScreenWidget
{
	GENERATED_BODY()

public:
	UPPConfirmExitWidget(const FObjectInitializer& ObjectInitializer);

protected:
	virtual void NativeOnInitialized() override;
	virtual bool NativeOnHandleBackAction() override;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UPPMenuButton* CancelButton;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UPPMenuButton* ConfirmButton;
};
