#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "PPHealthViewModel.generated.h"

/** Health of the player for the HUD, raw values only */
UCLASS(BlueprintType)
class PETPROJECT_API UPPHealthViewModel : public UMVVMViewModelBase
{
	GENERATED_BODY()

public:
	void SetCurrentHealth(float NewCurrentHealth);
	void SetMaxHealth(float NewMaxHealth);

	UFUNCTION(BlueprintPure, FieldNotify)
	float GetHealthPercent() const;

	UFUNCTION(BlueprintPure, FieldNotify)
	bool IsLowHealth() const;

private:
	UPROPERTY(BlueprintReadOnly, FieldNotify, meta = (AllowPrivateAccess = "true"))
	float CurrentHealth = 0.0f;

	UPROPERTY(BlueprintReadOnly, FieldNotify, meta = (AllowPrivateAccess = "true"))
	float MaxHealth = 0.0f;
};
