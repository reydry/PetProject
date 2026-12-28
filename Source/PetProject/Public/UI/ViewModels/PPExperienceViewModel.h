#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "PPExperienceViewModel.generated.h"

/** Level and experience of the player for the HUD, raw values only */
UCLASS(BlueprintType)
class PETPROJECT_API UPPExperienceViewModel : public UMVVMViewModelBase
{
	GENERATED_BODY()

public:
	void SetLevel(int32 NewLevel);
	void SetCurrentXP(float NewCurrentXP);
	void SetRequiredXP(float NewRequiredXP);

	UFUNCTION(BlueprintPure, FieldNotify)
	float GetXPPercent() const;

private:
	UPROPERTY(BlueprintReadOnly, FieldNotify, meta = (AllowPrivateAccess = "true"))
	int32 Level = 0;

	UPROPERTY(BlueprintReadOnly, FieldNotify, meta = (AllowPrivateAccess = "true"))
	float CurrentXP = 0.0f;

	UPROPERTY(BlueprintReadOnly, FieldNotify, meta = (AllowPrivateAccess = "true"))
	float RequiredXP = 0.0f;
};
