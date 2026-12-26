// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/PPPickup.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Pawn.h"
#include "ItemData/PPItemData.h"
#include "PPInventoryComponent.h"

// Sets default values
APPPickup::APPPickup()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
	Collision->InitSphereRadius(64.f);
	Collision->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	SetRootComponent(Collision);

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(Collision);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

}

void APPPickup::Interact_Implementation(AActor* Interactor)
{
	const APawn* Pawn = Cast<APawn>(Interactor);
	UPPInventoryComponent* Inventory = Pawn
		? UPPInventoryComponent::GetInventoryComponentFromActor(Pawn->GetController())
		: nullptr;

	if (!Inventory || !IsValid(Item))
	{
		return;
	}

	const int32 Current = Inventory->GetItemCount(Item);
	const int32 Taken = FMath::Min(Count, Item->MaxCount - Current);

	if (Taken <= 0)
	{
		return;
	}

	FPPItemData Data;
	Data.ItemType = Item->ItemType;
	Data.ItemCount = Current + Taken;
	Inventory->AddItem(Item, Data, false);

	Count -= Taken;
	if (Count <= 0)
	{
		Destroy();
	}
}
