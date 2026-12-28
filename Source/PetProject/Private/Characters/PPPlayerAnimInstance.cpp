// Fill out your copyright notice in the Description page of Project Settings.

#include "Characters/PPPlayerAnimInstance.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "Animation/AnimInstanceProxy.h"
#include "Animation/AnimNodeBase.h"
#include "Attributes/PPWeaponSet.h"
#include "BonePose.h"
#include "TwoBoneIK.h"
#include "Utils/PPTuning.h"

namespace
{
	constexpr float MovingSpeed = 10.0f;

	// Speeds at which the feet of the clips do not slide, measured from the clips of BS_Swat
	constexpr float WalkBlendSpeed = 200.0f;
	constexpr float WalkClipSpeed = 190.0f;
	constexpr float RunBlendSpeed = 400.0f;
	constexpr float RunClipSpeed = 300.0f;
	constexpr float MaxPlayRate = 1.8f;

	// The gap between the angles keeps the legs from flickering when the player moves sideways
	constexpr float StartBackwardsAngle = 100.0f;
	constexpr float StopBackwardsAngle = 80.0f;
	constexpr float MaxLegYaw = 110.0f;
	constexpr float LegYawInterpSpeed = 14.0f;

	constexpr float TurnDuration = 0.35f;
	constexpr float TurnFootLift = 9.0f;
	constexpr float SettleDelay = 0.6f;
	constexpr float SettleAngle = 20.0f;

	constexpr float FullLeanAcceleration = 2000.0f;
	constexpr float LeanInterpSpeed = 7.0f;
	constexpr float RecoilRecoverySpeed = 14.0f;

	// Longer steps need bent knees, centimeters for a step twice as long
	constexpr float LongStrideCrouch = 18.0f;

	// The rest of the turn is made by the hip joints
	constexpr float PelvisYawShare = 0.65f;

	FQuat YawRotation(float Yaw)
	{
		return FQuat(FVector::UpVector, FMath::DegreesToRadians(Yaw));
	}

	/** Applies FPPPlayerPoseAdjustment to the pose of the animation graph. In component space Y is forward and X is left. */
	struct FPPPlayerAnimInstanceProxy : public FAnimInstanceProxy
	{
		using FAnimInstanceProxy::FAnimInstanceProxy;

		FPPPlayerPoseAdjustment Adjustment;

		virtual bool Evaluate(FPoseContext& Output) override
		{
			EvaluateAnimationNode(Output);

			if (Adjustment.bEnabled)
			{
				AdjustPose(Output.Pose);
			}

			return true;
		}

	private:
		struct FLeg
		{
			FCompactPoseBoneIndex Thigh;
			FCompactPoseBoneIndex Calf;
			FCompactPoseBoneIndex Foot;
			float Yaw;
			float Lift;
		};

		static FCompactPoseBoneIndex FindBone(const FBoneContainer& Bones, const FName& Name)
		{
			const int32 MeshIndex = Bones.GetPoseBoneIndexForBoneName(Name);
			return MeshIndex != INDEX_NONE ? Bones.MakeCompactPoseIndex(FMeshPoseBoneIndex(MeshIndex)) : FCompactPoseBoneIndex(INDEX_NONE);
		}

		static FTransform GetComponentTransform(const FCompactPose& Pose, FCompactPoseBoneIndex Bone)
		{
			FTransform Result = Pose[Bone];

			for (Bone = Pose.GetParentBoneIndex(Bone); Bone.IsValid(); Bone = Pose.GetParentBoneIndex(Bone))
			{
				Result *= Pose[Bone];
			}

			return Result;
		}

