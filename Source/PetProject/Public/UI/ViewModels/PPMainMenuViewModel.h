#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "PPMainMenuViewModel.generated.h"

/** Main menu, the commands are executed by the menu subsystem */
UCLASS(BlueprintType)
class PETPROJECT_API UPPMainMenuViewModel : public UMVVMViewModelBase
{
	GENERATED_BODY()

public:
	/** Name in the global viewmodel collection */
	static const FName Name;

	UFUNCTION(BlueprintCallable, Category = "Menu")
	void Play();

	UFUNCTION(BlueprintCallable, Category = "Menu")
	void OpenSettings();

	UFUNCTION(BlueprintCallable, Category = "Menu")
	void Quit();

	FSimpleMulticastDelegate OnPlayRequested;
	FSimpleMulticastDelegate OnOpenSettingsRequested;
	FSimpleMulticastDelegate OnQuitRequested;

	void SetCanQuit(bool bNewCanQuit);
	void SetIsBusy(bool bNewIsBusy);

private:
	/** False on consoles, the system closes games there */
	UPROPERTY(BlueprintReadOnly, FieldNotify, meta = (AllowPrivateAccess = "true"))
	bool bCanQuit = true;

	/** A level is being loaded, commands are ignored */
	UPROPERTY(BlueprintReadOnly, FieldNotify, meta = (AllowPrivateAccess = "true"))
	bool bIsBusy = false;
};
