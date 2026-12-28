#pragma once

#include "CoreMinimal.h"

class UMVVMViewModelBase;

/** Access to the global viewmodel collection, where widgets take their view models from */
namespace PPViewModelCollection
{
	void Add(const UObject& WorldContext, const FName& Name, UMVVMViewModelBase* ViewModel);
	void Remove(const UObject& WorldContext, UMVVMViewModelBase* ViewModel);
	UMVVMViewModelBase* Find(const UObject& WorldContext, const FName& Name, TSubclassOf<UMVVMViewModelBase> ViewModelClass);

	template <typename T>
	T* Find(const UObject& WorldContext, const FName& Name)
	{
		return Cast<T>(Find(WorldContext, Name, T::StaticClass()));
	}
}
