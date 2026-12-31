/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "coord.h"
#include "rgb.h"
#include "stage.h"

template<class T> class DynamicVectorClass;

class LaserDrawClass : public StageClass
{
	public:
		LaserDrawClass(Coord start, Coord end, int zadjust,
			RGBClass inner_color, RGBClass outer_color, RGBClass outer_spread,
			int duration, bool blinks, bool fades, float start_intensity, float end_intensity);
		~LaserDrawClass(void);

		void Draw_It(void);
		void AI(void);

		static void Update_All(void);
		static void All_Clear(void);
		static void Draw_All(void);

	public:
		Coord Start;
		Coord End;

		// In pixels, added to the depth at Start.
		int ZAdjust;

		RGBClass InnerColor;

		RGBClass OuterColor;

		RGBClass OuterSpread;

		// In frames.
		int Duration;

		// Only drawn every second frame.
		bool Blinks;

		// True while it is hidden.
		bool BlinkState;

		bool Fades;

		// 0 to 1. Only used if Fades is set.
		float StartIntensity;
		float EndIntensity;

		static DynamicVectorClass<LaserDrawClass *> LaserDraws;
};
