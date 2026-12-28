#include "AbilitySystem/PPBulletLibrary.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "Abilities/GameplayAbility.h"
#include "Attributes/PPWeaponSet.h"
#include "Characters/PPCharacter.h"
#include "Engine/OverlapResult.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "Utils/PPTuning.h"

namespace
{
	// The same speed and length are used by the tracer in GCN_Weapon_Fire
	constexpr float BulletSpeed = 10000.0f;
	constexpr float SegmentDistance = 3000.0f;

	// Keeps the next trace from hitting the wall it starts on
	constexpr float SurfaceOffset = 1.0f;

	// Protects the game from a typo in the console
	constexpr int32 MaxCount = 50;

	/** Upgrades of the shooter at the moment of the shot */
	struct FBulletUpgrades
	{
		int32 MaxRicochets = 0;
		float RicochetDamageMultiplier = 1.0f;

		// 0 if bullets do not go through enemies
		float PenetrationDamageMultiplier = 0.0f;

		int32 ExplosionsPerBullet = 0;
		float ExplosionDamageMultiplier = 0.0f;
		float ExplosionRadius = 0.0f;

		int32 SplitBullets = 0;
		float SplitDamageMultiplier = 0.0f;
		float SplitAngle = 0.0f;
		float SplitBulletSize = 1.0f;

		explicit FBulletUpgrades(const UAbilitySystemComponent& Source)
		{
			MaxRicochets = FMath::Min(FMath::RoundToInt(PPTuning::Get(PPTuning::CVarRicochetMax, Source.GetNumericAttribute(UPPWeaponSet::GetMaxRicochetsAttribute()))), MaxCount);
			RicochetDamageMultiplier = PPTuning::Get(PPTuning::CVarRicochetDamage, Source.GetNumericAttribute(UPPWeaponSet::GetRicochetDamageMultiplierAttribute()));
			PenetrationDamageMultiplier = PPTuning::Get(PPTuning::CVarPenetratorDamage, Source.GetNumericAttribute(UPPWeaponSet::GetPenetrationDamageMultiplierAttribute()));
			ExplosionsPerBullet = FMath::Min(FMath::RoundToInt(PPTuning::Get(PPTuning::CVarVolatileExplosions, Source.GetNumericAttribute(UPPWeaponSet::GetExplosionsPerBulletAttribute()))), MaxCount);
			ExplosionDamageMultiplier = PPTuning::Get(PPTuning::CVarVolatileDamage, Source.GetNumericAttribute(UPPWeaponSet::GetExplosionDamageMultiplierAttribute()));
			ExplosionRadius = PPTuning::Get(PPTuning::CVarVolatileRadius, Source.GetNumericAttribute(UPPWeaponSet::GetExplosionRadiusAttribute()));
			SplitBullets = FMath::Min(FMath::RoundToInt(PPTuning::Get(PPTuning::CVarSplitterBullets, Source.GetNumericAttribute(UPPWeaponSet::GetSplitBulletsAttribute()))), MaxCount);
			SplitDamageMultiplier = PPTuning::Get(PPTuning::CVarSplitterDamage, Source.GetNumericAttribute(UPPWeaponSet::GetSplitDamageMultiplierAttribute()));
			SplitAngle = PPTuning::Get(PPTuning::CVarSplitterAngle, Source.GetNumericAttribute(UPPWeaponSet::GetSplitAngleAttribute()));
			SplitBulletSize = PPTuning::Get(PPTuning::CVarSplitterSize, Source.GetNumericAttribute(UPPWeaponSet::GetSplitBulletSizeAttribute()));
		}

		bool HasAny() const
		{
			return MaxRicochets > 0 || PenetrationDamageMultiplier > 0.0f || ExplosionsPerBullet > 0 || SplitBullets > 0;
		}
	};

	struct FBullet
	{
		TSharedRef<const FBulletUpgrades> Upgrades;
		TWeakObjectPtr<UAbilitySystemComponent> Source;
		TWeakObjectPtr<AActor> Shooter;
		FGameplayEffectSpecHandle DamageSpec;

		FVector Location = FVector::ZeroVector;
		FVector Direction = FVector::ForwardVector;
		float DamageMultiplier = 1.0f;
		float Size = 1.0f;
		int32 RicochetsLeft = 0;
		int32 ExplosionsLeft = 0;
		bool bCanSplit = true;

		/** Characters this bullet has already damaged, it flies through them */
		TArray<TWeakObjectPtr<AActor>> DamagedActors;

		/** The character a split bullet appeared in, can be hit again after a ricochet */
		TWeakObjectPtr<AActor> SpawnedIn;

		FBullet(const TSharedRef<const FBulletUpgrades>& InUpgrades, UAbilitySystemComponent* InSource, AActor* InShooter, const FGameplayEffectSpecHandle& InDamageSpec)
			: Upgrades(InUpgrades)
			, Source(InSource)
			, Shooter(InShooter)
			, DamageSpec(InDamageSpec)
			, RicochetsLeft(InUpgrades->MaxRicochets)
			, ExplosionsLeft(InUpgrades->ExplosionsPerBullet)
		{
		}
	};

