#pragma once

#include "CoreMinimal.h"
#include "Engine/EngineBaseTypes.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "PPMenuSubsystem.generated.h"

class UPPMainMenuViewModel;
class UPPPauseMenuViewModel;

/** Owns the view models of the menus and executes the commands that change the level or close the game */
UCLASS()
class PETPROJECT_API UPPMenuSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	UPPPauseMenuViewModel* GetPauseMenuViewModel() const { return PauseMenuViewModel; }

private:
	void HandlePlay();
	void HandleOpenSettings();
	void HandleQuit();
	void HandleExitToMenu();

	void HandleLevelLoaded(UWorld* World);
	void HandleTravelFailure(UWorld* World, ETravelFailure::Type FailureType, const FString& Error);

	void OpenLevel(const TSoftObjectPtr<UWorld>& Level);
	void SetIsBusy(bool bIsBusy);

	UPROPERTY()
	UPPMainMenuViewModel* MainMenuViewModel = nullptr;

	UPROPERTY()
	UPPPauseMenuViewModel* PauseMenuViewModel = nullptr;
};
