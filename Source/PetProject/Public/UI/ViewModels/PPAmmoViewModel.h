#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "PPAmmoViewModel.generated.h"

/** Magazine of the player weapon for the HUD, raw values only */
UCLASS(BlueprintType)
class PETPROJECT_API UPPAmmoViewModel : public UMVVMViewModelBase
{
	GENERATED_BODY()

public:
	void SetCurrentAmmo(int32 NewCurrentAmmo);
	void SetMagazineSize(int32 NewMagazineSize);

	UFUNCTION(BlueprintPure, FieldNotify)
	bool IsLowAmmo() const;

	UFUNCTION(BlueprintPure, FieldNotify)
	bool IsMagazineEmpty() const;

private:
	UPROPERTY(BlueprintReadOnly, FieldNotify, meta = (AllowPrivateAccess = "true"))
	int32 CurrentAmmo = 0;

	UPROPERTY(BlueprintReadOnly, FieldNotify, meta = (AllowPrivateAccess = "true"))
	int32 MagazineSize = 0;
};
