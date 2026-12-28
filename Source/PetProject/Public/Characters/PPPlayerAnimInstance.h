// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "PPPlayerAnimInstance.generated.h"

/** What the procedural layer adds to the pose, all angles are in degrees around the up axis relative to the body */
struct FPPPlayerPoseAdjustment
{
	bool bEnabled = false;

	/** X is the left leg, Y is the right one */
	FVector2f LegYaw = FVector2f::ZeroVector;

	/** How high the feet are raised while turning on the spot, centimeters */
	FVector2f FootLift = FVector2f::ZeroVector;

	float StrideScale = 1.0f;

	/** Forward and right tilt of the body */
	FVector2f Lean = FVector2f::ZeroVector;

	/** How far the shot pushes the arms back, centimeters */
	float Recoil = 0.0f;
};

/**
 * Animation of the player, who only has clips of walking and running forward but aims anywhere.
 * The legs are turned to the movement direction, the upper body keeps aiming.
 * All the values are pp.Anim.* console variables, see PPTuning.
 */
UCLASS()
class PETPROJECT_API UPPPlayerAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:
	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;

protected:
	virtual FAnimInstanceProxy* CreateAnimInstanceProxy() override;

	UPROPERTY(Transient, BlueprintReadOnly, Category = "Movement")
	float GroundSpeed = 0.0f;

	UPROPERTY(Transient, BlueprintReadOnly, Category = "Movement")
	bool ShouldMove = false;

	/** Negative when the player walks backwards */
	UPROPERTY(Transient, BlueprintReadOnly, Category = "Movement")
	float LocomotionPlayRate = 1.0f;

private:
	void UpdateMovingLegs(float VelocityYaw, float DeltaSeconds);
	void UpdateStandingLegs(float DeltaSeconds);
	void UpdateStride();
	void UpdateLean(const FVector& Velocity, float BodyYaw, float DeltaSeconds);
	void UpdateRecoil(float DeltaSeconds);

	FPPPlayerPoseAdjustment Adjustment;

	bool bInitialized = false;
	bool bMovingBackwards = false;

	float LastBodyYaw = 0.0f;
	FVector LastVelocity = FVector::ZeroVector;

	bool bTurning = false;
	float TurnTime = 0.0f;
	float StandingTime = 0.0f;
	FVector2f TurnStartYaw = FVector2f::ZeroVector;

	float LastAmmo = 0.0f;
};
