/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "tiberium.h"

#include "_map.h"
#include "animtype.h"
#include "astar.h"
#include "ccini.h"
#include "cell.h"
#include "dbgprint.h"
#include "findmake.h"
#include "globals.h"
#include "incdec.h"
#include "overtype.h"
#include "priority.h"
#include "savestream.h"
#include "scenario.h"
#include "sun.h"
#include "swizzle.h"
#include "tracker.h"

#include <algorithm>
#include <optional>

#define MAX_SPREAD_DELAY	50
#define MAX_GROWTH_DELAY	50
#define MAX_GROWTH_STAGE	11

DynamicVectorClass<TiberiumClass *> Tiberiums;


TiberiumClass::TiberiumClass(char const * ininame) :
	BASECLASS(ininame),
	HeapID(TIBERIUM_NONE),
	SpreadPercentage(0.1),
	GrowthPercentage(0.1),
	SpreadDelay(0),
	GrowthDelay(0),
	CreditValue(0),
	Power(0),
	Color(0),
	Debris(),
	Overlay(NULL),
	FrameCount(0),
	Variety(0),
	RampVariety(0),
	SpreadCount(0),
	SpreadQueue(NULL),
	SpreadState(NULL),
	SpreadTimer(),
	GrowthCount(0),
	GrowthQueue(NULL),
	GrowthState(NULL),
	GrowthTimer(),
	DamageToInfantry(-1)
{
	HeapID = (TiberiumType)Tiberiums.Count();
	Tiberiums.Add(this);
	Debris.Clear();
	AbstractTypePtrTracker.Add(this);
}


TiberiumClass::~TiberiumClass(void)
{
	Detach_This_From_All(this);
	AbstractTypePtrTracker.Delete(this);
	Tiberiums.Delete(this);

	Clear_Spread();
	Clear_Growth();
}


bool TiberiumClass::Read_INI(CCINIClass const & ini)
{
	if (BASECLASS::Read_INI(ini)) {

		SpreadDelay = ini.Get_Int(IniName, "Spread", SpreadDelay);
		SpreadPercentage = ini.Get_Float(IniName, "SpreadPercentage", SpreadPercentage);
		GrowthDelay = ini.Get_Int(IniName, "Growth", GrowthDelay);
		GrowthPercentage = ini.Get_Float(IniName, "GrowthPercentage", GrowthPercentage);
		CreditValue = ini.Get_Int(IniName, "Value", CreditValue);
		Power = ini.Get_Int(IniName, "Power", Power);
		Color = ini.Get_Scheme_Index(IniName, "Color", Color);
		Debris = TGet_TypeList<AnimTypeClass>(ini, IniName, "Debris", Debris);
		DamageToInfantry = ini.Get_Int(IniName, "DamageToInfantry", DamageToInfantry);

		switch (ini.Get_Int(IniName, "Image", -1)) {
			case -1:
				break;

			case 2:
				Overlay = OverlayTypes[OVERLAY_LARGE_TIBERIUM01];
				RampVariety = 0;
				FrameCount = 12;
				Variety = 12;
				break;

			case 3:
				Overlay = OverlayTypes[OVERLAY_TIBERIUM2_01];
				RampVariety = 8;
				FrameCount = 12;
				Variety = 12;
				break;

			case 4:
				Overlay = OverlayTypes[OVERLAY_TIBERIUM3_01];
				RampVariety = 8;
				FrameCount = 12;
				Variety = 12;
				break;

			case 1:
			default:
				Overlay = OverlayTypes[OVERLAY_TIBERIUM01];
				RampVariety = 8;
				FrameCount = 12;
				Variety = 12;
				break;
		}

		return(true);
	}
	return(false);
}


/// <summary>
/// Returns null if there are already TIBERIUM_COUNT other types.
/// </summary>
TiberiumClass * TiberiumClass::Find_Or_Make(char const * name)
{
	if (Tiberiums.Count() < TIBERIUM_COUNT) {
		return(TFind_Or_Make<TiberiumClass>(name, Tiberiums));
	}

	for (int index = 0; index < Tiberiums.Count(); index++) {
		if (stricmp(Tiberiums[index]->IniName, name) == 0) {
			return(Tiberiums[index]);
		}
	}

	DebugString("[Tiberiums] %s skipped: only %d types fit.\n", name, TIBERIUM_COUNT);
	return(NULL);
}


