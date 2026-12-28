#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "PPPauseMenuWidget.generated.h"

class UCommonButtonBase;

/** Pause menu, closes itself by the resume button, the CommonUI back action or the keys that open it */
UCLASS(Abstract)
class PETPROJECT_API UPPPauseMenuWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:
	UPPPauseMenuWidget(const FObjectInitializer& ObjectInitializer);

	virtual TOptional<FUIInputConfig> GetDesiredInputConfig() const override;

protected:
	virtual void NativeOnInitialized() override;
	virtual UWidget* NativeGetDesiredFocusTarget() const override;
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UCommonButtonBase* ResumeButton;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UCommonButtonBase* MainMenuButton;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSoftObjectPtr<UWorld> MainMenuLevel;

	/** The back action already covers Escape and the right face button */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TArray<FKey> CloseKeys;

private:
	void HandleResumeClicked();
	void HandleMainMenuClicked();
};
