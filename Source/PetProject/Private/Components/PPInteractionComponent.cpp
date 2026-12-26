// Fill out your copyright notice in the Description page of Project Settings.

#include "Components/PPInteractionComponent.h"
#include "Components/PPHeroComponent.h"
#include "PPInteractionInterface.h"

UPPInteractionComponent::UPPInteractionComponent()
{

}

TArray<AActor*> UPPInteractionComponent::GetObjectsArray()
{
	return ObjectsArray;
}

void UPPInteractionComponent::OnBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (IsValid(OtherActor) && OtherActor->Implements<UPPInteractionInterface>())
	{
		ObjectsArray.AddUnique(OtherActor);
	}
}

void UPPInteractionComponent::OnEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (OverlappedComponent && OtherActor && OverlappedComponent->IsOverlappingActor(OtherActor))
	{
		return;
	}

	ObjectsArray.Remove(OtherActor);
}

UPPInteractionComponent* UPPInteractionComponent::GetInteractionComponentFromActor(AActor* InActor)
{
	return InActor ? InActor->FindComponentByClass<UPPInteractionComponent>() : nullptr;
}

AActor* UPPInteractionComponent::GetClosestInteractable() const
{
	const AActor* OwnerActor = GetOwner();
	AActor* Closest = nullptr;
	double BestDistance = TNumericLimits<double>::Max();

	for (AActor* Actor : ObjectsArray)
	{
		if (IsValid(Actor) && IsValid(OwnerActor))
		{
			const double Distance = FVector::DistSquared(OwnerActor->GetActorLocation(), Actor->GetActorLocation());
			
			if (Distance < BestDistance)
			{
				BestDistance = Distance;
				Closest = Actor;
			}
		}
	}

	return Closest;
}