/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "ini.h"
#include "wdtnet.h"

#include <cstdio>

using namespace WorldDominationTour;


Map::Map(int id) :
	ID(id)
{
	//nothing
}


Map::~Map(void)
{
	for (Territory * territory : Territories) {
		delete territory;
	}
}


/// <summary>
/// Adds all territories in the section, despite the name.
/// </summary>
void Map::Add_Territory(const char * name, INIClass const & ini, const char * section, int side, MSEngine & engine, ConvertClass * drawer, MS_ANIM_LIST * anims, Point2D const & pos)
{
	char entry[32];
	char buffer[64];
	char fname[64];

	for (int i = 0; i < MAX_WDT_TERRITORIES; i++) {
		sprintf(entry, "Territory%02d", i);
		sprintf(fname, "%s%02d.shp", name, i + 1);	// The files are numbered from 1.
		if (ini.Get_String(section, entry, 0, buffer, sizeof(buffer)) > 0) {
			Territories.Add(new Territory(i, fname, ini, buffer, side, engine, drawer, anims, pos));
		}
	}
}
