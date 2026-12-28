#include "UI/ViewModels/PPMainMenuViewModel.h"

const FName UPPMainMenuViewModel::Name = TEXT("MainMenu");

void UPPMainMenuViewModel::Play()
{
	if (!bIsBusy)
	{
		OnPlayRequested.Broadcast();
	}
}

void UPPMainMenuViewModel::OpenSettings()
{
	if (!bIsBusy)
	{
		OnOpenSettingsRequested.Broadcast();
	}
}

void UPPMainMenuViewModel::Quit()
{
	if (!bIsBusy)
	{
		OnQuitRequested.Broadcast();
	}
}

void UPPMainMenuViewModel::SetCanQuit(bool bNewCanQuit)
{
	UE_MVVM_SET_PROPERTY_VALUE(bCanQuit, bNewCanQuit);
}

void UPPMainMenuViewModel::SetIsBusy(bool bNewIsBusy)
{
	UE_MVVM_SET_PROPERTY_VALUE(bIsBusy, bNewIsBusy);
}
