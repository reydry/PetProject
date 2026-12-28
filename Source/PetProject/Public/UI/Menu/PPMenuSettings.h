#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "PPMenuSettings.generated.h"

/** Project Settings -> Game -> Menu. Levels set here must also be in the list of maps to cook. */
UCLASS(Config = Game, DefaultConfig, meta = (DisplayName = "Menu"))
class PETPROJECT_API UPPMenuSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	UPPMenuSettings();

	virtual FName GetCategoryName() const override { return TEXT("Game"); }

	/** Opened by the play button */
	UPROPERTY(Config, EditAnywhere, Category = "Levels")
	TSoftObjectPtr<UWorld> GameLevel;

	UPROPERTY(Config, EditAnywhere, Category = "Levels")
	TSoftObjectPtr<UWorld> MainMenuLevel;
};
