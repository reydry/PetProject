#include "UI/Menu/PPMenuSettings.h"
#include "Engine/World.h"

UPPMenuSettings::UPPMenuSettings()
	: GameLevel(FSoftObjectPath(TEXT("/Game/TopDownRL/Maps/M_RLMainMap.M_RLMainMap")))
	, MainMenuLevel(FSoftObjectPath(TEXT("/Game/Maps/MainMenu.MainMenu")))
{
}
