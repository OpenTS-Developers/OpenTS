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

/* $Header: /CounterStrike/FACING.CPP 1     3/03/97 10:24a Joe_bostic $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : FACING.CPP                                                   *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : 03/21/95                                                     *
 *                                                                                             *
 *                  Last Update : March 21, 1995 [JLB]                                         *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 *   FacingClass::FacingClass -- Default constructor for the facing class.                     *
 *   FacingClass::Rotation_Adjust -- Perform a rotation adjustment to current facing.          *
 *   FacingClass::Set_Current -- Sets the current rotation value.                              *
 *   FacingClass::Set_Desired -- Sets the desired facing  value.                               *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#include "always.h"

#include "facing.h"

#include "syncrechook.h"

#include <algorithm>
#include <intrin.h>


/***********************************************************************************************
 * FacingClass::FacingClass -- Default constructor for the facing class.                       *
 *                                                                                             *
 *    This default constructor merely sets the desired and current facing values to be the     *
 *    same (North).                                                                            *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   03/21/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
FacingClass::FacingClass(void) :
	DesiredFacing(DIR_N),
	StartFacing(DIR_N),
	ROT(DIR_N)
{
}


FacingClass::FacingClass(int rate) :
	DesiredFacing(DIR_N),
	StartFacing(DIR_N),
	ROT(DIR_N)
{
	Set_ROT(rate);
}


/***********************************************************************************************
 * FacingClass::Set_Desired -- Sets the desired facing  value.                                 *
 *                                                                                             *
 *    This routine is used to set the desired facing value without altering the current        *
 *    facing setting. Typical use of this routine is when a vehicle needs to face a            *
 *    direction, but currently isn't facing the correct direction. After this routine is       *
 *    called, it is presumed that subsequent calls to Rotation_Adjust() will result in the     *
 *    eventual alignment of the current facing.                                                *
 *                                                                                             *
 * INPUT:   facing   -- The new facing to assign to the desired value.                         *
 *                                                                                             *
 * OUTPUT:  bool; Did the desired facing value actually change by this routine call?           *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   03/21/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
bool FacingClass::Set_Desired(DirType const & facing)
{
	if (DesiredFacing != facing) {
		StartFacing = Current();
		DesiredFacing = facing;

		if (ROT.Facing > 0) {
			RotationTimer = abs(Turn_Arc()) / ROT.Facing;
		}
		return(true);
	}
	return(false);
}


/// <summary>
/// Changes the direction at once, without a rotation. Returns false if it already was this one.
/// </summary>
bool FacingClass::Set(DirType const & facing)
{
	Sync_Record_Facing(facing, (unsigned)(uintptr_t)_ReturnAddress());

	if (Current() != facing) {
		DesiredFacing = facing;
		StartFacing = facing;
		RotationTimer = 0;
		return(true);
	}

	RotationTimer = 0;
	return(false);
}


DirType FacingClass::Current(void) const
{
	if (Is_Rotating()) {
		short diff = Turn_Arc();
		short rot = abs(diff) / ROT.Facing;
		DirType dir = DesiredFacing;

		if (rot > 0) {
			dir.Facing -= RotationTimer * (diff / rot);
		}
		return(dir);
	}
	return(DesiredFacing);
}


DirType FacingClass::Desired(void) const
{
	return(DesiredFacing);
}


bool FacingClass::Is_Rotating(void) const
{
	return(ROT.Facing > 0 && RotationTimer);
}


bool FacingClass::Is_Rotating_CW(void) const
{
	if (Is_Rotating()) {
		return(Turn_Arc() > 0);
	}
	return(false);
}


bool FacingClass::Is_Rotating_CCW(void) const
{
	if (Is_Rotating()) {
		return(Turn_Arc() < 0);
	}
	return(false);
}


DirType FacingClass::Difference(void)
{
	return(Desired() - Current());
}


DirType FacingClass::Difference(DirType const & facing)
{
	return(facing - Current());
}


// In 1/256 of a turn per frame, up to just under half a turn.
void FacingClass::Set_ROT(int rate)
{
	ROT.From_Dir256((Dir256)std::min(rate, DIR_S - 1));
}
