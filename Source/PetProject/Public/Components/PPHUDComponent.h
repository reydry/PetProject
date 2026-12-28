#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PPHUDComponent.generated.h"

class UAbilitySystemComponent;
class UPPAmmoViewModel;
class UPPExperienceViewModel;
class UPPHUDViewModel;
class UPPHealthViewModel;
struct FGameplayAttribute;
struct FOnAttributeChangeData;

/** Lives on the player controller. Writes the player attributes to the HUD view models, widgets take them from the global viewmodel collection by the names below. */
UCLASS(ClassGroup = (Custom))
class PETPROJECT_API UPPHUDComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	static const FName HealthViewModelName;
	static const FName AmmoViewModelName;
	static const FName ExperienceViewModelName;
	static const FName HUDViewModelName;

	UPPHUDComponent();

	/** Writes the current gameplay values to the view models */
	void RefreshViewModels();

	void SetHUDVisible(bool bIsVisible);

	UPPHealthViewModel* GetHealthViewModel() const { return HealthViewModel; }
	UPPAmmoViewModel* GetAmmoViewModel() const { return AmmoViewModel; }
	UPPExperienceViewModel* GetExperienceViewModel() const { return ExperienceViewModel; }

protected:
	virtual void InitializeComponent() override;
	virtual void UninitializeComponent() override;
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	UFUNCTION()
	void HandlePossessedPawnChanged(APawn* OldPawn, APawn* NewPawn);

	void HandleAttributeChanged(const FOnAttributeChangeData& Data);

	void BindToAbilitySystem(UAbilitySystemComponent* NewAbilitySystem);
	void WriteAttribute(const FGameplayAttribute& Attribute, float Value);

	UPROPERTY()
	UPPHealthViewModel* HealthViewModel = nullptr;

	UPROPERTY()
	UPPAmmoViewModel* AmmoViewModel = nullptr;

	UPROPERTY()
	UPPExperienceViewModel* ExperienceViewModel = nullptr;

	UPROPERTY()
	UPPHUDViewModel* HUDViewModel = nullptr;

	UPROPERTY()
	UAbilitySystemComponent* AbilitySystem = nullptr;
};
