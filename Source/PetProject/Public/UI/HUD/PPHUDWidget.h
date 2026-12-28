#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "PPHUDWidget.generated.h"

/** Base of the gameplay HUD. It is not activatable, so it never takes the focus, the input or the back action from the game. */
UCLASS(Abstract)
class PETPROJECT_API UPPHUDWidget : public UCommonUserWidget
{
	GENERATED_BODY()

public:
	UPPHUDWidget(const FObjectInitializer& ObjectInitializer);
};
