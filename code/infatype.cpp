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

/* $Header: /CounterStrike/IDATA.CPP 3     3/16/97 10:16p Joe_b $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : IDATA.CPP                                                    *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : August 15, 1994                                              *
 *                                                                                             *
 *                  Last Update : July 19, 1996 [JLB]                                          *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 *   InfantryTypeClass::As_Reference -- Fetches a reference to the infantry type specified.    *
 *   InfantryTypeClass::Create_And_Place -- Creates and places infantry object onto the map.   *
 *   InfantryTypeClass::Create_One_Of -- Creates an infantry object.                           *
 *   InfantryTypeClass::Display -- Displays a generic infantry object.                         *
 *   InfantryTypeClass::From_Name -- Converts an ASCII name into an infantry type number.      *
 *   InfantryTypeClass::Full_Name -- Fetches the full name text number.                        *
 *   InfantryTypeClass::Get_Cameo_Data -- Fetches the small cameo shape for sidebar strip.     *
 *   InfantryTypeClass::InfantryTypeClass -- Constructor for infantry type class objects.      *
 *   InfantryTypeClass::Init_Heap -- Initialize the infantry type class heap.                  *
 *   InfantryTypeClass::Occupy_List -- Returns with default infantry occupation list.          *
 *   InfantryTypeClass::One_Time -- Performs any one time processing for infantry system.      *
 *   InfantryTypeClass::Prep_For_Add -- Prepares the scenario editor for adding of infantry obj*
 *   InfantryTypeClass::Read_INI -- Fetches infantry override values from the INI database.    *
 *   InfantryTypeClass::operator delete -- Frees an infantry type class object.                *
 *   InfantryTypeClass::operator new -- Allocate an infanty type class object.                 *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#include "always.h"

#include "infatype.h"

#include "_map.h"
#include "_rules.h"
#include "cell.h"
#include "findmake.h"
#include "globals.h"
#include "infantry.h"
#include "mouse.h"
#include "rules.h"
#include "savestream.h"
#include "sun.h"
#include "tracker.h"

#include <cstdio>

/***********************************************************************************************
 * InfantryTypeClass::InfantryTypeClass -- Constructor for infantry type class objects.        *
 *                                                                                             *
 *    This routine will construct the infantry type objects. It is use to create the static    *
 *    infantry types that are used to give each of the infantry objects their characteristics. *
 *                                                                                             *
 * INPUT:   see below...                                                                       *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/24/1994 JLB : Created.                                                                 *
 *   02/16/1996 JLB : Greatly simplified.                                                      *
 *=============================================================================================*/
InfantryTypeClass::InfantryTypeClass(char const * ininame) :
	BASECLASS(ininame, SPEED_FOOT),
	IsCrawling(true),
	IsCapture(false),
	IsFearless(false),
	IsFraidyCat(false),
	IsCivilian(false),
	IsBomber(false),
	IsCyborg(false),
	IsTiberiumProof(false),
	IsEngineer(false),
	IsDisguised(false),
	IsAgent(false),
	IsThief(false),
	IsVehicleThief(false),
	IsDoggie(false),
	IsJumpJet(false),
	IsWebImmune(false),
	HeapID(INFANTRY_NONE),
	Pip(PIP_GREEN),
	DoControls(NULL),
	FireLaunch(false),
	ProneLaunch(false),
	VoiceComment()
{
	Create_ID();
	InfantryTypes.Add(this);
	HeapID = (InfantryType)InfantryTypes.ID(this);

	DoInfoStruct * control = new DoInfoStruct[DO_COUNT];
	for (int i = 0; i < DO_COUNT; i++) {
		control[i].Frame = 0;
		control[i].Count = 0;
		control[i].Jump = 0;
		control[i].Facing = FACING_NONE;
	}
	DoControls = control;

	/*
	**	Forced infantry overrides from the default.
	*/
	Rotation = FACING_COUNT;
	IsRadarVisible = false;
	IsCrushable = true;
	IsScanner = true;
	IsRepairable = false;
	IsCrew = false;
}


