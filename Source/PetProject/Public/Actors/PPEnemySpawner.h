// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PPEnemySpawner.generated.h"

class APawn;
class APlayerController;

/**
 * Keeps adding enemies outside of the player's screen, a fixed number every period, without waves.
 * After a certain number of spawned enemies the enemy level grows and new enemies get more health.
 * All the values are pp.Spawner.* and pp.Enemy.* console variables, see PPTuning.
 */
UCLASS()
class PETPROJECT_API APPEnemySpawner : public AActor
{
	GENERATED_BODY()

public:
	APPEnemySpawner();

	virtual void Tick(float DeltaSeconds) override;

	/** Level of the next spawned enemy, starts from 1 */
	UFUNCTION(BlueprintPure, Category = "Spawner")
	int32 GetEnemyLevel() const { return EnemyLevel; }

	/** Added to the base health of an enemy: fixed health * level multiplier. Nothing is added on level 1. */
	static float GetBonusHealth(int32 Level);

protected:
	/** A random one is taken for every spawn */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawner")
	TArray<TSubclassOf<APawn>> EnemyClasses;

private:
	/** Returns false if there was no place for the enemy */
	bool SpawnEnemy(APlayerController* Controller, APawn* PlayerPawn);

	/** A point on the navmesh the player can be reached from, outside of the screen */
	bool FindSpawnLocation(const APlayerController* Controller, const APawn* PlayerPawn, FVector& OutLocation) const;

	void ApplyLevel(APawn* Enemy) const;
	void CountSpawnedEnemy();

	UPROPERTY(Transient)
	TArray<TObjectPtr<APawn>> AliveEnemies;

	int32 EnemyLevel = 1;
	int32 SpawnedOnLevel = 0;
	float TimeSinceSpawn = 0.0f;
};
