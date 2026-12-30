/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2025 Electronic Arts Inc.
 * Copyright 2026 OpenTS contributors
 *
 * Contains material derived from Electronic Arts source code.
 * Modified by OpenTS contributors, 2026.
 * EA's GPLv3 Section 7 additional terms and supplemental warranty
 * disclaimers apply; see LICENSE.md.
 ******************************************************************************/

#pragma once

#include "coord.h"

template<class T> class DynamicVectorClass;

class SpotLightClass
{
	public:
		SpotLightClass(Coord pos, int size);
		~SpotLightClass(void);

		void Set_Radius(int radius) {Radius=radius;}
		void AI(void);
		void Draw_It(void);

		static void One_Time(void);
		static void Update_All(void);
		static void Clear_All(void);
		static void Draw_All(void);

		enum {
			SPOTLIGHT_RADIUS_STEP = 8,
			SPOTLIGHT_MAX_RADIUS = 80,
			SPOTLIGHT_SURFACE_COUNT = 64,
			SPOTLIGHT_EXTRA_SURFACE_COUNT = 10,
		};

	private:
		Coord Position;

		// Below 80, the light grows and disappears. 80 to 89 select a circle of fixed size.
		int Radius;

		// From 0 to 64.
		int Size;
};


extern DynamicVectorClass<SpotLightClass *> SpotLights;
