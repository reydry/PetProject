#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "PPHUDViewModel.generated.h"

/** State of the whole HUD */
UCLASS(BlueprintType)
class PETPROJECT_API UPPHUDViewModel : public UMVVMViewModelBase
{
	GENERATED_BODY()

public:
	void SetIsVisible(bool bNewIsVisible);

private:
	/** False while the pause menu is open */
	UPROPERTY(BlueprintReadOnly, FieldNotify, meta = (AllowPrivateAccess = "true"))
	bool bIsVisible = true;
};
