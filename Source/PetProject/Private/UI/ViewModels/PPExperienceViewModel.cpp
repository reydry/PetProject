#include "UI/ViewModels/PPExperienceViewModel.h"

void UPPExperienceViewModel::SetLevel(int32 NewLevel)
{
	UE_MVVM_SET_PROPERTY_VALUE(Level, NewLevel);
}

void UPPExperienceViewModel::SetCurrentXP(float NewCurrentXP)
{
	if (UE_MVVM_SET_PROPERTY_VALUE(CurrentXP, NewCurrentXP))
	{
		UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(GetXPPercent);
	}
}

void UPPExperienceViewModel::SetRequiredXP(float NewRequiredXP)
{
	if (UE_MVVM_SET_PROPERTY_VALUE(RequiredXP, NewRequiredXP))
	{
		UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(GetXPPercent);
	}
}

float UPPExperienceViewModel::GetXPPercent() const
{
	return RequiredXP > 0.0f ? FMath::Clamp(CurrentXP / RequiredXP, 0.0f, 1.0f) : 0.0f;
}
