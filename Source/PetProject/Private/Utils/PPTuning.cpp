#include "Utils/PPTuning.h"

namespace PPTuning
{
	TAutoConsoleVariable<float> CVarRicochetMax(TEXT("pp.Ricochet.MaxRicochets"), -1.0f, TEXT("How many times a bullet bounces off walls. Negative: the value from the asset."), ECVF_Cheat);
	TAutoConsoleVariable<float> CVarRicochetDamage(TEXT("pp.Ricochet.DamageMultiplier"), -1.0f, TEXT("Damage is multiplied by it after every ricochet. Negative: the value from the asset."), ECVF_Cheat);
	TAutoConsoleVariable<float> CVarPenetratorDamage(TEXT("pp.Penetrator.DamageMultiplier"), -1.0f, TEXT("Damage is multiplied by it after every enemy the bullet goes through, 0 turns penetration off. Negative: the value from the asset."), ECVF_Cheat);
	TAutoConsoleVariable<float> CVarVolatileExplosions(TEXT("pp.Volatile.ExplosionsPerBullet"), -1.0f, TEXT("How many times one bullet can explode. Negative: the value from the asset."), ECVF_Cheat);
	TAutoConsoleVariable<float> CVarVolatileDamage(TEXT("pp.Volatile.DamageMultiplier"), -1.0f, TEXT("Explosion damage relative to the base damage of the weapon. Negative: the value from the asset."), ECVF_Cheat);
	TAutoConsoleVariable<float> CVarVolatileRadius(TEXT("pp.Volatile.Radius"), -1.0f, TEXT("Explosion radius in centimeters. Negative: the value from the asset."), ECVF_Cheat);
	TAutoConsoleVariable<float> CVarSplitterBullets(TEXT("pp.Splitter.Bullets"), -1.0f, TEXT("How many smaller bullets appear on an enemy hit. Negative: the value from the asset."), ECVF_Cheat);
	TAutoConsoleVariable<float> CVarSplitterDamage(TEXT("pp.Splitter.DamageMultiplier"), -1.0f, TEXT("Damage of a smaller bullet relative to the base damage of the weapon. Negative: the value from the asset."), ECVF_Cheat);
	TAutoConsoleVariable<float> CVarSplitterAngle(TEXT("pp.Splitter.Angle"), -1.0f, TEXT("The smaller bullets fly from -Angle to Angle degrees. Negative: the value from the asset."), ECVF_Cheat);
	TAutoConsoleVariable<float> CVarSplitterSize(TEXT("pp.Splitter.BulletSize"), -1.0f, TEXT("Size of the smaller bullet tracer relative to the usual one. Negative: the value from the asset."), ECVF_Cheat);
	TAutoConsoleVariable<float> CVarOverclockBonus(TEXT("pp.Overclock.FireRateBonus"), -1.0f, TEXT("Fire rate bonus of one stack, 0.05 is 5%. Negative: the value from the asset."), ECVF_Cheat);
	TAutoConsoleVariable<float> CVarOverclockMaxStacks(TEXT("pp.Overclock.MaxStacks"), -1.0f, TEXT("Maximum number of stacks. Negative: the value from the asset."), ECVF_Cheat);
	TAutoConsoleVariable<float> CVarOverclockTimePerStack(TEXT("pp.Overclock.TimePerStack"), -1.0f, TEXT("Seconds of shooting for one stack. Negative: the value from the asset."), ECVF_Cheat);
	TAutoConsoleVariable<float> CVarOverclockMaxShotInterval(TEXT("pp.Overclock.MaxShotInterval"), -1.0f, TEXT("A longer pause between shots is not counted as shooting, seconds. Negative: the value from the asset."), ECVF_Cheat);
	TAutoConsoleVariable<float> CVarOverclockReloadGraceTime(TEXT("pp.Overclock.ReloadGraceTime"), -1.0f, TEXT("Seconds after a reload to press the fire button again without losing the stacks. Negative: the value from the asset."), ECVF_Cheat);
	TAutoConsoleVariable<float> CVarWeightCommon(TEXT("pp.Upgrades.Weight.Common"), -1.0f, TEXT("How often common upgrades are offered. Negative: the value from the asset."), ECVF_Cheat);
	TAutoConsoleVariable<float> CVarWeightRare(TEXT("pp.Upgrades.Weight.Rare"), -1.0f, TEXT("How often rare upgrades are offered. Negative: the value from the asset."), ECVF_Cheat);
	TAutoConsoleVariable<float> CVarWeightEpic(TEXT("pp.Upgrades.Weight.Epic"), -1.0f, TEXT("How often epic upgrades are offered. Negative: the value from the asset."), ECVF_Cheat);
	TAutoConsoleVariable<float> CVarWeightLegendary(TEXT("pp.Upgrades.Weight.Legendary"), -1.0f, TEXT("How often legendary upgrades are offered. Negative: the value from the asset."), ECVF_Cheat);