void TiberiumClass::Compute_CRC(CRCEngine & crc) const
{
	BASECLASS::Compute_CRC(crc);
	crc((int)HeapID);
	crc(SpreadDelay);
	crc(SpreadPercentage);
	crc(GrowthDelay);
	crc(GrowthPercentage);
	crc(CreditValue);
	crc(Power);
	crc(Color);
	crc(Debris.Count());
	for (int i = 0; i < Debris.Count(); i++) {
		if (Debris[i] != NULL) crc(Debris[i]->Fetch_ID());
	}
	if (Overlay != NULL) crc(Overlay->Fetch_ID());
	crc(FrameCount);
	crc(Variety);
	crc(RampVariety);
	crc(SpreadCount);
	crc(SpreadQueue.Count());
	if (SpreadState != NULL) {
		for (int i = 0; i < Map_Cell_Count(); i++) {
			crc(SpreadState[i]);
		}
	}
	crc((int)SpreadTimer);
	crc(GrowthCount);
	crc(GrowthQueue.Count());
	if (GrowthState != NULL) {
		for (int i = 0; i < Map_Cell_Count(); i++) {
			crc(GrowthState[i]);
		}
	}
	crc((int)GrowthTimer);
	crc(DamageToInfantry);
}


ClassID TiberiumClass::Class_ID(void) const
{
	return(ClassID_TiberiumClass);
}


bool TiberiumClass::Load(SaveStreamClass & stream)
{
	Clear_Spread();
	Clear_Growth();

	return(Load_Members(stream));
}


static void Serialize_Cell_Flags(SaveStreamClass & stream, bool * & flags)
{
	bool present = (flags != NULL);
	stream.Serialize(present);
	if (!present || stream.Was_Error()) {
		return;
	}

	if (stream.Is_Loading()) {
		delete [] flags;
		flags = new bool [Map_Cell_Count()];
	}
	stream.Serialize_Bytes(flags, Map_Cell_Count());
}


void TiberiumClass::Serialize(SaveStreamClass & stream)
{
	BASECLASS::Serialize(stream);

	stream.Serialize(HeapID);
	stream.Serialize(SpreadDelay);
	stream.Serialize(SpreadPercentage);
	stream.Serialize(GrowthDelay);
	stream.Serialize(GrowthPercentage);
	stream.Serialize(CreditValue);
	stream.Serialize(Power);
	stream.Serialize(Color);
	stream.Serialize(Debris);
	stream.Serialize(Overlay);
	stream.Serialize(FrameCount);
	stream.Serialize(Variety);
	stream.Serialize(RampVariety);
	stream.Serialize(SpreadCount);
	stream.Serialize(SpreadQueue);
	Serialize_Cell_Flags(stream, SpreadState);
	stream.Serialize(SpreadTimer);
	stream.Serialize(GrowthCount);
	stream.Serialize(GrowthQueue);
	Serialize_Cell_Flags(stream, GrowthState);
	stream.Serialize(GrowthTimer);
	stream.Serialize(DamageToInfantry);
}


void TiberiumClass::Detach(AbstractClass const * target, bool all)
{
	for (int i = Debris.Count() -1; i >= 0; i--) {
		if (Debris[i] == target) {
			Debris.Delete_Index(i);
		}
	}

	if (Overlay == target) {
		Overlay = NULL;
	}
}


void TiberiumClass::Tiberium_Spread(void)
{
	if (Scen->IsTibGrowth) {
		for (int i = 0; i < Tiberiums.Count(); i++) {
			if (!Tiberiums[i]->SpreadTimer) {
				Tiberiums[i]->Spread_AI();
				Tiberiums[i]->SpreadTimer = Tiberiums[i]->SpreadDelay;
			}
		}
	}
}


