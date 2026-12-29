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

/* $Header: /CounterStrike/ABSTRACT.CPP 1     3/03/97 10:24a Joe_bostic $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : ABSTRACT.CPP                                                 *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : 01/26/95                                                     *
 *                                                                                             *
 *                  Last Update : July 10, 1996 [JLB]                                          *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 *   AbstractClass::Debug_Dump -- Display debug information to mono screen.                    *
 *   AbstractClass::Distance -- Determines distance to target.                                 *
 *   AbstractTypeClass::AbstractTypeClass -- Constructor for abstract type objects.            *
 *   AbstractTypeClass::Coord_Fixup -- Performs custom adjustments to location coordinate.     *
 *   AbstractTypeClass::Full_Name -- Returns the full name (number) of this object type.       *
 *   AbstractTypeClass::Get_Ownable -- Fetch the ownable bits for this object.                 *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#include "always.h"

#include "abstract.h"

#include "_rtti.h"
#include "coord.h"
#include "crc.h"
#include "globals.h"
#include "savestream.h"
#include "scenario.h"
#include "swizzle.h"
#include "vector.h"

#include <cassert>

AbstractClass::AbstractClass(void) :
	ID(-1),
	Dirty(false)
{
}


AbstractClass::~AbstractClass(void)
{
}


int AbstractClass::What_Am_I(void) const
{
	return(RTTI);
}


int AbstractClass::Fetch_ID(void) const
{
	return(ID);
}


void AbstractClass::Create_ID(void)
{
	ID = (Scen == NULL ? 0 : Scen->Get_Unique_ID());
}


bool AbstractClass::Save(SaveStreamClass & stream, bool cleardirty)
{
	return(Save_Members(stream, cleardirty));
}


bool AbstractClass::Load(SaveStreamClass & stream)
{
	return(Load_Members(stream));
}


bool AbstractClass::Save_Members(SaveStreamClass & stream, bool cleardirty)
{
	SwizzleIDType id = Swizzler.ID_Of(this);
	stream.Serialize(id);
	Serialize(stream);
	if (!stream.Was_Error() && cleardirty) {
		Dirty = false;
	}
	return(!stream.Was_Error());
}


bool AbstractClass::Load_Members(SaveStreamClass & stream)
{
	SwizzleIDType id = 0;
	stream.Serialize(id);
	if (stream.Was_Error()) {
		return(false);
	}
	Swizzle_Here_I_Am(id, this);

	char const * const outertype = stream.Context_Type();
	SwizzleIDType const outerid = stream.Context_ID();
	stream.Set_Context(typeid(*this).name(), id);
	Serialize(stream);
	// Serialize can load other objects, so restore the context.
	stream.Set_Context(outertype, outerid);

	return(!stream.Was_Error());
}


void AbstractClass::Post_Load(void)
{
}


void AbstractClass::Serialize(SaveStreamClass & stream)
{
	stream.Serialize(ID);
	stream.Serialize(Dirty);
}


void AbstractClass::Compute_CRC(CRCEngine & crc) const
{
	assert(this != NULL);

	crc(ID);
}


bool AbstractClass::Is_Inactive(void) const
{
	assert(this != NULL);

	return(true);
}


bool AbstractClass::Is_Techno(void) const
{
	return(::Dynamic_Cast<TechnoClass const *>(this) != NULL);
}


void AbstractClass::Init(void)
{
	assert(this != NULL);
}


void AbstractClass::Detach(AbstractClass const * target, bool all)
{
	assert(this != NULL);

}


HousesType AbstractClass::Owner(void) const
{
	assert(this != NULL);

	return(HOUSE_NONE);
}


HouseClass *AbstractClass::Owner_HouseClass(void) const
{
	assert(this != NULL);

	return(NULL);
}


int AbstractClass::Fetch_Heap_ID(void) const
{
	assert(this != NULL);

	return(0);
}


/***********************************************************************************************
 * ObjectClass::Center_Coord -- Fetches the center coordinate for the object.                  *
 *                                                                                             *
 *    This routine will return the center coordinate for the object. The center coordinate is  *
 *    typically the coordinate recorded in the object structure. Exceptions to this include    *
 *    the trees and other terrain elements.                                                    *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  Returns the coordinate that is considered the center point of this object.         *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/21/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
Coord AbstractClass::Center_Coord(void) const
{
	assert(this != NULL);

	return(COORD_NONE);
}


Coord AbstractClass::Destination_Coord(void) const
{
	assert(this != NULL);

	return(Center_Coord());
}


bool AbstractClass::On_Ground(void) const
{
	return(false);
}


bool AbstractClass::In_Air(void) const
{
	return(false);
}


TargetKindType AbstractClass::Target_Kind(void) const
{
	return(TARGET_KIND_LAND);
}


Coord AbstractClass::As_Coord(void) const
{
	assert(this != NULL);

	return(Center_Coord());
}


void AbstractClass::AI(void)
{
	assert(this != NULL);
}
