#include "AbilitySystem/PPRicochetLibrary.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "Abilities/GameplayAbility.h"
#include "Attributes/PPWeaponSet.h"
#include "Characters/PPCharacter.h"
#include "Engine/World.h"
#include "TimerManager.h"

namespace
{
	// The same speed and length are used by the tracer in GCN_Weapon_Fire
	constexpr float BulletSpeed = 10000.0f;
	constexpr float RicochetDistance = 3000.0f;

	// Keeps the next trace from hitting the wall it starts on
	constexpr float SurfaceOffset = 1.0f;

	struct FRicochetBullet
	{
		TWeakObjectPtr<UAbilitySystemComponent> Source;
		TWeakObjectPtr<AActor> Shooter;
		FGameplayEffectSpecHandle DamageSpec;
		FVector Location = FVector::ZeroVector;
		FVector Direction = FVector::ForwardVector;
		float DamageMultiplier = 1.0f;
		float MultiplierPerRicochet = 1.0f;
		int32 RicochetsLeft = 0;
	};

	// Triggers and invisible walls do not block visibility
	bool IsSolidSurface(const FHitResult& Hit)
	{
		const UPrimitiveComponent* Component = Hit.GetComponent();
		return IsValid(Component) && Component->GetCollisionResponseToChannel(ECC_Visibility) == ECR_Block;
	}

	bool TraceBullet(const UWorld& World, const FRicochetBullet& Bullet, FHitResult& OutHit)
	{
		FCollisionObjectQueryParams ObjectParams;
		ObjectParams.AddObjectTypesToQuery(ECC_WorldStatic);
		ObjectParams.AddObjectTypesToQuery(ECC_Pawn);

		FCollisionQueryParams Params(SCENE_QUERY_STAT(RicochetBullet), false, Bullet.Shooter.Get());

		TArray<FHitResult> Hits;
		World.LineTraceMultiByObjectType(Hits, Bullet.Location, Bullet.Location + Bullet.Direction * RicochetDistance, ObjectParams, Params);

		for (const FHitResult& Hit : Hits)
		{
			if (IsValid(Cast<APawn>(Hit.GetActor())) || IsSolidSurface(Hit))
			{
				OutHit = Hit;
				return true;
			}
		}

		return false;
	}

	void Fly(const FRicochetBullet& Bullet);

	void DamageCharacter(const FRicochetBullet& Bullet, const FHitResult& Hit)
	{
		if (IsValid(Cast<APPCharacter>(Hit.GetActor())))
		{
			FGameplayCueParameters ImpactParameters;
			ImpactParameters.Location = Hit.ImpactPoint;
			ImpactParameters.Normal = Hit.ImpactNormal;
			ImpactParameters.Instigator = Bullet.Shooter;
			Bullet.Source->ExecuteGameplayCue(FGameplayTag::RequestGameplayTag("GameplayCue.Weapon.Impact"), ImpactParameters);
		}

		UAbilitySystemComponent* Target = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(Hit.GetActor());

		if (IsValid(Target) && Bullet.DamageSpec.IsValid())
		{
			Bullet.DamageSpec.Data->SetSetByCallerMagnitude(FGameplayTag::RequestGameplayTag("Data.DamageMultiplier"), Bullet.DamageMultiplier);
			Bullet.Source->ApplyGameplayEffectSpecToTarget(*Bullet.DamageSpec.Data, Target);
		}
	}

	void Bounce(FRicochetBullet Bullet, const FHitResult& Hit)
	{
		if (Bullet.RicochetsLeft <= 0 || !IsSolidSurface(Hit))
		{
			return;
		}

		--Bullet.RicochetsLeft;
		Bullet.DamageMultiplier *= Bullet.MultiplierPerRicochet;
		Bullet.Direction = FMath::GetReflectionVector(Bullet.Direction, Hit.ImpactNormal);
		Bullet.Location = Hit.ImpactPoint + Hit.ImpactNormal * SurfaceOffset;

		Fly(Bullet);
	}

	/** Waits until the visible bullet gets to the hit point */
	void ReachHit(const FRicochetBullet& Bullet, const FHitResult& Hit)
	{
		const float FlightTime = FMath::Max(FVector::Dist(Hit.TraceStart, Hit.ImpactPoint) / BulletSpeed, UE_KINDA_SMALL_NUMBER);

		FTimerHandle TimerHandle;
		Bullet.Source->GetWorld()->GetTimerManager().SetTimer(TimerHandle, FTimerDelegate::CreateLambda([Bullet, Hit]()
		{
			if (!Bullet.Source.IsValid() || !Bullet.Shooter.IsValid() || !IsValid(Hit.GetActor()))
			{
				return;
			}

			if (IsValid(Cast<APawn>(Hit.GetActor())))
			{
				DamageCharacter(Bullet, Hit);
			}
			else
			{
				Bounce(Bullet, Hit);
			}
		}), FlightTime, false);
	}

	void Fly(const FRicochetBullet& Bullet)
	{
		FHitResult Hit;
		const bool bHit = TraceBullet(*Bullet.Source->GetWorld(), Bullet, Hit);

		FGameplayCueParameters TracerParameters;
		TracerParameters.Location = Bullet.Location;
		TracerParameters.Normal = Bullet.Direction;
		TracerParameters.RawMagnitude = bHit ? FVector::Dist(Bullet.Location, Hit.ImpactPoint) : RicochetDistance;
		TracerParameters.Instigator = Bullet.Shooter;
		Bullet.Source->ExecuteGameplayCue(FGameplayTag::RequestGameplayTag("GameplayCue.Weapon.Ricochet"), TracerParameters);

		if (bHit)
		{
			ReachHit(Bullet, Hit);
		}
	}
}

void UPPRicochetLibrary::StartRicochets(UGameplayAbility* Ability, const FHitResult& FirstHit, TSubclassOf<UGameplayEffect> DamageEffect)
{
	UAbilitySystemComponent* Source = IsValid(Ability) ? Ability->GetAbilitySystemComponentFromActorInfo() : nullptr;

	// The ability itself damages the characters it hits directly
	if (!IsValid(Source) || !FirstHit.bBlockingHit || IsValid(Cast<APawn>(FirstHit.GetActor())))
	{
		return;
	}

	FRicochetBullet Bullet;
	Bullet.RicochetsLeft = FMath::RoundToInt(Source->GetNumericAttribute(UPPWeaponSet::GetMaxRicochetsAttribute()));

	if (Bullet.RicochetsLeft <= 0)
	{
		return;
	}

	Bullet.Source = Source;
	Bullet.Shooter = Ability->GetAvatarActorFromActorInfo();
	Bullet.DamageSpec = Ability->MakeOutgoingGameplayEffectSpec(DamageEffect);
	Bullet.Direction = (FirstHit.TraceEnd - FirstHit.TraceStart).GetSafeNormal();
	Bullet.MultiplierPerRicochet = Source->GetNumericAttribute(UPPWeaponSet::GetRicochetDamageMultiplierAttribute());

	ReachHit(Bullet, FirstHit);
}
