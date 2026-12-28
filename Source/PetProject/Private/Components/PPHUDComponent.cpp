#include "Components/PPHUDComponent.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "Attributes/PPRogueSet.h"
#include "Attributes/PPWeaponSet.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerState.h"
#include "HAL/IConsoleManager.h"
#include "UI/ViewModels/PPAmmoViewModel.h"
#include "UI/ViewModels/PPExperienceViewModel.h"
#include "UI/ViewModels/PPHUDViewModel.h"
#include "UI/ViewModels/PPHealthViewModel.h"
#include "UI/ViewModels/PPViewModelCollection.h"

namespace
{
	TArray<FGameplayAttribute> GetShownAttributes()
	{
		return {
			UPPRogueSet::GetHealthAttribute(),
			UPPRogueSet::GetMaxHealthAttribute(),
			UPPRogueSet::GetLevelAttribute(),
			UPPRogueSet::GetXperienceAttribute(),
			UPPRogueSet::GetMaxXperienceAttribute(),
			UPPWeaponSet::GetPrimaryAmmoAttribute(),
			UPPWeaponSet::GetMaxPrimaryAmmoAttribute()
		};
	}
}

const FName UPPHUDComponent::HealthViewModelName = TEXT("Health");
const FName UPPHUDComponent::AmmoViewModelName = TEXT("Ammo");
const FName UPPHUDComponent::ExperienceViewModelName = TEXT("Experience");
const FName UPPHUDComponent::HUDViewModelName = TEXT("HUD");

UPPHUDComponent::UPPHUDComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	bWantsInitializeComponent = true;
}

void UPPHUDComponent::InitializeComponent()
{
	Super::InitializeComponent();

	HealthViewModel = NewObject<UPPHealthViewModel>(this);
	AmmoViewModel = NewObject<UPPAmmoViewModel>(this);
	ExperienceViewModel = NewObject<UPPExperienceViewModel>(this);
	HUDViewModel = NewObject<UPPHUDViewModel>(this);

	// The HUD can be created before BeginPlay of the controller, so the view models have to be there already
	PPViewModelCollection::Add(*this, HealthViewModelName, HealthViewModel);
	PPViewModelCollection::Add(*this, AmmoViewModelName, AmmoViewModel);
	PPViewModelCollection::Add(*this, ExperienceViewModelName, ExperienceViewModel);
	PPViewModelCollection::Add(*this, HUDViewModelName, HUDViewModel);
}

void UPPHUDComponent::UninitializeComponent()
{
	PPViewModelCollection::Remove(*this, HealthViewModel);
	PPViewModelCollection::Remove(*this, AmmoViewModel);
	PPViewModelCollection::Remove(*this, ExperienceViewModel);
	PPViewModelCollection::Remove(*this, HUDViewModel);

	Super::UninitializeComponent();
}

void UPPHUDComponent::SetHUDVisible(bool bIsVisible)
{
	HUDViewModel->SetIsVisible(bIsVisible);
}

void UPPHUDComponent::BeginPlay()
{
	Super::BeginPlay();

	APlayerController* Controller = GetOwner<APlayerController>();

	if (IsValid(Controller))
	{
		Controller->OnPossessedPawnChanged.AddDynamic(this, &ThisClass::HandlePossessedPawnChanged);
		HandlePossessedPawnChanged(nullptr, Controller->GetPawn());
	}
}

void UPPHUDComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (APlayerController* Controller = GetOwner<APlayerController>())
	{
		Controller->OnPossessedPawnChanged.RemoveDynamic(this, &ThisClass::HandlePossessedPawnChanged);
	}

	BindToAbilitySystem(nullptr);

	Super::EndPlay(EndPlayReason);
}

void UPPHUDComponent::HandlePossessedPawnChanged(APawn* OldPawn, APawn* NewPawn)
{
	// The attributes live on the player state, so they are there even without a pawn
	const APlayerController* Controller = GetOwner<APlayerController>();

	BindToAbilitySystem(UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(Controller->PlayerState));
	RefreshViewModels();
}

