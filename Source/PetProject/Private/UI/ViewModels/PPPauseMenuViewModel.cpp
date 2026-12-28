#include "UI/ViewModels/PPPauseMenuViewModel.h"

const FName UPPPauseMenuViewModel::Name = TEXT("PauseMenu");

void UPPPauseMenuViewModel::Resume()
{
	if (!bIsBusy)
	{
		OnResumeRequested.Broadcast();
	}
}

void UPPPauseMenuViewModel::ExitToMenu()
{
	if (!bIsBusy)
	{
		OnExitToMenuRequested.Broadcast();
	}
}

void UPPPauseMenuViewModel::CancelExit()
{
	if (!bIsBusy)
	{
		OnCancelExitRequested.Broadcast();
	}
}

void UPPPauseMenuViewModel::ConfirmExit()
{
	if (!bIsBusy)
	{
		OnConfirmExitRequested.Broadcast();
	}
}

void UPPPauseMenuViewModel::SetIsBusy(bool bNewIsBusy)
{
	UE_MVVM_SET_PROPERTY_VALUE(bIsBusy, bNewIsBusy);
}