InfantryTypeClass::~InfantryTypeClass(void)
{
	Detach_This_From_All(this);
	InfantryTypes.Delete(this);
	delete [] (DoInfoStruct *)DoControls;
	DoControls = NULL;
}


/***********************************************************************************************
 * InfantryTypeClass::Create_One_Of -- Creates an infantry object.                             *
 *                                                                                             *
 *    This creates an infantry object, but does not attempt to place it on the map. It is      *
 *    typically used by the scenario editor when an object is needed, but the location has     *
 *    not yet been specified for where it should appear on the map.                            *
 *                                                                                             *
 * INPUT:   house -- The owner of the infantry object.                                         *
 *                                                                                             *
 * OUTPUT:  Returns with a pointer to the created infantry object. If an object could not be   *
 *          created, then NULL is returned.                                                    *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/24/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
ObjectClass * InfantryTypeClass::Create_One_Of(HouseClass * house) const
{
	return(new InfantryClass(this, house));
}


/***********************************************************************************************
 * InfantryTypeClass::Create_And_Place -- Creates and places infantry object onto the map.     *
 *                                                                                             *
 *    This routine is used by the scenario editor to create and place an infantry object onto  *
 *    the map at the location specified.                                                       *
 *                                                                                             *
 * INPUT:   cell     -- The cell location to place the infantry object at.                     *
 *                                                                                             *
 *          house    -- The owner of the infantry object.                                      *
 *                                                                                             *
 * OUTPUT:  bool; Was the infantry object successfully created and placed at the location      *
 *                specified?                                                                   *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/24/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
bool InfantryTypeClass::Create_And_Place(Cell const & cell, HouseClass * house) const
{
	InfantryClass * i = new InfantryClass(this, house);
	if (i != NULL) {
		Coord cell_coord = cell;
		Coord coord = Map[cell_coord].Closest_Free_Spot(cell_coord);
		if (coord != COORD_NONE) {
			return(i->Unlimbo(coord, DIR_E));
		} else {
			delete i;
		}
	}
	return(false);
}


/***********************************************************************************************
 * InfantryTypeClass::Occupy_List -- Returns with default infantry occupation list.            *
 *                                                                                             *
 *    This routine will return with a cell offset occupation list for a generic infantry       *
 *    object. This is typically just a single cell since infantry are never bigger than one    *
 *    cell and this routine presumes the infantry is located in the center of the cell.        *
 *                                                                                             *
 * INPUT:   placement   -- Is this for placement legality checking only? The normal condition  *
 *                         is for marking occupation flags.                                    *
 *                                                                                             *
 * OUTPUT:  Returns with a cell offset list for the infantry object as if it were located      *
 *          in the center of a cell.                                                           *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/24/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
Cell const * InfantryTypeClass::Occupy_List(bool) const
{
	static Cell const _list[] = {Cell(0, 0), REFRESH_EOL};

	return(&_list[0]);
}


/***********************************************************************************************
 * InfantryTypeClass::From_Name -- Converts an ASCII name into an infantry type number.        *
 *                                                                                             *
 *    This routine is used to convert the infantry ASCII name as specified into an infantry    *
 *    type number. This is called from the INI reader routine in the process if creating the   *
 *    infantry objects needed for the scenario.                                                *
 *                                                                                             *
 * INPUT:   name  -- The ASCII name to convert into an infantry type number.                   *
 *                                                                                             *
 * OUTPUT:  Returns with the infantry type number that corresponds to the infantry ASCII name  *
 *          specified. If no match could be found, then INFANTRY_NONE is returned.             *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   09/24/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
InfantryType InfantryTypeClass::From_Name(char const * name)
{
	if (name != NULL && strcmpi(name, "<none>") != 0 && strcmpi(name, "none") != 0) {
		for (int classid = INFANTRY_FIRST; classid < InfantryTypes.Count(); classid++) {
			if (stricmp(InfantryTypes[classid]->Name(), name) == 0) {
				return((InfantryType)classid);
			}
		}
	}
	return(INFANTRY_NONE);
}


char const * SequenceName[DO_COUNT] = {
	"Ready",
	"Guard",
	"Prone",
	"Walk",
	"FireUp",
	"Down",
	"Crawl",
	"Up",
	"FireProne",
	"Idle1",
	"Idle2",
	"Die1",
	"Die2",
	"Die3",
	"Die4",
	"Die5",
	"Hover",
	"Fly",
	"Tumble",
	"FireFly",
	"Struggle"
};


void InfantryTypeClass::Read_Sequence_INI(void)
{
	char seqname[32];

	if (ArtINI.Get_String(Graphic_Name(), "Sequence", "", seqname, sizeof(seqname)) > 0) {

		DoInfoStruct * control = (DoInfoStruct *)DoControls;

		for (int i = 0; i < DO_COUNT; i++) {
			char dostring[32];
			char facing[10] = {""};

			if (ArtINI.Get_String(seqname, SequenceName[i], "", dostring, sizeof(dostring)) > 0) {
				DoInfoStruct * doinfo = &control[i];

				sscanf(dostring, "%d,%d,%d,%s", &doinfo->Frame, &doinfo->Count, &doinfo->Jump, facing);
				if (strcmp("N", facing) == 0) {
					doinfo->Facing = FACING_N;
				} else if (strcmp("NE", facing) == 0) {
					doinfo->Facing = FACING_NE;
				} else if (strcmp("E", facing) == 0) {
					doinfo->Facing = FACING_E;
				} else if (strcmp("SE", facing) == 0) {
					doinfo->Facing = FACING_SE;
				} else if (strcmp("S", facing) == 0) {
					doinfo->Facing = FACING_S;
				} else if (strcmp("SW", facing) == 0) {
					doinfo->Facing = FACING_SW;
				} else if (strcmp("W", facing) == 0) {
					doinfo->Facing = FACING_W;
				} else if (strcmp("NW", facing) == 0) {
					doinfo->Facing = FACING_NW;
				}
			}
		}
	}
}


/***********************************************************************************************
 * InfantryTypeClass::Read_INI -- Fetches infantry override values from the INI database.      *
 *                                                                                             *
 *    This routine will retrieve the override values for this infantry type class object from  *
 *    the INI database specified.                                                              *
 *                                                                                             *
 * INPUT:   ini   -- Reference to the INI database to retrieve the data from.                  *
 *                                                                                             *
 * OUTPUT:  bool; Was the infantry section for this type found and data retrieved from it?     *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/19/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
bool InfantryTypeClass::Read_INI(CCINIClass const & ini)
{
	IsDamageSparks = false;

	if (BASECLASS::Read_INI(ini)) {
		Pip = ini.Get_PipEnum(Name(), "Pip", Pip);
		VoiceComment = ini.Get_VocType_List(ini, IniName, "VoiceComment", VoiceComment);
		IsCyborg = ini.Get_Bool(Name(), "Cyborg", IsCyborg);
		if (IsCyborg) IsDamageSparks = true;
		IsFearless = ini.Get_Bool(Name(), "Fearless", IsFearless);
		IsFraidyCat = ini.Get_Bool(Name(), "Fraidycat", IsFraidyCat);
		IsCapture = ini.Get_Bool(Name(), "Infiltrate", IsCapture);
		IsBomber = ini.Get_Bool(Name(), "C4", IsBomber);
		IsCivilian = ini.Get_Bool(Name(), "Civilian", IsCivilian);
		IsEngineer = ini.Get_Bool(Name(), "Engineer", IsEngineer);
		IsTiberiumProof = ini.Get_Bool(Name(), "TiberiumProof", IsTiberiumProof);
		IsDisguised = ini.Get_Bool(Name(), "Disguised", IsDisguised);
		IsAgent = ini.Get_Bool(Name(), "Agent", IsAgent);
		IsThief = ini.Get_Bool(Name(), "Thief", IsThief);
		IsVehicleThief = ini.Get_Bool(Name(), "VehicleThief", IsVehicleThief);
		IsDoggie = ini.Get_Bool(Name(), "Doggie", IsDoggie);
		IsJumpJet = ini.Get_Bool(Name(), "JumpJet", IsJumpJet);
		if (IsBomber) IsCapture = true;
		if (IsEngineer) IsCapture = true;
		IsWebImmune = ini.Get_Bool(Name(), "IsWebImmune", IsWebImmune);
		IsCrawling = ArtINI.Get_Bool(Graphic_Name(), "Crawls", IsCrawling);
		FireLaunch = ArtINI.Get_Int(Graphic_Name(), "FireUp", FireLaunch);
		ProneLaunch = ArtINI.Get_Int(Graphic_Name(), "FireProne", ProneLaunch);
		Read_Sequence_INI();
		return(true);
	}
	return(false);
}


Point3D InfantryTypeClass::Lepton_Dimensions(void) const
{
	return(Point3D(CELL_LEPTON_W / 3, CELL_LEPTON_H / 3, 200));
}


int InfantryTypeClass::Repair_Step(void) const
{
	return(Rule->IRepairStep);
}


int InfantryTypeClass::Repair_Cost(void) const
{
	return(0);
}


Coord const InfantryTypeClass::Coord_Fixup(Coord const & coord) const
{
	Coord fix = coord;
	if (fix.Z < Map.Get_Height_GL(fix)) {
		fix.Z = Map.Get_Height_GL(fix);
	}
	return(fix);
}


void InfantryTypeClass::Compute_CRC(CRCEngine & crc) const
{
	BASECLASS::Compute_CRC(crc);
	crc((int)HeapID);
	crc(Pip);
	for (int i = 0; i < DO_COUNT; i++) {
		crc(DoControls[i].Frame);
		crc(DoControls[i].Count);
		crc(DoControls[i].Jump);
		crc((int)DoControls[i].Facing);
	}
	crc(FireLaunch);
	crc(ProneLaunch);
	crc(IsCyborg);
	crc(IsFearless);
	crc(IsCrawling);
	crc(IsCapture);
	crc(IsFraidyCat);
	crc(IsTiberiumProof);
	crc(IsCivilian);
	crc(IsBomber);
	crc(IsEngineer);
	crc(IsDisguised);
	crc(IsAgent);
	crc(IsThief);
	crc(IsVehicleThief);
	crc(IsDoggie);
	crc(IsJumpJet);
	crc(IsWebImmune);
}


void InfantryTypeClass::Post_Load(void)
{
	BASECLASS::Post_Load();

	Fetch_Voxel_Image();
	Fetch_Normal_Image();
}


void InfantryTypeClass::Serialize(SaveStreamClass & stream)
{
	BASECLASS::Serialize(stream);

	stream.Serialize(HeapID);
	stream.Serialize(Pip);

	stream.Serialize_Bytes((void *)DoControls, sizeof(*DoControls) * DO_COUNT);

	stream.Serialize(FireLaunch);
	stream.Serialize(ProneLaunch);
	stream.Serialize(VoiceComment);
	stream.Serialize(IsCyborg);
	stream.Serialize(IsFearless);
	stream.Serialize(IsCrawling);
	stream.Serialize(IsCapture);
	stream.Serialize(IsFraidyCat);
	stream.Serialize(IsTiberiumProof);
	stream.Serialize(IsCivilian);
	stream.Serialize(IsBomber);
	stream.Serialize(IsEngineer);
	stream.Serialize(IsDisguised);
	stream.Serialize(IsAgent);
	stream.Serialize(IsThief);
	stream.Serialize(IsVehicleThief);
	stream.Serialize(IsDoggie);
	stream.Serialize(IsJumpJet);
	stream.Serialize(IsWebImmune);
}


ClassID InfantryTypeClass::Class_ID(void) const
{
	return(ClassID_InfantryTypeClass);
}


InfantryTypeClass * InfantryTypeClass::Find_Or_Make(char const * name)
{
	return(TFind_Or_Make<InfantryTypeClass>(name, InfantryTypes));
}


RTTIType InfantryTypeClass::Fetch_RTTI(void) const
{
	return(RTTI_INFANTRYTYPE);
}


int InfantryTypeClass::Fetch_Heap_ID(void) const
{
	return(HeapID);
}
