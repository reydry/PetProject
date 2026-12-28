#pragma once

#include "CoreMinimal.h"

/** The palette of the HUD, the hex values are sRGB */
namespace PPHUDColors
{
	inline FLinearColor FromHex(const TCHAR* Hex, float Opacity = 1.0f)
	{
		return FLinearColor::FromSRGBColor(FColor::FromHex(Hex)).CopyWithNewOpacity(Opacity);
	}

	inline FLinearColor TextMain() { return FromHex(TEXT("F3F1EA")); }
	inline FLinearColor TextDim() { return FromHex(TEXT("C3C7CC")); }
	inline FLinearColor HpLowText() { return FromHex(TEXT("FF7A5F")); }
	inline FLinearColor HpLowFill() { return FromHex(TEXT("FF5A3C")); }
	inline FLinearColor Ammo() { return FromHex(TEXT("FFC247")); }
	inline FLinearColor BadgeText() { return FromHex(TEXT("17191D")); }
	inline FLinearColor XpText() { return FromHex(TEXT("A9D9F1")); }
	inline FLinearColor Back() { return FromHex(TEXT("0A0C0F"), 0.75f); }
	inline FLinearColor Vignette() { return FromHex(TEXT("D63C26"), 0.6f); }
}
