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

#include "_warhead.h"

#include "vector.h"
#include "warhead.h"

/***************************************************************************
**	This is the warhead data object array.
*/
DynamicVectorClass<WarheadTypeClass *> Warheads;


/// <summary>
/// Creates the warhead if it doesn't exist. WarheadTypeClass::From_Name returns NULL instead.
/// </summary>
WarheadType Warhead_From_Name(char const * name)
{
	if (name != NULL && stricmp(name, "<none>") != 0 && stricmp(name, "none") != 0) {
		for (int index = WARHEAD_FIRST; index < Warheads.Count(); index++) {
			if (stricmp(name, Warheads[index]->Name()) == 0) {
				return(WarheadType(index));
			}
		}
		WarheadTypeClass *ptr = new WarheadTypeClass(name);
		return(WarheadType(Warheads.ID(ptr)));

	}
	return(WARHEAD_NONE);
}


char const * Warhead_Name(WarheadType warhead)
{
	if (warhead == WARHEAD_NONE || (unsigned)warhead >= (unsigned)Warheads.Count()) return(NULL);

	return(Warheads[warhead]->Name());
}