		void AdjustPose(FCompactPose& Pose) const
		{
			const FBoneContainer& Bones = Pose.GetBoneContainer();
			const FCompactPoseBoneIndex Hips = FindBone(Bones, "Hips");
			const FCompactPoseBoneIndex Spine[] = { FindBone(Bones, "Spine"), FindBone(Bones, "Spine1"), FindBone(Bones, "Spine2") };
			const FCompactPoseBoneIndex Shoulders[] = { FindBone(Bones, "LeftShoulder"), FindBone(Bones, "RightShoulder") };
			const FLeg Legs[] =
			{
				{ FindBone(Bones, "LeftUpLeg"), FindBone(Bones, "LeftLeg"), FindBone(Bones, "LeftFoot"), Adjustment.LegYaw.X, Adjustment.FootLift.X },
				{ FindBone(Bones, "RightUpLeg"), FindBone(Bones, "RightLeg"), FindBone(Bones, "RightFoot"), Adjustment.LegYaw.Y, Adjustment.FootLift.Y }
			};

			for (const FCompactPoseBoneIndex Bone : { Hips, Spine[0], Spine[1], Spine[2], Shoulders[0], Shoulders[1], Legs[0].Thigh, Legs[0].Calf, Legs[0].Foot, Legs[1].Thigh, Legs[1].Calf, Legs[1].Foot })
			{
				if (!Bone.IsValid())
				{
					return;
				}
			}

			const float MiddleYaw = (Adjustment.LegYaw.X + Adjustment.LegYaw.Y) * 0.5f;
			const float PelvisYaw = MiddleYaw * PelvisYawShare;

			// Everything is read before the first bone changes
			const FTransform OldHips = GetComponentTransform(Pose, Hips);
			FTransform OldSpine[3];
			FTransform OldLegs[2][3];

			for (int32 Index = 0; Index < 3; ++Index)
			{
				OldSpine[Index] = GetComponentTransform(Pose, Spine[Index]);
			}

			for (int32 Index = 0; Index < 2; ++Index)
			{
				OldLegs[Index][0] = GetComponentTransform(Pose, Legs[Index].Thigh);
				OldLegs[Index][1] = GetComponentTransform(Pose, Legs[Index].Calf);
				OldLegs[Index][2] = GetComponentTransform(Pose, Legs[Index].Foot);
			}

			FTransform NewHips = OldHips;
			NewHips.SetLocation(YawRotation(MiddleYaw).RotateVector(OldHips.GetLocation()) - FVector(0.0f, 0.0f, (Adjustment.StrideScale - 1.0f) * LongStrideCrouch));
			NewHips.SetRotation(YawRotation(PelvisYaw) * OldHips.GetRotation());
			SetComponentTransform(Pose, Hips, GetParentTransform(Pose, Hips), NewHips);

			AdjustSpine(Pose, Spine, OldSpine, NewHips, PelvisYaw);

			for (int32 Index = 0; Index < 2; ++Index)
			{
				AdjustLeg(Pose, Legs[Index], OldLegs[Index], OldHips, NewHips);
			}

			// Both arms move together, so the hands stay on the rifle
			const FVector Kick = GetComponentTransform(Pose, Spine[2]).InverseTransformVector(FVector(0.0f, -Adjustment.Recoil, 0.0f));

			for (const FCompactPoseBoneIndex Shoulder : Shoulders)
			{
				Pose[Shoulder].AddToTranslation(Kick);
			}
		}

		// The spine untwists bone by bone, the chest looks where the player aims
		void AdjustSpine(FCompactPose& Pose, const FCompactPoseBoneIndex (&Spine)[3], const FTransform (&OldSpine)[3], const FTransform& NewHips, float PelvisYaw) const
		{
			const FQuat Lean = FQuat(FVector::ForwardVector, FMath::DegreesToRadians(-Adjustment.Lean.X)) * FQuat(FVector::RightVector, FMath::DegreesToRadians(-Adjustment.Lean.Y));
			FTransform Parent = NewHips;

			for (int32 Index = 0; Index < 3; ++Index)
			{
				const float Twist = PelvisYaw * (2 - Index) / 3.0f;
				const FQuat BoneLean = FQuat::Slerp(FQuat::Identity, Lean, (Index + 1) / 3.0f);

				FTransform Bone = Pose[Spine[Index]] * Parent;
				Bone.SetRotation(BoneLean * YawRotation(Twist) * OldSpine[Index].GetRotation());
				SetComponentTransform(Pose, Spine[Index], Parent, Bone);
				Parent = Bone;
			}
		}

		void AdjustLeg(FCompactPose& Pose, const FLeg& Leg, const FTransform (&Old)[3], const FTransform& OldHips, const FTransform& NewHips) const
		{
			const FQuat Turn = YawRotation(Leg.Yaw);

			FVector Target = Old[2].GetLocation();
			Target.Y = OldHips.GetLocation().Y + (Target.Y - OldHips.GetLocation().Y) * Adjustment.StrideScale;
			Target = Turn.RotateVector(Target) + FVector(0.0f, 0.0f, Leg.Lift);

			FTransform Thigh = Pose[Leg.Thigh] * NewHips;
			Thigh.SetRotation(Turn * Old[0].GetRotation());

			FTransform Calf = Old[1];
			Calf.SetRotation(Turn * Old[1].GetRotation());
			Calf.SetLocation(Thigh.GetLocation() + Turn.RotateVector(Old[1].GetLocation() - Old[0].GetLocation()));

			FTransform Foot = Old[2];
			Foot.SetLocation(Calf.GetLocation() + Turn.RotateVector(Old[2].GetLocation() - Old[1].GetLocation()));

			const FVector KneeTarget = Calf.GetLocation() + Turn.RotateVector(FVector(0.0f, 50.0f, 0.0f));
			AnimationCore::SolveTwoBoneIK(Thigh, Calf, Foot, KneeTarget, Target, false, 1.0, 1.0);
			Foot.SetRotation(Turn * Old[2].GetRotation());

			SetComponentTransform(Pose, Leg.Thigh, NewHips, Thigh);
			SetComponentTransform(Pose, Leg.Calf, Thigh, Calf);
			SetComponentTransform(Pose, Leg.Foot, Calf, Foot);
		}

