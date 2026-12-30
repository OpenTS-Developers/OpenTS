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

#include "audio/audiohandle.h"


class SaveStreamClass;
#include "win.h"

class ShapeSet;

class IonStormClass
{
	public:
		static void Init(void);
		static bool Save(SaveStreamClass & stream);
		static bool Load(SaveStreamClass & stream);

		static void Serialize(SaveStreamClass & stream);

		static void Do_Screen_Static(int shapenum);
		static void Lightning_Bolt(Cell cell);
		static void Set_Ion_Storm_Active(bool active);
		static bool Is_Ion_Storm_Active(void);
		static void Ion_Storm_Begin(int duration, int warning=0);
		static void Ion_Storm_End(void);
		static void AI(void);
		static void Apply_Secondary_Effect(bool do_static);

		static void Stop_Audio(void);

		static void Restart_Audio(void);

	private:
		static void Start_Audio(bool instant);
		static void End_Audio(void);

		static bool IsActive;

		static int StartFrame;

		// In game frames. -1 if the storm doesn't end by itself.
		static int Duration;

		// Game frames until the storm starts, or 0.
		static int Deferment;

		static ShapeSet const * StaticShape;

		static AudioHandle StormSound;
		// False if the sound file is missing. Then the IONSTORM theme plays.
		static bool UsesStormSound;
};
