/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "tube.h"

#include "_map.h"
#include "ccini.h"
#include "cell.h"
#include "coord.h"
#include "crc.h"
#include "globals.h"
#include "inline.h"
#include "savestream.h"
#include "tracker.h"

#include <cstdio>
#include <string>
#include <utility>
#include <vector>


char const * TubeClass::INI_NAME = "Tubes";


/// <summary>
/// Creates a tunnel and adds it to the tunnel list.
/// The tunnel starts out with no length at all -- it enters and leaves at the same cell
/// until directions are added to it. The cell it is entered from is stamped with this
/// tunnel's index so that anything standing there can find its way underground.
/// </summary>
/// <param name="cell">The cell that the tunnel is entered from.</param>
/// <param name="dir">The facing that the tunnel is entered by.</param>
TubeClass::TubeClass(Cell const &cell, FacingType dir) :
	Enter(cell),
	Exit(cell),
	EnterDir(dir)
{
	Create_ID();

	Tubes.Add(this);

	if (cell != Cell(0, 0)) {
		CellClass *cptr = &Map[cell];
		cptr->Tube = Tubes.ID(this);
	}
}


/// <summary>
/// Removes this tunnel from the game.
/// Everything that was holding on to this tunnel is told to let go of it, and the cell
/// the tunnel was entered from forgets about it as well.
/// </summary>
TubeClass::~TubeClass(void)
{
	Detach_This_From_All(this, true);

	CellClass *cptr = &Map[Enter];
	if (cptr) {
		if (cptr->Tube == Tubes.ID(this)) {
			cptr->Tube = -1;
		}
	}

	Tubes.Delete(this);
}


/// <summary>
/// Lists the members this tunnel carries.
/// </summary>
/// <param name="stream">The stream carrying the members.</param>
void TubeClass::Serialize(SaveStreamClass & stream)
{
	BASECLASS::Serialize(stream);

	stream.Serialize(Enter);
	stream.Serialize(Exit);
	stream.Serialize(EnterDir);
	stream.Serialize(Dirs);
	// INI_NAME -- a map file section name shared by every tunnel.
}


/// <summary>
/// Tidies up the tunnel list and renumbers it.
/// A tunnel whose entrance cell no longer holds a tunnel is discarded outright, and the
/// survivors are numbered in order so that every entrance cell points at the right one.
/// This routine is used before the tunnels are written out to a map file.
/// </summary>
void TubeClass::Assign_Tubes(void)
{
	int tube_count = Tubes.Count();
	int current_tube = -1;
	for (int index = 0; index < tube_count; index++) {
		TubeClass * tube = Tubes[index];
		CellClass * cptr = &Map[tube->Enter];

		if (!cptr->Has_Tunnel()) {
			delete tube;
			tube_count--;
			cptr->Tube = -1;
			index--;
		} else {
			cptr->Tube = ++current_tube;
		}
	}
}


/// <summary>
/// Writes all of the tunnels out to the map file.
/// Each tunnel becomes a single entry holding the cell it is entered from, the facing it
/// is entered by, the cell it comes out of, and the chain of directions that traces its
/// path underground. The tunnel list is tidied up first so that the indices written here
/// agree with the ones stamped into the cells.
/// </summary>
void TubeClass::Write_INI(CCINIClass & ini)
{
	char key[12];

	ini.Clear(INI_NAME);
	Assign_Tubes();

	for (int index = 0; index < Tubes.Count(); index++) {

		TubeClass * tube = Tubes[index];
		if (tube != NULL) {

			sprintf(key, "%d", index);
			std::string line = std::to_string(tube->Enter.X) + "," + std::to_string(tube->Enter.Y) + "," + std::to_string((int)tube->EnterDir)
				+ "," + std::to_string(tube->Exit.X) + "," + std::to_string(tube->Exit.Y);
			for (FacingType dir : tube->Dirs) {
				line += "," + std::to_string((int)dir);
			}
			line += "," + std::to_string((int)FACING_NONE);
			ini.Put_String(INI_NAME, key, line.c_str());
		}
	}
}


