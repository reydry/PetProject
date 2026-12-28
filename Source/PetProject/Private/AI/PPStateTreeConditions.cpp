// Fill out your copyright notice in the Description page of Project Settings.

#include "AI/PPStateTreeConditions.h"
#include "GameFramework/Actor.h"
#include "StateTreeExecutionContext.h"

bool FPPTargetInRangeCondition::TestCondition(FStateTreeExecutionContext& Context) const
{
	const FInstanceDataType& InstanceData = Context.GetInstanceData(*this);

	return IsValid(InstanceData.Actor) && IsValid(InstanceData.Target)
		&& FVector::DistSquared(InstanceData.Actor->GetActorLocation(), InstanceData.Target->GetActorLocation()) < FMath::Square(InstanceData.Range);
}
