#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Styling/SlateColor.h"
#include "PPHUDConversionLibrary.generated.h"

/** Conversion functions for the view bindings of the HUD */
UCLASS()
class PETPROJECT_API UPPHUDConversionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/** Rounded up, so a living player never has 0 */
	UFUNCTION(BlueprintPure, Category = "HUD")
	static FText HealthToText(float Health);

	/** "/ 100" */
	UFUNCTION(BlueprintPure, Category = "HUD")
	static FText MaxHealthToText(float MaxHealth);

	UFUNCTION(BlueprintPure, Category = "HUD")
	static FText AmmoToText(int32 Ammo);

	/** "/ 30" */
	UFUNCTION(BlueprintPure, Category = "HUD")
	static FText MagazineToText(int32 MagazineSize);

	UFUNCTION(BlueprintPure, Category = "HUD")
	static FText LevelToText(int32 Level);

	/** "320 / 500 XP" */
	UFUNCTION(BlueprintPure, Category = "HUD")
	static FText ExperienceToText(float CurrentXP, float RequiredXP);

	UFUNCTION(BlueprintPure, Category = "HUD")
	static FSlateColor HealthTextColor(bool bIsLowHealth);

	UFUNCTION(BlueprintPure, Category = "HUD")
	static FLinearColor HealthFillColor(bool bIsLowHealth);

	UFUNCTION(BlueprintPure, Category = "HUD")
	static FSlateColor AmmoTextColor(bool bIsLowAmmo);

	UFUNCTION(BlueprintPure, Category = "HUD")
	static ESlateVisibility ShownWhenTrue(bool bIsShown);

	/** For buttons, a widget shown by ShownWhenTrue cannot be clicked */
	UFUNCTION(BlueprintPure, Category = "HUD")
	static ESlateVisibility ClickableWhenTrue(bool bIsShown);
};
