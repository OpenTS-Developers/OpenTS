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


#include "always.h"

#include "quarry.h"

#include "win.h"


/***************************************************************************
**	Type of quarry to search out and attack. These values are used for team
**	attack missions.
*/
char const * const QuarryName[QUARRY_COUNT] = {
	"N/A",
	"Anything",
	"Buildings - any",
	"Harvesters",
	"Infantry",
	"Vehicles - any",
	"Factories",
	"Base Defenses",
	"Base Threats",
	"Power Facilities",
};



QuarryType Quarry_From_Name(char const * name)
{
	//if (name) {
		for (int quarry = QUARRY_FIRST; quarry < QUARRY_COUNT; quarry++) {
			if (stricmp(name, QuarryName[quarry]) == 0) {
				return(QuarryType(quarry));
			}
		}
	//}
	return(QUARRY_NONE);
}


char const * Name_From_Quarry(QuarryType quarry)
{
	//if ((unsigned)quarry < QUARRY_COUNT) {
		return(QuarryName[quarry]);
	//}
	//return("None");
}
