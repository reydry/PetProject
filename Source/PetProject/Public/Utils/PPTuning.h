#pragma once

#include "CoreMinimal.h"
#include "HAL/IConsoleManager.h"

/** Console variables to tune weapon upgrades in the running game. A negative value keeps the one from the asset. */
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

	float Get(const TAutoConsoleVariable<float>& Variable, float AssetValue);
}
