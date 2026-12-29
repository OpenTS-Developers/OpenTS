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

#include "stringid.h"
#include "theater.hh"

class CCINIClass;


class TheaterClass
{
	public:
		TheaterClass(char const * name, bool listed = true);
		~TheaterClass(void);

		char const * Name(void) const {return(IniName);}

		bool Read_INI(CCINIClass const & ini);

		static TheaterType From_Name(char const * name);
		static TheaterClass * Find_Or_Make(char const * name);
		static TheaterClass const & As_Reference(TheaterType theater);

		static void One_Time(void);
		static void Clear(void);

	public:
		TStringID<24> IniName;

		TStringID<16> Root;
		TStringID<16> IsoRoot;
		TStringID<8> Suffix;
		TStringID<8> MMSuffix;

		// Second letter in the names of the artwork, or 0.
		char ImageLetter;

		bool IsArctic;

		bool IsIceGrowth;

		float LowRadarBrightness;
		float HighRadarBrightness;
};