/// <summary>
/// Reads the tunnels in from the map file.
/// A tunnel is created for every entry with at least one step, and the cell it is entered
/// from is stamped with that tunnel's index. An entry with no steps, or with a step that is
/// not one of the eight facings, is skipped.
/// </summary>
void TubeClass::Read_INI(CCINIClass const & ini)
{
	// A field missing from a tunnel line reads as the fallback instead of being handed to atoi.
	auto field = [](char const * token, int fallback) {return(token != NULL ? atoi(token) : fallback);};

	int count = ini.Entry_Count(INI_NAME);

	for (int index = 0; index < count; index++) {

		char const * entry = ini.Get_Entry(INI_NAME, index);
		std::string line = ini.Get_String(INI_NAME, entry);

		Cell enter;
		enter.X = field(strtok(line.data(), ","), 0);
		enter.Y = field(strtok(NULL, ","), 0);
		FacingType enter_dir = (FacingType)field(strtok(NULL, ","), 0);
		Cell exit;
		exit.X = field(strtok(NULL, ","), 0);
		exit.Y = field(strtok(NULL, ","), 0);

		std::vector<FacingType> dirs;
		bool valid = true;
		for (int dir = field(strtok(NULL, ","), FACING_NONE); dir != FACING_NONE; dir = field(strtok(NULL, ","), FACING_NONE)) {
			if (dir < FACING_FIRST || dir >= FACING_COUNT) {
				valid = false;
				break;
			}
			dirs.push_back((FacingType)dir);
		}

		if (!valid || dirs.empty()) {
			continue;
		}

		TubeClass * tube = new TubeClass(Cell(0,0));
		tube->Enter = enter;
		tube->EnterDir = enter_dir;
		tube->Exit = exit;
		tube->Dirs = std::move(dirs);

		Map[tube->Enter].Tube = Tubes.ID(tube);
	}
}


/// <summary>
/// Is the specified cell clear of this tunnel?
/// The tunnel's path is traced from its entrance and the cell is checked against every
/// step along the way. The entrance cell itself does not count as being inside the
/// tunnel -- an object standing there is still above ground.
/// </summary>
/// <returns>bool; Is the cell outside of this tunnel?</returns>
bool TubeClass::Not_In_Tube(Cell const & cell) const
{
	Cell tubecell = Enter;

	if (tubecell == cell) {
		return(true);
	}

	for (FacingType dir : Dirs) {
		tubecell = Adjacent_Cell(tubecell, dir);
		if (tubecell == cell) {
			return(false);
		}
	}

	return(true);
}


/// <summary>
/// Extends this tunnel by one step.
/// The direction is appended to the path that traces the tunnel underground, and the
/// exit cell moves along with it. The map editor builds a tunnel up one step at a time
/// this way.
/// </summary>
/// <param name="dir">The direction to extend the tunnel in.</param>
void TubeClass::Add_Direction(FacingType dir)
{
	Dirs.push_back(dir);

	Exit = Adjacent_Cell(Exit, dir);
}


/// <summary>
/// Folds this tunnel's state into a running CRC.
/// The multiplayer sync check uses this to prove that every machine still agrees on
/// where the tunnels run.
/// </summary>
/// <param name="crc">The running CRC to fold this tunnel's state into.</param>
void TubeClass::Compute_CRC(CRCEngine & crc) const
{
	BASECLASS::Compute_CRC(crc);

	crc(Enter.X);
	crc(Enter.Y);
	crc(Exit.X);
	crc(Exit.Y);
	crc(EnterDir);
	crc((int)Dirs.size());
	for (FacingType dir : Dirs) {
		crc(dir);
	}
}


/// <summary>
/// Fetches the RTTI type of this object.
/// </summary>
/// <returns>Returns with RTTI_TUBE.</returns>
RTTIType TubeClass::Fetch_RTTI(void) const
{
	return(RTTI_TUBE);
}


ClassID TubeClass::Class_ID(void) const
{
	return(ClassID_TubeClass);
}