	TAutoConsoleVariable<float> CVarWeaponDamageScale(TEXT("pp.Weapon.DamageScale"), 1.0f, TEXT("Multiplies the damage of bullets and explosions."), ECVF_Cheat);
	TAutoConsoleVariable<float> CVarWeaponFireRateScale(TEXT("pp.Weapon.FireRateScale"), 1.0f, TEXT("Multiplies the fire rate."), ECVF_Cheat);

	TAutoConsoleVariable<int32> CVarSpawnerEnabled(TEXT("pp.Spawner.Enabled"), 1, TEXT("0 stops spawning enemies."), ECVF_Cheat);
	TAutoConsoleVariable<float> CVarSpawnerPeriod(TEXT("pp.Spawner.Period"), 2.0f, TEXT("Seconds between spawns."), ECVF_Cheat);
	TAutoConsoleVariable<int32> CVarSpawnerCount(TEXT("pp.Spawner.Count"), 2, TEXT("How many enemies appear every period."), ECVF_Cheat);
	TAutoConsoleVariable<int32> CVarSpawnerMaxAlive(TEXT("pp.Spawner.MaxAlive"), 40, TEXT("No new enemies while this many are alive. 0: no limit."), ECVF_Cheat);
	TAutoConsoleVariable<int32> CVarSpawnerEnemiesPerLevel(TEXT("pp.Spawner.EnemiesPerLevel"), 20, TEXT("The enemy level grows by 1 after this many spawned enemies. 0: never."), ECVF_Cheat);
	TAutoConsoleVariable<float> CVarSpawnerMaxDistance(TEXT("pp.Spawner.MaxDistance"), 5000.0f, TEXT("Enemies appear not farther than this from the player, centimeters."), ECVF_Cheat);
	TAutoConsoleVariable<float> CVarSpawnerScreenMargin(TEXT("pp.Spawner.ScreenMargin"), 250.0f, TEXT("Enemies appear at least this far from the edge of the screen, centimeters."), ECVF_Cheat);
	TAutoConsoleVariable<float> CVarEnemyBaseHealth(TEXT("pp.Enemy.BaseHealth"), -1.0f, TEXT("Health of a level 1 enemy. Negative: the value from the asset."), ECVF_Cheat);
	TAutoConsoleVariable<float> CVarEnemyHealthPerLevel(TEXT("pp.Enemy.HealthPerLevel"), 20.0f, TEXT("The fixed number in the formula: bonus health = HealthPerLevel * LevelMultiplier * (level - 1)."), ECVF_Cheat);
	TAutoConsoleVariable<float> CVarEnemyLevelMultiplier(TEXT("pp.Enemy.LevelMultiplier"), 1.0f, TEXT("The level multiplier in the formula: bonus health = HealthPerLevel * LevelMultiplier * (level - 1)."), ECVF_Cheat);

	TAutoConsoleVariable<int32> CVarAnimProcedural(TEXT("pp.Anim.Procedural"), 1, TEXT("0 shows the player clips as they are."), ECVF_Cheat);
	TAutoConsoleVariable<float> CVarAnimMaxStride(TEXT("pp.Anim.MaxStride"), 1.3f, TEXT("How much longer the steps of the player can get, the rest of the speed is made by faster steps."), ECVF_Cheat);
	TAutoConsoleVariable<float> CVarAnimTurnAngle(TEXT("pp.Anim.TurnAngle"), 60.0f, TEXT("The standing player steps around when the aim is this far from the feet direction, degrees."), ECVF_Cheat);
	TAutoConsoleVariable<float> CVarAnimLean(TEXT("pp.Anim.Lean"), 6.0f, TEXT("How much the player leans when starting, stopping and changing direction, degrees."), ECVF_Cheat);
	TAutoConsoleVariable<float> CVarAnimRecoil(TEXT("pp.Anim.Recoil"), 4.0f, TEXT("How far a shot pushes the rifle back, centimeters."), ECVF_Cheat);

	float Get(const TAutoConsoleVariable<float>& Variable, float AssetValue)
	{
		const float Value = Variable.GetValueOnGameThread();
		return Value >= 0.0f ? Value : AssetValue;
	}
}
