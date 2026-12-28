#include "UI/ViewModels/PPHUDViewModel.h"

void UPPHUDViewModel::SetIsVisible(bool bNewIsVisible)
{
	UE_MVVM_SET_PROPERTY_VALUE(bIsVisible, bNewIsVisible);
}