void UPPHUDComponent::BindToAbilitySystem(UAbilitySystemComponent* NewAbilitySystem)
{
	if (AbilitySystem == NewAbilitySystem)
	{
		return;
	}

	for (const FGameplayAttribute& Attribute : GetShownAttributes())
	{
		if (IsValid(AbilitySystem))
		{
			AbilitySystem->GetGameplayAttributeValueChangeDelegate(Attribute).RemoveAll(this);
		}

		if (IsValid(NewAbilitySystem))
		{
			NewAbilitySystem->GetGameplayAttributeValueChangeDelegate(Attribute).AddUObject(this, &ThisClass::HandleAttributeChanged);
		}
	}

	AbilitySystem = NewAbilitySystem;
}

void UPPHUDComponent::HandleAttributeChanged(const FOnAttributeChangeData& Data)
{
	WriteAttribute(Data.Attribute, Data.NewValue);
}

void UPPHUDComponent::RefreshViewModels()
{
	if (!IsValid(AbilitySystem))
	{
		return;
	}

	for (const FGameplayAttribute& Attribute : GetShownAttributes())
	{
		WriteAttribute(Attribute, AbilitySystem->GetNumericAttribute(Attribute));
	}
}

void UPPHUDComponent::WriteAttribute(const FGameplayAttribute& Attribute, float Value)
{
	if (Attribute == UPPRogueSet::GetHealthAttribute())
	{
		HealthViewModel->SetCurrentHealth(Value);
	}
	else if (Attribute == UPPRogueSet::GetMaxHealthAttribute())
	{
		HealthViewModel->SetMaxHealth(Value);
	}
	else if (Attribute == UPPRogueSet::GetLevelAttribute())
	{
		ExperienceViewModel->SetLevel(FMath::RoundToInt(Value));
	}
	else if (Attribute == UPPRogueSet::GetXperienceAttribute())
	{
		ExperienceViewModel->SetCurrentXP(Value);
	}
	else if (Attribute == UPPRogueSet::GetMaxXperienceAttribute())
	{
		ExperienceViewModel->SetRequiredXP(Value);
	}
	else if (Attribute == UPPWeaponSet::GetPrimaryAmmoAttribute())
	{
		AmmoViewModel->SetCurrentAmmo(FMath::RoundToInt(Value));
	}
	else if (Attribute == UPPWeaponSet::GetMaxPrimaryAmmoAttribute())
	{
		AmmoViewModel->SetMagazineSize(FMath::RoundToInt(Value));
	}
}

#if !UE_BUILD_SHIPPING
namespace
{
	void TestHUD(const TArray<FString>& Args, UWorld* World)
	{
		const APlayerController* Controller = IsValid(World) ? World->GetFirstPlayerController() : nullptr;
		UPPHUDComponent* HUDComponent = IsValid(Controller) ? Controller->FindComponentByClass<UPPHUDComponent>() : nullptr;

		if (!IsValid(HUDComponent))
		{
			return;
		}

		// Without arguments the real values come back
		HUDComponent->RefreshViewModels();

		auto Write = [&Args](int32 Index, TFunctionRef<void(float)> Setter)
		{
			if (Args.IsValidIndex(Index))
			{
				Setter(FCString::Atof(*Args[Index]));
			}
		};

		Write(0, [HUDComponent](float Value) { HUDComponent->GetHealthViewModel()->SetCurrentHealth(Value); });
		Write(1, [HUDComponent](float Value) { HUDComponent->GetAmmoViewModel()->SetCurrentAmmo(FMath::RoundToInt(Value)); });
		Write(2, [HUDComponent](float Value) { HUDComponent->GetAmmoViewModel()->SetMagazineSize(FMath::RoundToInt(Value)); });
		Write(3, [HUDComponent](float Value) { HUDComponent->GetExperienceViewModel()->SetCurrentXP(Value); });
		Write(4, [HUDComponent](float Value) { HUDComponent->GetHealthViewModel()->SetMaxHealth(Value); });
		Write(5, [HUDComponent](float Value) { HUDComponent->GetExperienceViewModel()->SetRequiredXP(Value); });
	}

	FAutoConsoleCommandWithWorldAndArgs HUDTestCommand(
		TEXT("HUD.Test"),
		TEXT("HUD.Test <HP> <Ammo> <Mag> <XP> [MaxHP] [RequiredXP]. Writes the values to the HUD view models, without arguments brings the real ones back."),
		FConsoleCommandWithWorldAndArgsDelegate::CreateStatic(&TestHUD));
}
#endif
