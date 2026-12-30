/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "point.h"

template<class T> class DynamicVectorClass;
class WeaponTypeClass;


extern DynamicVectorClass<WeaponTypeClass *> Weapons;

struct WeaponDataStruct {
	WeaponTypeClass * Weapon;

	// Forward, sideways and up, in leptons.
	TPoint3D<int> FireFLH;

	// Leptons from the FireFLH point to the muzzle.
	int BarrelLength;

	// Added to the height of the muzzle, in leptons.
	int BarrelThickness;

	template<typename S>
	void Serialize(S & stream)
	{
		stream.Serialize(Weapon);
		stream.Serialize(FireFLH);
		stream.Serialize(BarrelLength);
		stream.Serialize(BarrelThickness);
	}
};
