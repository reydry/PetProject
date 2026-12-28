#include "UI/ViewModels/PPAmmoViewModel.h"
#include "UI/HUD/PPHUDSettings.h"

void UPPAmmoViewModel::SetCurrentAmmo(int32 NewCurrentAmmo)
{
	if (UE_MVVM_SET_PROPERTY_VALUE(CurrentAmmo, NewCurrentAmmo))
	{
		UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(IsLowAmmo);
		UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(IsMagazineEmpty);
	}
}

void UPPAmmoViewModel::SetMagazineSize(int32 NewMagazineSize)
{
	if (UE_MVVM_SET_PROPERTY_VALUE(MagazineSize, NewMagazineSize))
	{
		UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(IsLowAmmo);
		UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(IsMagazineEmpty);
	}
}

bool UPPAmmoViewModel::IsLowAmmo() const
{
	return MagazineSize > 0 && CurrentAmmo <= MagazineSize * GetDefault<UPPHUDSettings>()->LowAmmoPercent + UE_KINDA_SMALL_NUMBER;
}

bool UPPAmmoViewModel::IsMagazineEmpty() const
{
	return MagazineSize > 0 && CurrentAmmo <= 0;
}
