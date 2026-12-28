#include "UI/Menu/PPMenuSubsystem.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "MVVMGameSubsystem.h"
#include "UI/Menu/PPMenuSettings.h"
#include "UI/ViewModels/PPMainMenuViewModel.h"
#include "UI/ViewModels/PPPauseMenuViewModel.h"
#include "UI/ViewModels/PPViewModelCollection.h"

DEFINE_LOG_CATEGORY_STATIC(LogPPMenu, Log, All);

void UPPMenuSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	Collection.InitializeDependency<UMVVMGameSubsystem>();

	MainMenuViewModel = NewObject<UPPMainMenuViewModel>(this);
	MainMenuViewModel->SetCanQuit(PLATFORM_DESKTOP || PLATFORM_ANDROID);
	MainMenuViewModel->OnPlayRequested.AddUObject(this, &ThisClass::HandlePlay);
	MainMenuViewModel->OnOpenSettingsRequested.AddUObject(this, &ThisClass::HandleOpenSettings);
	MainMenuViewModel->OnQuitRequested.AddUObject(this, &ThisClass::HandleQuit);

	PauseMenuViewModel = NewObject<UPPPauseMenuViewModel>(this);
	PauseMenuViewModel->OnConfirmExitRequested.AddUObject(this, &ThisClass::HandleExitToMenu);

	PPViewModelCollection::Add(*GetGameInstance(), UPPMainMenuViewModel::Name, MainMenuViewModel);
	PPViewModelCollection::Add(*GetGameInstance(), UPPPauseMenuViewModel::Name, PauseMenuViewModel);

	FCoreUObjectDelegates::PostLoadMapWithWorld.AddUObject(this, &ThisClass::HandleLevelLoaded);
	GEngine->OnTravelFailure().AddUObject(this, &ThisClass::HandleTravelFailure);
}

void UPPMenuSubsystem::Deinitialize()
{
	FCoreUObjectDelegates::PostLoadMapWithWorld.RemoveAll(this);

	if (GEngine)
	{
		GEngine->OnTravelFailure().RemoveAll(this);
	}

	Super::Deinitialize();
}

void UPPMenuSubsystem::HandlePlay()
{
	OpenLevel(GetDefault<UPPMenuSettings>()->GameLevel);
}

void UPPMenuSubsystem::HandleOpenSettings()
{
	// There is no finished settings screen yet
	UE_LOG(LogPPMenu, Log, TEXT("The settings screen is requested"));
}

void UPPMenuSubsystem::HandleQuit()
{
	UKismetSystemLibrary::QuitGame(this, GetGameInstance()->GetFirstLocalPlayerController(), EQuitPreference::Quit, false);
}

void UPPMenuSubsystem::HandleExitToMenu()
{
	UGameplayStatics::SetGamePaused(this, false);
	OpenLevel(GetDefault<UPPMenuSettings>()->MainMenuLevel);
}

void UPPMenuSubsystem::OpenLevel(const TSoftObjectPtr<UWorld>& Level)
{
	if (Level.IsNull())
	{
		UE_LOG(LogPPMenu, Warning, TEXT("The level is not set in Project Settings -> Game -> Menu"));
		return;
	}

	// Commands are ignored until the level is loaded
	SetIsBusy(true);
	UGameplayStatics::OpenLevelBySoftObjectPtr(this, Level);
}

void UPPMenuSubsystem::HandleLevelLoaded(UWorld* World)
{
	SetIsBusy(false);
}

void UPPMenuSubsystem::HandleTravelFailure(UWorld* World, ETravelFailure::Type FailureType, const FString& Error)
{
	SetIsBusy(false);
}

void UPPMenuSubsystem::SetIsBusy(bool bIsBusy)
{
	MainMenuViewModel->SetIsBusy(bIsBusy);
	PauseMenuViewModel->SetIsBusy(bIsBusy);
}