	// Triggers and invisible walls do not block visibility
	bool IsSolidSurface(const FHitResult& Hit)
	{
		const UPrimitiveComponent* Component = Hit.GetComponent();
		return IsValid(Component) && Component->GetCollisionResponseToChannel(ECC_Visibility) == ECR_Block;
	}

	bool TraceBullet(const UWorld& World, const FBullet& Bullet, FHitResult& OutHit)
	{
		FCollisionObjectQueryParams ObjectParams;
		ObjectParams.AddObjectTypesToQuery(ECC_WorldStatic);
		ObjectParams.AddObjectTypesToQuery(ECC_Pawn);

		FCollisionQueryParams Params(SCENE_QUERY_STAT(Bullet), false, Bullet.Shooter.Get());
		Params.AddIgnoredActor(Bullet.SpawnedIn.Get());

		for (const TWeakObjectPtr<AActor>& Actor : Bullet.DamagedActors)
		{
			Params.AddIgnoredActor(Actor.Get());
		}

		TArray<FHitResult> Hits;
		World.LineTraceMultiByObjectType(Hits, Bullet.Location, Bullet.Location + Bullet.Direction * SegmentDistance, ObjectParams, Params);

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

	void ApplyDamage(const FBullet& Bullet, const AActor* Actor, float DamageMultiplier)
	{
		UAbilitySystemComponent* Target = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(Actor);

		if (IsValid(Target) && Bullet.DamageSpec.IsValid())
		{
			Bullet.DamageSpec.Data->SetSetByCallerMagnitude(FGameplayTag::RequestGameplayTag("Data.DamageMultiplier"), DamageMultiplier);
			Bullet.Source->ApplyGameplayEffectSpecToTarget(*Bullet.DamageSpec.Data, Target);
		}
	}

	void ExecuteCue(const FBullet& Bullet, const FName& CueTag, const FVector& Location, const FVector& Normal, float RawMagnitude = 0.0f, float Size = 1.0f)
	{
		FGameplayCueParameters Parameters;
		Parameters.Location = Location;
		Parameters.Normal = Normal;
		Parameters.RawMagnitude = RawMagnitude;
		Parameters.NormalizedMagnitude = Size;
		Parameters.Instigator = Bullet.Shooter;
		Bullet.Source->ExecuteGameplayCue(FGameplayTag::RequestGameplayTag(CueTag), Parameters);
	}

	void DamageCharacter(const FBullet& Bullet, const FHitResult& Hit)
	{
		if (IsValid(Cast<APPCharacter>(Hit.GetActor())))
		{
			ExecuteCue(Bullet, "GameplayCue.Weapon.Impact", Hit.ImpactPoint, Hit.ImpactNormal);
		}

		ApplyDamage(Bullet, Hit.GetActor(), Bullet.DamageMultiplier);
	}

	void Explode(FBullet& Bullet, const FHitResult& Hit)
	{
		if (Bullet.ExplosionsLeft <= 0)
		{
			return;
		}

		--Bullet.ExplosionsLeft;

		const FVector Location = Hit.ImpactPoint + Hit.ImpactNormal * SurfaceOffset;
		const float Radius = Bullet.Upgrades->ExplosionRadius;

		ExecuteCue(Bullet, "GameplayCue.Weapon.Explosion", Location, Hit.ImpactNormal, Radius);

		TArray<FOverlapResult> Overlaps;
		const FCollisionQueryParams Params(SCENE_QUERY_STAT(BulletExplosion), false, Bullet.Shooter.Get());
		Bullet.Source->GetWorld()->OverlapMultiByObjectType(Overlaps, Location, FQuat::Identity, FCollisionObjectQueryParams(ECC_Pawn), FCollisionShape::MakeSphere(Radius), Params);

		// A character can have several components in the radius
		TSet<AActor*> Characters;

		for (const FOverlapResult& Overlap : Overlaps)
		{
			if (IsValid(Overlap.GetActor()))
			{
				Characters.Add(Overlap.GetActor());
			}
		}

		for (const AActor* Character : Characters)
		{
			ApplyDamage(Bullet, Character, Bullet.Upgrades->ExplosionDamageMultiplier);
		}
	}

	void Fly(const FBullet& Bullet);

	/** Returns true if the bullet turned into smaller ones */
	bool Split(const FBullet& Bullet, const FHitResult& Hit)
	{
		const FBulletUpgrades& Upgrades = *Bullet.Upgrades;

		if (!Bullet.bCanSplit || Upgrades.SplitBullets <= 0)
		{
			return false;
		}

		for (int32 Index = 0; Index < Upgrades.SplitBullets; ++Index)
		{
			// From -SplitAngle to SplitAngle
			const float Side = Upgrades.SplitBullets > 1 ? 2.0f * Index / (Upgrades.SplitBullets - 1) - 1.0f : 0.0f;

			FBullet Child(Bullet.Upgrades, Bullet.Source.Get(), Bullet.Shooter.Get(), Bullet.DamageSpec);
			Child.Location = Hit.ImpactPoint;
			Child.Direction = Bullet.Direction.RotateAngleAxis(Side * Upgrades.SplitAngle, FVector::UpVector);
			Child.DamageMultiplier = Upgrades.SplitDamageMultiplier;
			Child.Size = Upgrades.SplitBulletSize;
			Child.bCanSplit = false;
			Child.SpawnedIn = Hit.GetActor();

			Fly(Child);
		}

		return true;
	}

	void HitCharacter(FBullet Bullet, const FHitResult& Hit, bool bAlreadyDamaged)
	{
		// The character could die while the bullet was flying, then the bullet goes on as if nobody was there
		if (bAlreadyDamaged || IsValid(Hit.GetActor()))
		{
			if (!bAlreadyDamaged)
			{
				DamageCharacter(Bullet, Hit);
			}

			Bullet.DamagedActors.Add(Hit.GetActor());
			Explode(Bullet, Hit);

			if (Split(Bullet, Hit) || Bullet.Upgrades->PenetrationDamageMultiplier <= 0.0f)
			{
				return;
			}

			Bullet.DamageMultiplier *= Bullet.Upgrades->PenetrationDamageMultiplier;
		}

		Bullet.Location = Hit.ImpactPoint;
		Fly(Bullet);
	}

	void HitSurface(FBullet Bullet, const FHitResult& Hit)
	{
		if (!IsSolidSurface(Hit))
		{
			return;
		}

		Explode(Bullet, Hit);

		if (Bullet.RicochetsLeft <= 0)
		{
			return;
		}

		--Bullet.RicochetsLeft;
		Bullet.DamageMultiplier *= Bullet.Upgrades->RicochetDamageMultiplier;
		Bullet.Direction = FMath::GetReflectionVector(Bullet.Direction, Hit.ImpactNormal);
		Bullet.Location = Hit.ImpactPoint + Hit.ImpactNormal * SurfaceOffset;
		Bullet.SpawnedIn = nullptr;

		ExecuteCue(Bullet, "GameplayCue.Weapon.Ricochet", Bullet.Location, Bullet.Direction, 0.0f, Bullet.Size);
		Fly(Bullet);
	}

	/** Waits until the visible bullet gets to the hit point */
	void ReachHit(const FBullet& Bullet, const FHitResult& Hit, bool bAlreadyDamaged = false)
	{
		const float FlightTime = FMath::Max(FVector::Dist(Hit.TraceStart, Hit.ImpactPoint) / BulletSpeed, UE_KINDA_SMALL_NUMBER);
		const bool bHitCharacter = IsValid(Cast<APawn>(Hit.GetActor()));

		FTimerHandle TimerHandle;
		Bullet.Source->GetWorld()->GetTimerManager().SetTimer(TimerHandle, FTimerDelegate::CreateLambda([Bullet, Hit, bHitCharacter, bAlreadyDamaged]()
		{
			if (!Bullet.Source.IsValid() || !Bullet.Shooter.IsValid())
			{
				return;
			}

			if (bHitCharacter)
			{
				HitCharacter(Bullet, Hit, bAlreadyDamaged);
			}
			else
			{
				HitSurface(Bullet, Hit);
			}
		}), FlightTime, false);
	}

	void Fly(const FBullet& Bullet)
	{
		FHitResult Hit;
		const bool bHit = TraceBullet(*Bullet.Source->GetWorld(), Bullet, Hit);
		const float Distance = bHit ? FVector::Dist(Bullet.Location, Hit.ImpactPoint) : SegmentDistance;

		ExecuteCue(Bullet, "GameplayCue.Weapon.Tracer", Bullet.Location, Bullet.Direction, Distance, Bullet.Size);

		if (bHit)
		{
			ReachHit(Bullet, Hit);
		}
	}
}

void UPPBulletLibrary::ContinueShot(UGameplayAbility* Ability, const FHitResult& FirstHit, TSubclassOf<UGameplayEffect> DamageEffect)
{
	UAbilitySystemComponent* Source = IsValid(Ability) ? Ability->GetAbilitySystemComponentFromActorInfo() : nullptr;

	if (!IsValid(Source) || !FirstHit.bBlockingHit)
	{
		return;
	}

	const TSharedRef<const FBulletUpgrades> Upgrades = MakeShared<FBulletUpgrades>(*Source);

	if (!Upgrades->HasAny())
	{
		return;
	}

	FBullet Bullet(Upgrades, Source, Ability->GetAvatarActorFromActorInfo(), Ability->MakeOutgoingGameplayEffectSpec(DamageEffect));
	Bullet.Direction = (FirstHit.TraceEnd - FirstHit.TraceStart).GetSafeNormal();

	ReachHit(Bullet, FirstHit, true);
}