void TiberiumClass::Init_Tiberium_Spread_System(void)
{
	for (int i = 0; i < Tiberiums.Count(); i++)	{
		Tiberiums[i]->Init_Spread();
	}
}


void TiberiumClass::Deinit_Tiberium_Spread_System(void)
{
	for (int i = 0; i < Tiberiums.Count(); i++)	{
		Tiberiums[i]->Clear_Spread();
	}
}


void TiberiumClass::Spread_AI(void)
{
	if (SpreadQueue.Count() && SpreadPercentage > 0.00001) {

		int count = std::min(25, std::max(5, (int)(SpreadQueue.Count() * SpreadPercentage)));
		count = (abs(Scen->RandomNumber()) % count) + 1;

		if (SpreadQueue.Count() > Map_Cell_Count() - 20) {
			Recalc_Spread();
		}

		int index = 0;
		std::optional<CellNode> node = SpreadQueue.Extract_Min();

		while (index < count && node) {
			CellClass * cellptr = &Map[node->Element];
			int possible_spreads = 0;

			if (!cellptr->Can_Tiberium_Spread()) {
				SpreadState[Map_Cell_Index(cellptr->CellID)] = false;

				if (index < count) {
					node = SpreadQueue.Extract_Min();
				}
				continue;
			}

			for (FacingType facing = FACING_N; facing < FACING_COUNT; facing++) {
				CellClass & adjacent = cellptr->Adjacent_Cell(facing);
				if (adjacent.Can_Tiberium_Germinate(NULL)) {
					possible_spreads++;
				}
			}

			if (possible_spreads != 0) {
				cellptr->Spread_Tiberium();
				index++;

				if (possible_spreads > 1) {
					SpreadQueue.Insert(CellNode(cellptr->CellID, 0.0f));
					SpreadCount++;
					SpreadState[Map_Cell_Index(cellptr->CellID)] = true;
				}
			} else {
				SpreadState[Map_Cell_Index(cellptr->CellID)] = false;
			}

			if (index < count) {
				node = SpreadQueue.Extract_Min();
			}
		}
	}
}


void TiberiumClass::Init_Spread(void)
{
	Clear_Spread();

	SpreadState = new bool [Map_Cell_Count()];
	SpreadQueue.Reserve(Map_Cell_Count());

	Recalc_Spread();
}


void TiberiumClass::Recalc_Spread(void)
{
	SpreadCount = 0;
	SpreadQueue.Clear();

	for (int i = Map_Cell_Count() - 1; i >= 0; i--) {
		SpreadState[i] = false;
	}

	Map.Reset_Iterator();
	CellClass * iter = Map.Iterate();
	while (iter) {

		if (iter->Tiberium_Type_Here() == HeapID && iter->Can_Tiberium_Spread()) {
			SpreadQueue.Insert(CellNode(iter->CellID, 0.0f));
			SpreadCount++;
			SpreadState[Map_Cell_Index(iter->CellID)] = true;
		}

		iter = Map.Iterate();
	}
}


void TiberiumClass::Clear_Spread(void)
{
	SpreadQueue.Clear();

	if (SpreadState) {
		delete [] SpreadState;
		SpreadState = NULL;
	}

	SpreadCount = 0;
}


void TiberiumClass::Clear_Spread_State(Cell const & cell)
{
	int cellindex = Map_Cell_Index(cell);
	for (int i = 0; i < Tiberiums.Count(); i++) {
		Tiberiums[i]->SpreadState[cellindex] = false;
	}
}


void TiberiumClass::Queue_Spread(Cell const & cell)
{
	int cellindex = Map_Cell_Index(cell);
	if (Map[cell].Can_Tiberium_Spread() && !SpreadState[cellindex]) {

		if (SpreadCount >= Map_Cell_Count() - 20) {
			Recalc_Spread();
		}

		SpreadQueue.Insert(CellNode(cell, float(Frame + abs(Scen->RandomNumber()) % MAX_SPREAD_DELAY)));
		SpreadCount++;
		SpreadState[Map_Cell_Index(cell)] = true;
	}
}


