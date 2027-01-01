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


void TubeClass::Serialize(SaveStreamClass & stream)
{
	BASECLASS::Serialize(stream);

	stream.Serialize(Enter);
	stream.Serialize(Exit);
	stream.Serialize(EnterDir);
	stream.Serialize(Dirs);
}


/// <summary>
/// Deletes tubes without a tunnel at their entrance and stores the new numbers in the cells.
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


void TubeClass::Read_INI(CCINIClass const & ini)
{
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
/// The entrance doesn't count as part of the tube, but the exit does.
/// </summary>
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


void TubeClass::Add_Direction(FacingType dir)
{
	Dirs.push_back(dir);

	Exit = Adjacent_Cell(Exit, dir);
}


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


RTTIType TubeClass::Fetch_RTTI(void) const
{
	return(RTTI_TUBE);
}


ClassID TubeClass::Class_ID(void) const
{
	return(ClassID_TubeClass);
}
