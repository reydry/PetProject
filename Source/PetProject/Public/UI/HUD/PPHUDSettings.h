#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "PPHUDSettings.generated.h"

/** Project Settings -> Game -> HUD, read by the HUD view models */
UCLASS(Config = Game, DefaultConfig, meta = (DisplayName = "HUD"))
class PETPROJECT_API UPPHUDSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	virtual FName GetCategoryName() const override { return TEXT("Game"); }

	/** Health is low when it is not greater than this part of the maximum */
	UPROPERTY(Config, EditAnywhere, Category = "Thresholds", meta = (ClampMin = 0.0, ClampMax = 1.0))
	float LowHealthPercent = 0.25f;

	/** Ammo is low when it is not greater than this part of the magazine */
	UPROPERTY(Config, EditAnywhere, Category = "Thresholds", meta = (ClampMin = 0.0, ClampMax = 1.0))
	float LowAmmoPercent = 0.2f;
};
