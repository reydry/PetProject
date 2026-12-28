#include "UI/ViewModels/PPHealthViewModel.h"
#include "UI/HUD/PPHUDSettings.h"

void UPPHealthViewModel::SetCurrentHealth(float NewCurrentHealth)
{
	if (UE_MVVM_SET_PROPERTY_VALUE(CurrentHealth, NewCurrentHealth))
	{
		UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(GetHealthPercent);
		UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(IsLowHealth);
	}
}

void UPPHealthViewModel::SetMaxHealth(float NewMaxHealth)
{
	if (UE_MVVM_SET_PROPERTY_VALUE(MaxHealth, NewMaxHealth))
	{
		UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(GetHealthPercent);
		UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(IsLowHealth);
	}
}

float UPPHealthViewModel::GetHealthPercent() const
{
	return MaxHealth > 0.0f ? FMath::Clamp(CurrentHealth / MaxHealth, 0.0f, 1.0f) : 0.0f;
}

bool UPPHealthViewModel::IsLowHealth() const
{
	return MaxHealth > 0.0f && GetHealthPercent() <= GetDefault<UPPHUDSettings>()->LowHealthPercent + UE_KINDA_SMALL_NUMBER;
}
