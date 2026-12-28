#include "UI/Menu/PPConfirmExitWidget.h"
#include "UI/Menu/PPMenuButton.h"
#include "UI/ViewModels/PPPauseMenuViewModel.h"
#include "UI/ViewModels/PPViewModelCollection.h"

UPPConfirmExitWidget::UPPConfirmExitWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	bIsBackHandler = true;
}

void UPPConfirmExitWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (UPPPauseMenuViewModel* ViewModel = PPViewModelCollection::Find<UPPPauseMenuViewModel>(*this, UPPPauseMenuViewModel::Name))
	{
		CancelButton->OnClicked().AddUObject(ViewModel, &UPPPauseMenuViewModel::CancelExit);
		ConfirmButton->OnClicked().AddUObject(ViewModel, &UPPPauseMenuViewModel::ConfirmExit);
	}
}

bool UPPConfirmExitWidget::NativeOnHandleBackAction()
{
	if (UPPPauseMenuViewModel* ViewModel = PPViewModelCollection::Find<UPPPauseMenuViewModel>(*this, UPPPauseMenuViewModel::Name))
	{
		ViewModel->CancelExit();
	}

	return true;
}
