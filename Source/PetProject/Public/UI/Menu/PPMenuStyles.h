#pragma once

#include "CoreMinimal.h"
#include "CommonButtonBase.h"
#include "UI/HUD/PPHUDTextStyles.h"
#include "PPMenuStyles.generated.h"

/** Name of the game, up to two lines */
UCLASS()
class PETPROJECT_API UPPMenuTextStyle_GameTitle : public UPPHUDTextStyle
{
	GENERATED_BODY()

public:
	UPPMenuTextStyle_GameTitle();
};

/** "Pause" */
UCLASS()
class PETPROJECT_API UPPMenuTextStyle_ScreenTitle : public UPPHUDTextStyle
{
	GENERATED_BODY()

public:
	UPPMenuTextStyle_ScreenTitle();
};

/** Text of the exit confirmation */
UCLASS()
class PETPROJECT_API UPPMenuTextStyle_Message : public UPPHUDTextStyle
{
	GENERATED_BODY()

public:
	UPPMenuTextStyle_Message();
};

/** Usual menu button */
UCLASS()
class PETPROJECT_API UPPMenuTextStyle_Button : public UPPHUDTextStyle
{
	GENERATED_BODY()

public:
	UPPMenuTextStyle_Button();
};

/** Highlighted menu button */
UCLASS()
class PETPROJECT_API UPPMenuTextStyle_ButtonHighlighted : public UPPHUDTextStyle
{
	GENERATED_BODY()

public:
	UPPMenuTextStyle_ButtonHighlighted();
};

/** Key in an input hint */
UCLASS()
class PETPROJECT_API UPPMenuTextStyle_Key : public UPPHUDTextStyle
{
	GENERATED_BODY()

public:
	UPPMenuTextStyle_Key();
};

/** Text of an input hint */
UCLASS()
class PETPROJECT_API UPPMenuTextStyle_Hint : public UPPHUDTextStyle
{
	GENERATED_BODY()

public:
	UPPMenuTextStyle_Hint();
};

/** Draws nothing, the look of a menu button is made of its own widgets */
UCLASS()
class PETPROJECT_API UPPMenuButtonStyle : public UCommonButtonStyle
{
	GENERATED_BODY()

public:
	UPPMenuButtonStyle();
};
