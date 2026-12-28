// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "PPAIController.generated.h"

class UStateTreeAIComponent;

/**
 * AI controller driven by a StateTree. The tree is assigned on StateTreeComponent and starts on possess.
 */
UCLASS()
class PETPROJECT_API APPAIController : public AAIController
{
	GENERATED_BODY()
	
public:
	APPAIController(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	virtual void PawnPendingDestroy(APawn* inPawn) override;
	
	UPROPERTY(EditDefaultsOnly, meta = (Category = "Destroy"))
	bool ShouldDestroyAIControllerWithPlayerState = false;

	/** Actor the AI chases and attacks. Read by the StateTree through property bindings. */
	UPROPERTY(BlueprintReadWrite, Category = "AI")
	TObjectPtr<AActor> Target;

protected:
	virtual void OnUnPossess() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
	TObjectPtr<UStateTreeAIComponent> StateTreeComponent;
};
