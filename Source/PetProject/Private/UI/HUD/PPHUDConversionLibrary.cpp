#include "UI/HUD/PPHUDConversionLibrary.h"
#include "Components/SlateWrapperTypes.h"
#include "UI/HUD/PPHUDColors.h"

#define LOCTEXT_NAMESPACE "PPHUD"

FText UPPHUDConversionLibrary::HealthToText(float Health)
{
	return FText::AsNumber(FMath::CeilToInt(Health));
}

FText UPPHUDConversionLibrary::MaxHealthToText(float MaxHealth)
{
	return FText::Format(LOCTEXT("Maximum", "/ {0}"), FMath::CeilToInt(MaxHealth));
}

FText UPPHUDConversionLibrary::AmmoToText(int32 Ammo)
{
	return FText::AsNumber(Ammo);
}

FText UPPHUDConversionLibrary::MagazineToText(int32 MagazineSize)
{
	return FText::Format(LOCTEXT("Maximum", "/ {0}"), MagazineSize);
}

FText UPPHUDConversionLibrary::LevelToText(int32 Level)
{
	return FText::Format(LOCTEXT("Level", "Уровень {0}"), Level);
}

FText UPPHUDConversionLibrary::ExperienceToText(float CurrentXP, float RequiredXP)
{
	return FText::Format(LOCTEXT("Experience", "{0} / {1} XP"), FMath::FloorToInt(CurrentXP), FMath::CeilToInt(RequiredXP));
}

FSlateColor UPPHUDConversionLibrary::HealthTextColor(bool bIsLowHealth)
{
	return bIsLowHealth ? PPHUDColors::HpLowText() : PPHUDColors::TextMain();
}

FLinearColor UPPHUDConversionLibrary::HealthFillColor(bool bIsLowHealth)
{
	return bIsLowHealth ? PPHUDColors::HpLowFill() : PPHUDColors::TextMain();
}

FSlateColor UPPHUDConversionLibrary::AmmoTextColor(bool bIsLowAmmo)
{
	return bIsLowAmmo ? PPHUDColors::Ammo() : PPHUDColors::TextMain();
}

ESlateVisibility UPPHUDConversionLibrary::ShownWhenTrue(bool bIsShown)
{
	return bIsShown ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed;
}

ESlateVisibility UPPHUDConversionLibrary::ClickableWhenTrue(bool bIsShown)
{
	return bIsShown ? ESlateVisibility::Visible : ESlateVisibility::Collapsed;
}

#undef LOCTEXT_NAMESPACE
