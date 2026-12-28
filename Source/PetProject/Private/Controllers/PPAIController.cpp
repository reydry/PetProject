// Fill out your copyright notice in the Description page of Project Settings.


#include "Controllers/PPAIController.h"
#include "Components/StateTreeAIComponent.h"

APPAIController::APPAIController(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	StateTreeComponent = CreateDefaultSubobject<UStateTreeAIComponent>(TEXT("StateTreeComponent"));

	// The tree needs a controlled pawn, so it is started from OnPossess instead of BeginPlay.
	StateTreeComponent->SetStartLogicAutomatically(false);
	bStartAILogicOnPossess = true;
}

void APPAIController::PawnPendingDestroy(APawn* inPawn)
{
	if (ShouldDestroyAIControllerWithPlayerState)
	{
		CleanupPlayerState();
	}
	
	Super::PawnPendingDestroy(inPawn);
}

void APPAIController::OnUnPossess()
{
	// Stop while the pawn is still available, the StateTree needs it to exit its states.
	StateTreeComponent->StopLogic(TEXT("UnPossess"));

	Super::OnUnPossess();
}
