#pragma once

#include "CoreMinimal.h"
#include "UI/Menu/PPMenuScreenWidget.h"
#include "PPPauseMenuWidget.generated.h"

class UCommonButtonBase;
class UPPPauseMenuViewModel;

/** Pause menu, the buttons, the CommonUI back action and the keys that open it call the commands of the view model */
UCLASS(Abstract)
class PETPROJECT_API UPPPauseMenuWidget : public UPPMenuScreenWidget
{
	GENERATED_BODY()

public:
	UPPPauseMenuWidget(const FObjectInitializer& ObjectInitializer);

protected:
	virtual void NativeOnInitialized() override;
	virtual UWidget* NativeGetDesiredFocusTarget() const override;
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;
	virtual bool NativeOnHandleBackAction() override;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UCommonButtonBase* ResumeButton;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UCommonButtonBase* MainMenuButton;

	/** The back action already covers Escape and the right face button */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TArray<FKey> CloseKeys;

private:
	void Resume();

	UPROPERTY()
	UPPPauseMenuViewModel* ViewModel = nullptr;
};
