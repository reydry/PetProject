#include "UI/Menu/PPMainMenuWidget.h"
#include "UI/Menu/PPMenuButton.h"
#include "UI/ViewModels/PPMainMenuViewModel.h"
#include "UI/ViewModels/PPViewModelCollection.h"

void UPPMainMenuWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (UPPMainMenuViewModel* ViewModel = PPViewModelCollection::Find<UPPMainMenuViewModel>(*this, UPPMainMenuViewModel::Name))
	{
		PlayButton->OnClicked().AddUObject(ViewModel, &UPPMainMenuViewModel::Play);
		SettingsButton->OnClicked().AddUObject(ViewModel, &UPPMainMenuViewModel::OpenSettings);
		QuitButton->OnClicked().AddUObject(ViewModel, &UPPMainMenuViewModel::Quit);
	}
}
