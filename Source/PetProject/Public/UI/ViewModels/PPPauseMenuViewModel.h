#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "PPPauseMenuViewModel.generated.h"

/** Pause menu and its exit confirmation. The player controller opens and closes the screens, the menu subsystem changes the level. */
UCLASS(BlueprintType)
class PETPROJECT_API UPPPauseMenuViewModel : public UMVVMViewModelBase
{
	GENERATED_BODY()

public:
	/** Name in the global viewmodel collection */
	static const FName Name;

	UFUNCTION(BlueprintCallable, Category = "Menu")
	void Resume();

	UFUNCTION(BlueprintCallable, Category = "Menu")
	void ExitToMenu();

	UFUNCTION(BlueprintCallable, Category = "Menu")
	void CancelExit();

	UFUNCTION(BlueprintCallable, Category = "Menu")
	void ConfirmExit();

	FSimpleMulticastDelegate OnResumeRequested;
	FSimpleMulticastDelegate OnExitToMenuRequested;
	FSimpleMulticastDelegate OnCancelExitRequested;
	FSimpleMulticastDelegate OnConfirmExitRequested;

	void SetIsBusy(bool bNewIsBusy);

private:
	/** A level is being loaded, commands are ignored */
	UPROPERTY(BlueprintReadOnly, FieldNotify, meta = (AllowPrivateAccess = "true"))
	bool bIsBusy = false;
};