void TiberiumClass::Tiberium_Growth(void)
{
	if (Scen->IsTibGrowth) {
		for (int i = 0; i < Tiberiums.Count(); i++) {
			if (!Tiberiums[i]->GrowthTimer) {
				Tiberiums[i]->Growth_AI();
				Tiberiums[i]->GrowthTimer = Tiberiums[i]->GrowthDelay * (Scen->Special.IsTGrowth ? 0.3 : 1.0);
			}
		}
	}
}


void TiberiumClass::Init_Tiberium_Growth_System(void)
{
	for (int i = 0; i < Tiberiums.Count(); i++)	{
		Tiberiums[i]->Init_Growth();
	}
}


void TiberiumClass::Deinit_Tiberium_Growth_System(void)
{
	for (int i = 0; i < Tiberiums.Count(); i++)	{
		Tiberiums[i]->Clear_Growth();
	}
}


void TiberiumClass::Growth_AI(void)
{
	if (GrowthQueue.Count() && GrowthPercentage > 0.00001) {

		int count = std::min(50, std::max(5, (int)(GrowthQueue.Count() * GrowthPercentage)));
		count = (abs(Scen->RandomNumber()) % count) + 1;

		if (GrowthQueue.Count() > Map_Cell_Count() - 2 * count) {
			Recalc_Growth();
		}

		int index = 0;
		std::optional<CellNode> node = GrowthQueue.Extract_Min();

		while (index < count && node) {
			CellClass * cellptr = &Map[node->Element];

			if (cellptr->Tiberium_Type_Here() == HeapID) {
				cellptr->Grow_Tiberium();

				if (cellptr->OverlayData < MAX_GROWTH_STAGE) {
					float score = float(Frame + abs(Scen->RandomNumber() % MAX_GROWTH_DELAY));
					GrowthState[Map_Cell_Index(node->Element)] = true;
					GrowthQueue.Insert(CellNode(node->Element, score));
					GrowthCount++;
					Queue_Spread(node->Element);
				} else {
					GrowthState[Map_Cell_Index(node->Element)] = false;
				}
			} else {
				GrowthState[Map_Cell_Index(node->Element)] = false;
			}

			index++;
			if (index < count) {
				node = GrowthQueue.Extract_Min();
			}
		}
	}
}


void TiberiumClass::Init_Growth(void)
{
	Clear_Growth();

	GrowthState = new bool [Map_Cell_Count()];
	GrowthQueue.Reserve(Map_Cell_Count());

	Recalc_Growth();
}


void TiberiumClass::Recalc_Growth(void)
{
	GrowthCount = 0;
	GrowthQueue.Clear();

	for (int i = Map_Cell_Count() - 1; i >= 0; i--) {
		GrowthState[i] = false;
	}

	Map.Reset_Iterator();
	CellClass * iter = Map.Iterate();
	while (iter) {
		if (iter->Tiberium_Type_Here() == HeapID && iter->Can_Tiberium_Grow()) {
			GrowthQueue.Insert(CellNode(iter->CellID, 0.0f));
			GrowthCount++;
			GrowthState[Map_Cell_Index(iter->CellID)] = true;
		}
		iter = Map.Iterate();
	}
}


void TiberiumClass::Clear_Growth(void)
{
	GrowthQueue.Clear();

	if (GrowthState) {
		delete [] GrowthState;
		GrowthState = NULL;
	}

	GrowthCount = 0;
}


void TiberiumClass::Queue_Growth(Cell const & cell)
{
	int cellindex = Map_Cell_Index(cell);
	if (Map[cell].OverlayData < MAX_GROWTH_STAGE && !GrowthState[cellindex]) {

		if (GrowthCount > Map_Cell_Count() - 10) {
			Recalc_Growth();
		}

		GrowthQueue.Insert(CellNode(cell, float(Frame + abs(Scen->RandomNumber()) % MAX_GROWTH_DELAY)));
		GrowthCount++;
		GrowthState[cellindex] = true;
	}
}


void TiberiumClass::Post_Load_Game(void)
{
	// nothing
}


int TiberiumClass::Damage_To_Infantry(void) const
{
	return DamageToInfantry != -1 ? DamageToInfantry : std::max(1, Power / 10);
}
