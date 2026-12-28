#pragma once

#include "CoreMinimal.h"
#include "CommonTextBlock.h"
#include "PPHUDTextStyles.generated.h"

/** Text styles of the HUD. The fonts are expected in /Game/UI/Fonts, the engine font is used until they are imported. */
UCLASS(Abstract)
class PETPROJECT_API UPPHUDTextStyle : public UCommonTextStyle
{
	GENERATED_BODY()

protected:
	void Setup(const TCHAR* Weight, float Size, const FLinearColor& TextColor, bool bShadow = true);
};

/** Big numbers of health and ammo */
UCLASS()
class PETPROJECT_API UPPHUDTextStyle_Number : public UPPHUDTextStyle
{
	GENERATED_BODY()

public:
	UPPHUDTextStyle_Number();
};

/** "/ 100" and "/ 30" */
UCLASS()
class PETPROJECT_API UPPHUDTextStyle_Maximum : public UPPHUDTextStyle
{
	GENERATED_BODY()

public:
	UPPHUDTextStyle_Maximum();
};

/** "HP" */
UCLASS()
class PETPROJECT_API UPPHUDTextStyle_Label : public UPPHUDTextStyle
{
	GENERATED_BODY()

public:
	UPPHUDTextStyle_Label();
};

/** "Level 7" */
UCLASS()
class PETPROJECT_API UPPHUDTextStyle_Level : public UPPHUDTextStyle
{
	GENERATED_BODY()

public:
	UPPHUDTextStyle_Level();
};

/** "320 / 500 XP" */
UCLASS()
class PETPROJECT_API UPPHUDTextStyle_Experience : public UPPHUDTextStyle
{
	GENERATED_BODY()

public:
	UPPHUDTextStyle_Experience();
};

/** Text of the reload badge, it is not over the scene and has no shadow */
UCLASS()
class PETPROJECT_API UPPHUDTextStyle_Badge : public UPPHUDTextStyle
{
	GENERATED_BODY()

public:
	UPPHUDTextStyle_Badge();
};
