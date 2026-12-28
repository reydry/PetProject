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

	float Get(const TAutoConsoleVariable<float>& Variable, float AssetValue)
	{
		const float Value = Variable.GetValueOnGameThread();
		return Value >= 0.0f ? Value : AssetValue;
	}
}
