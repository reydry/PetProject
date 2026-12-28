#pragma once

#include "CoreMinimal.h"
#include "HAL/IConsoleManager.h"

/** Console variables to tune weapon upgrades, enemies and the player animation in the running game. A negative value keeps the one from the asset. */
namespace PPTuning
{
	extern TAutoConsoleVariable<float> CVarRicochetMax;
	extern TAutoConsoleVariable<float> CVarRicochetDamage;

	extern TAutoConsoleVariable<float> CVarPenetratorDamage;

	extern TAutoConsoleVariable<float> CVarVolatileExplosions;
	extern TAutoConsoleVariable<float> CVarVolatileDamage;
	extern TAutoConsoleVariable<float> CVarVolatileRadius;

	extern TAutoConsoleVariable<float> CVarSplitterBullets;
	extern TAutoConsoleVariable<float> CVarSplitterDamage;
	extern TAutoConsoleVariable<float> CVarSplitterAngle;
	extern TAutoConsoleVariable<float> CVarSplitterSize;

	extern TAutoConsoleVariable<float> CVarOverclockBonus;
	extern TAutoConsoleVariable<float> CVarOverclockMaxStacks;
	extern TAutoConsoleVariable<float> CVarOverclockTimePerStack;
	extern TAutoConsoleVariable<float> CVarOverclockMaxShotInterval;
	extern TAutoConsoleVariable<float> CVarOverclockReloadGraceTime;

	extern TAutoConsoleVariable<float> CVarWeightCommon;
	extern TAutoConsoleVariable<float> CVarWeightRare;
	extern TAutoConsoleVariable<float> CVarWeightEpic;
	extern TAutoConsoleVariable<float> CVarWeightLegendary;

	// These two multiply the values from the assets, 1 by default
	extern TAutoConsoleVariable<float> CVarWeaponDamageScale;
	extern TAutoConsoleVariable<float> CVarWeaponFireRateScale;

	// Endless enemies of the corridor level, see APPEnemySpawner
	extern TAutoConsoleVariable<int32> CVarSpawnerEnabled;
	extern TAutoConsoleVariable<float> CVarSpawnerPeriod;
	extern TAutoConsoleVariable<int32> CVarSpawnerCount;
	extern TAutoConsoleVariable<int32> CVarSpawnerMaxAlive;
	extern TAutoConsoleVariable<int32> CVarSpawnerEnemiesPerLevel;
	extern TAutoConsoleVariable<float> CVarSpawnerMaxDistance;
	extern TAutoConsoleVariable<float> CVarSpawnerScreenMargin;
	extern TAutoConsoleVariable<float> CVarEnemyBaseHealth;
	extern TAutoConsoleVariable<float> CVarEnemyHealthPerLevel;
	extern TAutoConsoleVariable<float> CVarEnemyLevelMultiplier;

	// Procedural animation of the player, see UPPPlayerAnimInstance
	extern TAutoConsoleVariable<int32> CVarAnimProcedural;
	extern TAutoConsoleVariable<float> CVarAnimMaxStride;
	extern TAutoConsoleVariable<float> CVarAnimTurnAngle;
	extern TAutoConsoleVariable<float> CVarAnimLean;
	extern TAutoConsoleVariable<float> CVarAnimRecoil;

	float Get(const TAutoConsoleVariable<float>& Variable, float AssetValue);
}
