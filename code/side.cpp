/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "side.h"

#include "builtype.h"
#include "ccini.h"
#include "crc.h"
#include "findmake.h"
#include "globals.h"
#include "infatype.h"
#include "savestream.h"
#include "sun.h"
#include "tracker.h"
#include "unittype.h"


SideClass::SideClass(char const * ininame) :
	BASECLASS(ininame),
	Houses(),
	RegularPowerPlant(NULL),
	AdvancedPowerPlant(NULL),
	PowerTurbine(NULL),
	HunterSeeker(NULL),
	AIWallTowers(),
	AIBaseDefenseCoefficient(1.0),
	AIWallDefense(0.0),
	AIWallDefenseCoefficient(0.0),
	IsAIBuildsWalls(true),
	AIBaseDefensePlaceholders(2),
	IsAIBaseDefensesWithWalls(false),
	ScreenTextColor(SCREEN_TEXT_DEFAULT_COLOR),
	Crew(NULL),
	Engineer(NULL),
	Technician(NULL),
	Disguise(NULL),
	SurvivorDivisor(-1)
{
	Create_ID();
	Sides.Add(this);

	int position = Sides.ID(this);
	// The first two sides are GDI and Nod. They get different defaults.
	if (position == 0) {
		AIBaseDefensePlaceholders = 3;
	} else if (position == 1) {
		IsAIBaseDefensesWithWalls = true;
	}
}


SideClass::~SideClass(void)
{
	Detach_This_From_All(this);
	Sides.Delete(this);
}


SideType SideClass::From_Name(char const * name)
{
	for (int classid = 0; classid < Sides.Count(); classid++) {
		if (stricmp(Sides[classid]->Name(), name) == 0) {
			return((SideType)classid);
		}
	}

	return(SIDE_NONE);
}


void SideClass::Compute_CRC(CRCEngine & crc) const
{
	BASECLASS::Compute_CRC(crc);
	crc(Houses.Count());
	for (int i = 0; i < Houses.Count(); i++) {
		crc(Houses[i]);
	}
	if (RegularPowerPlant != NULL) crc(RegularPowerPlant->Fetch_ID());
	if (AdvancedPowerPlant != NULL) crc(AdvancedPowerPlant->Fetch_ID());
	if (PowerTurbine != NULL) crc(PowerTurbine->Fetch_ID());
	if (HunterSeeker != NULL) crc(HunterSeeker->Fetch_ID());
	crc(AIWallTowers.Count());
	for (int i = 0; i < AIWallTowers.Count(); i++) {
		if (AIWallTowers[i] != NULL) crc(AIWallTowers[i]->Fetch_ID());
	}
	crc(AIBaseDefenseCoefficient);
	crc(AIWallDefense);
	crc(AIWallDefenseCoefficient);
	crc(IsAIBuildsWalls);
	crc(AIBaseDefensePlaceholders);
	crc(IsAIBaseDefensesWithWalls);
	if (Crew != NULL) crc(Crew->Fetch_ID());
	if (Engineer != NULL) crc(Engineer->Fetch_ID());
	if (Technician != NULL) crc(Technician->Fetch_ID());
	if (Disguise != NULL) crc(Disguise->Fetch_ID());
	crc(SurvivorDivisor);
}


bool SideClass::Read_INI(CCINIClass const & ini)
{
	if (!ini.Is_Present(Name())) {
		return(false);
	}

	RegularPowerPlant = TGet_Class(ini, Name(), "RegularPowerPlant", RegularPowerPlant);
	AdvancedPowerPlant = TGet_Class(ini, Name(), "AdvancedPowerPlant", AdvancedPowerPlant);
	PowerTurbine = TGet_Class(ini, Name(), "PowerTurbine", PowerTurbine);
	HunterSeeker = TGet_Class(ini, Name(), "HunterSeeker", HunterSeeker);
	AIWallTowers = TGet_TypeList<BuildingTypeClass>(ini, Name(), "AIWallTowers", AIWallTowers);
	AIBaseDefenseCoefficient = ini.Get_Float(Name(), "AIBaseDefenseCoefficient", AIBaseDefenseCoefficient);
	AIWallDefense = ini.Get_Float(Name(), "AIWallDefense", AIWallDefense);
	AIWallDefenseCoefficient = ini.Get_Float(Name(), "AIWallDefenseCoefficient", AIWallDefenseCoefficient);
	IsAIBuildsWalls = ini.Get_Bool(Name(), "AIBuildsWalls", IsAIBuildsWalls);
	AIBaseDefensePlaceholders = ini.Get_Int(Name(), "AIBaseDefensePlaceholders", AIBaseDefensePlaceholders);
	IsAIBaseDefensesWithWalls = ini.Get_Bool(Name(), "AIBaseDefensesWithWalls", IsAIBaseDefensesWithWalls);
	ScreenTextColor = ini.Get_RGBClass(Name(), "ScreenTextColor", ScreenTextColor);
	Crew = TGet_Class(ini, Name(), "Crew", Crew);
	Engineer = TGet_Class(ini, Name(), "Engineer", Engineer);
	Technician = TGet_Class(ini, Name(), "Technician", Technician);
	Disguise = TGet_Class(ini, Name(), "Disguise", Disguise);
	SurvivorDivisor = ini.Get_Int(Name(), "SurvivorDivisor", SurvivorDivisor);

	return(true);
}


ClassID SideClass::Class_ID(void) const
{
	return(ClassID_SideClass);
}


void SideClass::Serialize(SaveStreamClass & stream)
{
	BASECLASS::Serialize(stream);

	stream.Serialize(Houses);
	stream.Serialize(RegularPowerPlant);
	stream.Serialize(AdvancedPowerPlant);
	stream.Serialize(PowerTurbine);
	stream.Serialize(HunterSeeker);
	stream.Serialize(AIWallTowers);
	stream.Serialize(AIBaseDefenseCoefficient);
	stream.Serialize(AIWallDefense);
	stream.Serialize(AIWallDefenseCoefficient);
	stream.Serialize(IsAIBuildsWalls);
	stream.Serialize(AIBaseDefensePlaceholders);
	stream.Serialize(IsAIBaseDefensesWithWalls);
	stream.Serialize(ScreenTextColor);
	stream.Serialize(Crew);
	stream.Serialize(Engineer);
	stream.Serialize(Technician);
	stream.Serialize(Disguise);
	stream.Serialize(SurvivorDivisor);
}
