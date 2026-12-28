#pragma once

#include "CoreMinimal.h"
#include "UI/Menu/PPMenuScreenWidget.h"
#include "PPMainMenuWidget.generated.h"

class UPPMainMenuViewModel;

/** Main menu, the buttons call the commands of the view model */
UCLASS(Abstract)
class PETPROJECT_API UPPMainMenuWidget : public UPPMenuScreenWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeOnInitialized() override;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UPPMenuButton* PlayButton;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UPPMenuButton* SettingsButton;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	UPPMenuButton* QuitButton;
};