		static FTransform GetParentTransform(const FCompactPose& Pose, FCompactPoseBoneIndex Bone)
		{
			const FCompactPoseBoneIndex Parent = Pose.GetParentBoneIndex(Bone);
			return Parent.IsValid() ? GetComponentTransform(Pose, Parent) : FTransform::Identity;
		}

		static void SetComponentTransform(FCompactPose& Pose, FCompactPoseBoneIndex Bone, const FTransform& Parent, const FTransform& Transform)
		{
			Pose[Bone] = Transform.GetRelativeTransform(Parent);
			Pose[Bone].NormalizeRotation();
		}
	};
}

FAnimInstanceProxy* UPPPlayerAnimInstance::CreateAnimInstanceProxy()
{
	return new FPPPlayerAnimInstanceProxy(this);
}

void UPPPlayerAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	Adjustment = FPPPlayerPoseAdjustment();
	bInitialized = false;
	bMovingBackwards = false;
	bTurning = false;
	StandingTime = 0.0f;
}

void UPPPlayerAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	const APawn* Pawn = TryGetPawnOwner();

	if (!IsValid(Pawn) || DeltaSeconds <= 0.0f)
	{
		return;
	}

	const FVector Velocity = Pawn->GetVelocity();
	const float BodyYaw = Pawn->GetActorRotation().Yaw;

	if (!bInitialized)
	{
		bInitialized = true;
		LastBodyYaw = BodyYaw;
		LastVelocity = Velocity;
	}

	GroundSpeed = Velocity.Size2D();
	ShouldMove = GroundSpeed > MovingSpeed;
	Adjustment.bEnabled = PPTuning::CVarAnimProcedural.GetValueOnGameThread() != 0;

	// The body turns instantly, the legs stay where they were and then catch up
	const float BodyTurn = FMath::FindDeltaAngleDegrees(LastBodyYaw, BodyYaw);
	Adjustment.LegYaw -= FVector2f(BodyTurn);
	TurnStartYaw -= FVector2f(BodyTurn);
	LastBodyYaw = BodyYaw;

	if (ShouldMove)
	{
		UpdateMovingLegs(FMath::FindDeltaAngleDegrees(BodyYaw, static_cast<float>(Velocity.Rotation().Yaw)), DeltaSeconds);
	}
	else
	{
		UpdateStandingLegs(DeltaSeconds);
	}

	Adjustment.LegYaw.X = FMath::Clamp(Adjustment.LegYaw.X, -MaxLegYaw, MaxLegYaw);
	Adjustment.LegYaw.Y = FMath::Clamp(Adjustment.LegYaw.Y, -MaxLegYaw, MaxLegYaw);

	UpdateStride();
	UpdateLean(Velocity, BodyYaw, DeltaSeconds);
	UpdateRecoil(DeltaSeconds);

	GetProxyOnGameThread<FPPPlayerAnimInstanceProxy>().Adjustment = Adjustment;
}

void UPPPlayerAnimInstance::UpdateMovingLegs(float VelocityYaw, float DeltaSeconds)
{
	bTurning = false;
	StandingTime = 0.0f;
	bMovingBackwards = FMath::Abs(VelocityYaw) > (bMovingBackwards ? StopBackwardsAngle : StartBackwardsAngle);

	const float TargetYaw = bMovingBackwards ? FRotator::NormalizeAxis(VelocityYaw + 180.0f) : VelocityYaw;
	const float Alpha = 1.0f - FMath::Exp(-LegYawInterpSpeed * DeltaSeconds);
	Adjustment.LegYaw = FMath::Lerp(Adjustment.LegYaw, FVector2f(TargetYaw), Alpha);
	Adjustment.FootLift = FMath::Lerp(Adjustment.FootLift, FVector2f::ZeroVector, Alpha);
}

