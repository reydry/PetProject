// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PPInteractionInterface.h"
#include "PPPickup.generated.h"

class UPPItem;
class USphereComponent;
class UStaticMeshComponent;

UCLASS()
class PETPROJECT_API APPPickup : public AActor, public IPPInteractionInterface
{
	GENERATED_BODY()

public:
	APPPickup();

	virtual void Interact_Implementation(AActor* Interactor) override;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	USphereComponent* Collision;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UStaticMeshComponent* Mesh;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Item)
	UPPItem* Item = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Item, meta = (ClampMin = 1))
	int32 Count = 1;
};
