#include "UI/ViewModels/PPViewModelCollection.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "MVVMGameSubsystem.h"
#include "MVVMViewModelBase.h"

namespace
{
	UMVVMViewModelCollectionObject* GetCollection(const UObject& WorldContext)
	{
		// The game instance has no world yet when its subsystems are initialized
		const UGameInstance* GameInstance = Cast<UGameInstance>(&WorldContext);

		if (!GameInstance)
		{
			const UWorld* World = WorldContext.GetWorld();
			GameInstance = IsValid(World) ? World->GetGameInstance() : nullptr;
		}

		const UMVVMGameSubsystem* Subsystem = IsValid(GameInstance) ? GameInstance->GetSubsystem<UMVVMGameSubsystem>() : nullptr;

		return IsValid(Subsystem) ? Subsystem->GetViewModelCollection() : nullptr;
	}

	FMVVMViewModelContext MakeContext(const FName& Name, TSubclassOf<UMVVMViewModelBase> ViewModelClass)
	{
		FMVVMViewModelContext Context;
		Context.ContextClass = ViewModelClass;
		Context.ContextName = Name;

		return Context;
	}
}

void PPViewModelCollection::Add(const UObject& WorldContext, const FName& Name, UMVVMViewModelBase* ViewModel)
{
	if (UMVVMViewModelCollectionObject* Collection = GetCollection(WorldContext))
	{
		Collection->AddViewModelInstance(MakeContext(Name, ViewModel->GetClass()), ViewModel);
	}
}

void PPViewModelCollection::Remove(const UObject& WorldContext, UMVVMViewModelBase* ViewModel)
{
	if (UMVVMViewModelCollectionObject* Collection = GetCollection(WorldContext))
	{
		Collection->RemoveAllViewModelInstance(ViewModel);
	}
}

UMVVMViewModelBase* PPViewModelCollection::Find(const UObject& WorldContext, const FName& Name, TSubclassOf<UMVVMViewModelBase> ViewModelClass)
{
	const UMVVMViewModelCollectionObject* Collection = GetCollection(WorldContext);
	return IsValid(Collection) ? Collection->FindViewModelInstance(MakeContext(Name, ViewModelClass)) : nullptr;
}