void UPPPlayerAnimInstance::UpdateStandingLegs(float DeltaSeconds)
{
	const float LargestYaw = FMath::Max(FMath::Abs(Adjustment.LegYaw.X), FMath::Abs(Adjustment.LegYaw.Y));
	StandingTime += DeltaSeconds;

	if (!bTurning && (LargestYaw > PPTuning::CVarAnimTurnAngle.GetValueOnGameThread() || (StandingTime > SettleDelay && LargestYaw > SettleAngle)))
	{
		bTurning = true;
		TurnTime = 0.0f;
		TurnStartYaw = Adjustment.LegYaw;
	}

	if (!bTurning)
	{
		return;
	}

	TurnTime += DeltaSeconds;

	// The foot on the side of the turn steps first, the other one follows
	const float Progress = FMath::Min(TurnTime / TurnDuration, 1.0f);
	const float FirstStep = FMath::Clamp(Progress * 2.0f, 0.0f, 1.0f);
	const float SecondStep = FMath::Clamp(Progress * 2.0f - 1.0f, 0.0f, 1.0f);
	const bool bLeftFirst = TurnStartYaw.X + TurnStartYaw.Y > 0.0f;
	const FVector2f Steps = bLeftFirst ? FVector2f(FirstStep, SecondStep) : FVector2f(SecondStep, FirstStep);

	Adjustment.LegYaw.X = TurnStartYaw.X * (1.0f - FMath::SmoothStep(0.0f, 1.0f, Steps.X));
	Adjustment.LegYaw.Y = TurnStartYaw.Y * (1.0f - FMath::SmoothStep(0.0f, 1.0f, Steps.Y));
	Adjustment.FootLift.X = FMath::Sin(Steps.X * PI) * TurnFootLift;
	Adjustment.FootLift.Y = FMath::Sin(Steps.Y * PI) * TurnFootLift;

	if (Progress >= 1.0f)
	{
		bTurning = false;
		StandingTime = 0.0f;
	}
}

// The clips are slower than the player: the steps get longer first, and the rest is made by the play rate
void UPPPlayerAnimInstance::UpdateStride()
{
	if (!Adjustment.bEnabled || !ShouldMove)
	{
		LocomotionPlayRate = 1.0f;
		Adjustment.StrideScale = 1.0f;
		return;
	}

	const float ClipSpeed = GroundSpeed < WalkBlendSpeed
		? GroundSpeed * WalkClipSpeed / WalkBlendSpeed
		: FMath::GetMappedRangeValueClamped(FVector2f(WalkBlendSpeed, RunBlendSpeed), FVector2f(WalkClipSpeed, RunClipSpeed), GroundSpeed);

	const float SpeedRatio = GroundSpeed / ClipSpeed;
	Adjustment.StrideScale = FMath::Clamp(FMath::Sqrt(SpeedRatio), 1.0f, FMath::Max(1.0f, PPTuning::CVarAnimMaxStride.GetValueOnGameThread()));

	const float PlayRate = FMath::Min(SpeedRatio / Adjustment.StrideScale, MaxPlayRate);
	LocomotionPlayRate = bMovingBackwards ? -PlayRate : PlayRate;
}

void UPPPlayerAnimInstance::UpdateLean(const FVector& Velocity, float BodyYaw, float DeltaSeconds)
{
	const FVector Acceleration = FRotator(0.0f, BodyYaw, 0.0f).UnrotateVector(Velocity - LastVelocity) / DeltaSeconds;
	LastVelocity = Velocity;

	const FVector2f Direction = FVector2f(Acceleration.X, Acceleration.Y) / FullLeanAcceleration;
	const FVector2f Target = Direction.GetSafeNormal() * FMath::Min(Direction.Size(), 1.0f) * PPTuning::CVarAnimLean.GetValueOnGameThread();
	Adjustment.Lean = FMath::Lerp(Adjustment.Lean, Target, 1.0f - FMath::Exp(-LeanInterpSpeed * DeltaSeconds));
}

void UPPPlayerAnimInstance::UpdateRecoil(float DeltaSeconds)
{
	Adjustment.Recoil *= FMath::Exp(-RecoilRecoverySpeed * DeltaSeconds);

	const UAbilitySystemComponent* AbilitySystem = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(TryGetPawnOwner());

	if (!IsValid(AbilitySystem))
	{
		return;
	}

	const float Ammo = AbilitySystem->GetNumericAttribute(UPPWeaponSet::GetPrimaryAmmoAttribute());

	// Every shot spends ammo
	if (Ammo < LastAmmo)
	{
		Adjustment.Recoil = PPTuning::CVarAnimRecoil.GetValueOnGameThread();
	}

	LastAmmo = Ammo;
}
