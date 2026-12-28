// Fill out your copyright notice in the Description page of Project Settings.

#include "Actors/PPEnemySpawner.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "Attributes/PPRogueSet.h"
#include "Controllers/PPAIController.h"
#include "ConvexVolume.h"
#include "Engine/LocalPlayer.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "NavigationSystem.h"
#include "SceneView.h"
#include "Utils/PPTuning.h"

DEFINE_LOG_CATEGORY_STATIC(LogPPSpawner, Log, All);

namespace
{
	constexpr int32 LocationAttempts = 40;
}

APPEnemySpawner::APPEnemySpawner()
{
	PrimaryActorTick.bCanEverTick = true;

	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
}

float APPEnemySpawner::GetBonusHealth(int32 Level)
{
	const float LevelMultiplier = PPTuning::CVarEnemyLevelMultiplier.GetValueOnGameThread() * (Level - 1);
	return FMath::Max(PPTuning::CVarEnemyHealthPerLevel.GetValueOnGameThread() * LevelMultiplier, 0.0f);
}

void APPEnemySpawner::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (PPTuning::CVarSpawnerEnabled.GetValueOnGameThread() <= 0 || EnemyClasses.IsEmpty())
	{
		return;
	}

	TimeSinceSpawn += DeltaSeconds;

	// The period is read every frame, so a change in the console works at once
	if (TimeSinceSpawn < PPTuning::CVarSpawnerPeriod.GetValueOnGameThread())
	{
		return;
	}

	APlayerController* Controller = GetWorld()->GetFirstPlayerController();
	APawn* PlayerPawn = IsValid(Controller) ? Controller->GetPawn() : nullptr;

	if (!IsValid(PlayerPawn))
	{
		return;
	}

	TimeSinceSpawn = 0.0f;
	AliveEnemies.RemoveAll([](const APawn* Enemy) { return !IsValid(Enemy); });

	const int32 MaxAlive = PPTuning::CVarSpawnerMaxAlive.GetValueOnGameThread();
	const int32 Count = PPTuning::CVarSpawnerCount.GetValueOnGameThread();

	for (int32 Index = 0; Index < Count; ++Index)
	{
		if (MaxAlive > 0 && AliveEnemies.Num() >= MaxAlive)
		{
			break;
		}

		if (SpawnEnemy(Controller, PlayerPawn))
		{
			CountSpawnedEnemy();
		}
	}
}

bool APPEnemySpawner::SpawnEnemy(APlayerController* Controller, APawn* PlayerPawn)
{
	const TSubclassOf<APawn> EnemyClass = EnemyClasses[FMath::RandHelper(EnemyClasses.Num())];
	FVector Location;

	if (!IsValid(EnemyClass) || !FindSpawnLocation(Controller, PlayerPawn, Location))
	{
		UE_LOG(LogPPSpawner, Warning, TEXT("No place outside of the screen to spawn an enemy"));
		return false;
	}

	Location.Z += EnemyClass->GetDefaultObject<APawn>()->GetDefaultHalfHeight();

	const FRotator Rotation(0.0f, (PlayerPawn->GetActorLocation() - Location).Rotation().Yaw, 0.0f);
	APawn* Enemy = GetWorld()->SpawnActor<APawn>(EnemyClass, Location, Rotation);

	if (!IsValid(Enemy))
	{
		return false;
	}

	ApplyLevel(Enemy);

	// The enemy is too far to see the player, without a target it would stand still
	if (APPAIController* EnemyController = Enemy->GetController<APPAIController>())
	{
		EnemyController->Target = PlayerPawn;
	}

	AliveEnemies.Add(Enemy);
	return true;
}

bool APPEnemySpawner::FindSpawnLocation(const APlayerController* Controller, const APawn* PlayerPawn, FVector& OutLocation) const
{
	const UNavigationSystemV1* Navigation = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
	const ULocalPlayer* LocalPlayer = Controller->GetLocalPlayer();
	FSceneViewProjectionData Projection;

	if (!IsValid(Navigation) || !IsValid(LocalPlayer) || !LocalPlayer->GetProjectionData(LocalPlayer->ViewportClient->Viewport, Projection))
	{
		return false;
	}

	FConvexVolume Screen;
	GetViewFrustumBounds(Screen, Projection.ComputeViewProjectionMatrix(), false);

	const float Radius = PPTuning::CVarSpawnerMaxDistance.GetValueOnGameThread();
	const float Margin = PPTuning::CVarSpawnerScreenMargin.GetValueOnGameThread();

	for (int32 Attempt = 0; Attempt < LocationAttempts; ++Attempt)
	{
		FNavLocation Point;

		if (Navigation->GetRandomReachablePointInRadius(PlayerPawn->GetActorLocation(), Radius, Point) && !Screen.IntersectSphere(Point.Location, Margin))
		{
			OutLocation = Point.Location;
			return true;
		}
	}

	return false;
}

void APPEnemySpawner::ApplyLevel(APawn* Enemy) const
{
	UAbilitySystemComponent* AbilitySystem = UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(Enemy);

	if (!IsValid(AbilitySystem) || !AbilitySystem->HasAttributeSetForAttribute(UPPRogueSet::GetMaxHealthAttribute()))
	{
		return;
	}

	// The start stats are already applied in BeginPlay of the enemy
	const float BaseHealth = PPTuning::Get(PPTuning::CVarEnemyBaseHealth, AbilitySystem->GetNumericAttribute(UPPRogueSet::GetMaxHealthAttribute()));
	const float Health = FMath::Max(BaseHealth + GetBonusHealth(EnemyLevel), 1.0f);

	AbilitySystem->SetNumericAttributeBase(UPPRogueSet::GetLevelAttribute(), EnemyLevel);
	AbilitySystem->SetNumericAttributeBase(UPPRogueSet::GetMaxHealthAttribute(), Health);
	AbilitySystem->SetNumericAttributeBase(UPPRogueSet::GetHealthAttribute(), Health);

	UE_LOG(LogPPSpawner, Verbose, TEXT("%s: level %d, health %.0f, at %s"), *Enemy->GetName(), EnemyLevel,
		AbilitySystem->GetNumericAttribute(UPPRogueSet::GetHealthAttribute()), *Enemy->GetActorLocation().ToCompactString());
}

void APPEnemySpawner::CountSpawnedEnemy()
{
	++SpawnedOnLevel;

	const int32 EnemiesPerLevel = PPTuning::CVarSpawnerEnemiesPerLevel.GetValueOnGameThread();

	// Zero turns the growth off
	if (EnemiesPerLevel > 0 && SpawnedOnLevel >= EnemiesPerLevel)
	{
		SpawnedOnLevel = 0;
		++EnemyLevel;

		UE_LOG(LogPPSpawner, Log, TEXT("Enemy level %d, bonus health %.0f"), EnemyLevel, GetBonusHealth(EnemyLevel));
	}
}
