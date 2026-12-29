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

/* $Header: /CounterStrike/WARHEAD.CPP 1     3/03/97 10:26a Joe_bostic $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : WARHEAD.CPP                                                  *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : 05/20/96                                                     *
 *                                                                                             *
 *                  Last Update : July 19, 1996 [JLB]                                          *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 *   WarheadTypeClass::As_Pointer -- Convert a warhead type number into a pointer.             *
 *   WarheadTypeClass::Read_INI -- Fetches the warhead data from the INI database.             *
 *   WarheadTypeClass::WarheadTypeClass -- Default constructor for warhead objects.            *
 *   WarheadTypeClass::operator delete -- Returns warhead object back to special memory pool.  *
 *   WarheadTypeClass::operator new -- Allocate a warhead object from the special heap.        *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#include "always.h"

#include "warhead.h"

#include "_warhead.h"
#include "animtype.h"
#include "ccini.h"
#include "findmake.h"
#include "globals.h"
#include "object.h"
#include "objtype.h"
#include "partsys.h"
#include "psystype.h"
#include "savestream.h"
#include "stimer.h"
#include "sun.h"
#include "swizzle.h"
#include "tracker.h"
#include "vector.h"


/***********************************************************************************************
 * WarheadTypeClass::WarheadTypeClass -- Default constructor for warhead objects.              *
 *                                                                                             *
 *    This default constructor for a warhead object will fill in all the default values        *
 *    for a warhead. It is presumed that these values will be normal unless specifically       *
 *    overridden by the INI database.                                                          *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/19/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
WarheadTypeClass::WarheadTypeClass(char const * ininame) :
	BASECLASS(ininame),
	Deform(0),
	InfantryModifier(1.0),
	VehicleModifier(1.0),
	AircraftModifier(1.0),
	BuildingModifier(1.0),
	TerrainModifier(1.0),
	ProneDamage(1.),
	DeformThreshhold(0),
	ExplosionSet(),
	SpreadFactor(1),
	CellSpread(-1.0),
	PercentAtMax(1.0),
	InfantryDeath(0),
	WebDuration(20 * TICKS_PER_SECOND),
	WebDurationVariation(25),
	WebRadius(2),
	LimpetFactor(0),
	Particle(NULL),
	IsWallDestroyer(false),
	IsWebby(false),
	IsWoodDestroyer(false),
	IsTiberiumDestroyer(false),
	IsSparky(false),
	IsFire(false),
	IsConventional(false),
	IsRocker(false),
	IsBright(false),
	IsEMEffect(false),
	IsVeinhole(false),
	MinDamage(-1),
	IsAffectsAllies(true),
	Scorch(),
	Crater(),
	CellAnimation(),
	CellAnim()
{
	Create_ID();

	Warheads.Add(this);
	AbstractTypePtrTracker.Add(this);
}


/// <summary>
/// Destructor for warhead objects.
/// This routine will break every link to this warhead before dropping it from the list of
/// warheads the game knows about.
/// </summary>
WarheadTypeClass::~WarheadTypeClass(void)
{
	Detach_This_From_All(this, true);
	Warheads.Delete(this);
	AbstractTypePtrTracker.Delete(this);
}


/***********************************************************************************************
 * WarheadTypeClass::Read_INI -- Fetches the warhead data from the INI database.               *
 *                                                                                             *
 *    Use this routine to retrieve the data specific to this warhead type class object from    *
 *    the INI database specified. Typical use of this is when processing the rules.ini         *
 *    file.                                                                                    *
 *                                                                                             *
 * INPUT:   ini   -- Reference to the INI database to fetch the values from.                   *
 *                                                                                             *
 * OUTPUT:  bool; Was the warhead entry found and the data retrieved?                          *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/19/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
bool WarheadTypeClass::Read_INI(CCINIClass const & ini)
{
	if (ini.Is_Present(IniName)) {
		SpreadFactor = ini.Get_Int(Name(), "Spread", SpreadFactor);
		CellSpread = ini.Get_Float(Name(), "CellSpread", CellSpread);
		PercentAtMax = ini.Get_Float(Name(), "PercentAtMax", PercentAtMax);
		Particle = TGet_Class(ini, Name(), "Particle", Particle);

		IsConventional = ini.Get_Bool(Name(), "Conventional", IsConventional);
		IsWallDestroyer = ini.Get_Bool(Name(), "Wall", IsWallDestroyer);
		IsWoodDestroyer = ini.Get_Bool(Name(), "Wood", IsWoodDestroyer);
		IsTiberiumDestroyer = ini.Get_Bool(Name(), "Tiberium", IsTiberiumDestroyer);
		IsSparky = ini.Get_Bool(Name(), "Sparky", IsSparky);
		IsRocker = ini.Get_Bool(Name(), "Rocker", IsRocker);
		IsFire = ini.Get_Bool(Name(), "Fire", IsFire);
		IsBright = ini.Get_Bool(Name(), "Bright", IsBright);

		ExplosionSet = TGet_TypeList<AnimTypeClass>(ini, Name(), "AnimList", ExplosionSet);

		InfantryDeath = ini.Get_Int(Name(), "InfDeath", InfantryDeath);

		Deform = ini.Get_Float(Name(), "Deform", Deform);
		DeformThreshhold = ini.Get_Int(Name(), "DeformThreshhold", DeformThreshhold);

		IsEMEffect = ini.Get_Bool(Name(), "EMEffect", IsEMEffect);

		IsWebby = ini.Get_Bool(Name(), "Webby", IsWebby);
		if (IsWebby) {
			WebDuration = ini.Get_Int(Name(), "WebDuration", WebDuration);
			WebDurationVariation = ini.Get_Int(Name(), "WebDurationVariation", WebDurationVariation);
			WebRadius = ini.Get_Int(Name(), "WebRadius", WebRadius);
		}
		LimpetFactor = ini.Get_Float(Name(), "LimpetFactor", LimpetFactor);

		ProneDamage = ini.Get_Float(Name(), "ProneDamage", ProneDamage);
		IsVeinhole = ini.Get_Bool(Name(), "Veinhole", IsVeinhole);
		MinDamage = ini.Get_Int(Name(), "MinDamage", MinDamage);
		IsAffectsAllies = ini.Get_Bool(Name(), "AffectsAllies", IsAffectsAllies);
		Scorch.Chance = ini.Get_Float(Name(), "ScorchChance", Scorch.Chance);
		Scorch.PercentAtMax = ini.Get_Float(Name(), "ScorchPercentAtMax", Scorch.PercentAtMax);
		Crater.Chance = ini.Get_Float(Name(), "CraterChance", Crater.Chance);
		Crater.PercentAtMax = ini.Get_Float(Name(), "CraterPercentAtMax", Crater.PercentAtMax);
		CellAnimation.Chance = ini.Get_Float(Name(), "CellAnimChance", CellAnimation.Chance);
		CellAnimation.PercentAtMax = ini.Get_Float(Name(), "CellAnimPercentAtMax", CellAnimation.PercentAtMax);
		CellAnim = TGet_TypeList<AnimTypeClass>(ini, Name(), "CellAnim", CellAnim);

		Modifiers.Read_List(ini.Get_String(Name(), "Verses"));
		Modifiers.Read_Keys(ini, Name(), "Modifier");
		InfantryModifier = ini.Get_Float(Name(), "InfantryModifier", InfantryModifier);
		VehicleModifier = ini.Get_Float(Name(), "VehicleModifier", VehicleModifier);
		AircraftModifier = ini.Get_Float(Name(), "AircraftModifier", AircraftModifier);
		BuildingModifier = ini.Get_Float(Name(), "BuildingModifier", BuildingModifier);
		TerrainModifier = ini.Get_Float(Name(), "TerrainModifier", TerrainModifier);
		ForceFire.Read_List(ini.Get_String(Name(), "ForceFire"));
		ForceFire.Read_Keys(ini, Name(), "ForceFire");
		PassiveAcquire.Read_List(ini.Get_String(Name(), "PassiveAcquire"));
		PassiveAcquire.Read_Keys(ini, Name(), "PassiveAcquire");
		Retaliate.Read_List(ini.Get_String(Name(), "Retaliate"));
		Retaliate.Read_Keys(ini, Name(), "Retaliate");

		if (ini.Is_Present(Name(), "Organic")) {
			Organic = ini.Get_Bool(Name(), "Organic", Is_Organic());
		}

		return(true);
	}
	return(false);
}


double WarheadTypeClass::Modifier_Against(ArmorType armor) const
{
	return(Modifiers.Against(armor));
}


double WarheadTypeClass::Kind_Modifier(RTTIType kind) const
{
	switch (kind) {
		case RTTI_INFANTRY:
			return(InfantryModifier);

		case RTTI_UNIT:
			return(VehicleModifier);

		case RTTI_AIRCRAFT:
			return(AircraftModifier);

		case RTTI_BUILDING:
			return(BuildingModifier);

		case RTTI_TERRAIN:
			return(TerrainModifier);

		default:
			return(1.0);
	}
}


double WarheadTypeClass::Modifier_Against(ObjectClass const & target) const
{
	return(Modifier_Against(target.Class_Of()->Armor) * Kind_Modifier(target.RTTI));
}


bool WarheadTypeClass::May_Fire_At(ArmorType armor) const
{
	return(ForceFire.Against(armor));
}


bool WarheadTypeClass::May_Acquire(ArmorType armor) const
{
	return(PassiveAcquire.Against(armor));
}


bool WarheadTypeClass::May_Retaliate_Against(ArmorType armor) const
{
	return(Retaliate.Against(armor));
}


bool WarheadTypeClass::Is_Organic(void) const
{
	return(Organic.value_or(Modifier_Against(ARMOR_STEEL) == 0));
}


/// <summary>
/// Adds this warhead's data to the game state checksum.
/// This routine is used by the multiplayer sync check to prove that every machine in the
/// game is playing with the same warhead rules.
/// </summary>
void WarheadTypeClass::Compute_CRC(CRCEngine &crc) const
{
	BASECLASS::Compute_CRC(crc);
	crc(Deform);
	for (int armor = ARMOR_FIRST; armor < ArmorTypes.Count(); armor++) {
		crc(Modifier_Against(ArmorType(armor)));
		crc(May_Fire_At(ArmorType(armor)));
		crc(May_Acquire(ArmorType(armor)));
		crc(May_Retaliate_Against(ArmorType(armor)));
	}
	crc(InfantryModifier);
	crc(VehicleModifier);
	crc(AircraftModifier);
	crc(BuildingModifier);
	crc(TerrainModifier);
	crc(ProneDamage);
	crc(DeformThreshhold);
	crc(ExplosionSet.Count());
	for (int i = 0; i < ExplosionSet.Count(); i++) {
		if (ExplosionSet[i] != NULL) crc(ExplosionSet[i]->Fetch_ID());
	}
	crc(InfantryDeath);
	crc(SpreadFactor);
	crc(CellSpread);
	crc(PercentAtMax);
	crc(WebDuration);
	crc(WebDurationVariation);
	crc(WebRadius);
	crc((int)LimpetFactor);
	if (Particle != NULL) crc(Particle->Fetch_ID());
	crc(IsWallDestroyer);
	crc(IsWebby);
	crc(IsWoodDestroyer);
	crc(IsTiberiumDestroyer);
	crc(Is_Organic());
	crc(IsSparky);
	crc(IsFire);
	crc(IsConventional);
	crc(IsRocker);
	crc(IsBright);
	crc(IsEMEffect);
	crc(IsVeinhole);
	crc(MinDamage);
	crc(IsAffectsAllies);
	crc(Scorch.Chance);
	crc(Scorch.PercentAtMax);
	crc(Crater.Chance);
	crc(Crater.PercentAtMax);
	crc(CellAnimation.Chance);
	crc(CellAnimation.PercentAtMax);
	crc(CellAnim.Count());
	for (int i = 0; i < CellAnim.Count(); i++) {
		if (CellAnim[i] != NULL) crc(CellAnim[i]->Fetch_ID());
	}
}


ClassID WarheadTypeClass::Class_ID(void) const
{
	return(ClassID_WarheadTypeClass);
}


/// <summary>
/// Lists the members this warhead carries.
/// </summary>
/// <param name="stream">The stream carrying the members.</param>
void WarheadTypeClass::Serialize(SaveStreamClass & stream)
{
	BASECLASS::Serialize(stream);

	stream.Serialize(Deform);
	stream.Serialize(Modifiers);
	stream.Serialize(InfantryModifier);
	stream.Serialize(VehicleModifier);
	stream.Serialize(AircraftModifier);
	stream.Serialize(BuildingModifier);
	stream.Serialize(TerrainModifier);
	stream.Serialize(ForceFire);
	stream.Serialize(PassiveAcquire);
	stream.Serialize(Retaliate);
	stream.Serialize(ProneDamage);
	stream.Serialize(DeformThreshhold);
	stream.Serialize(ExplosionSet);
	stream.Serialize(InfantryDeath);
	stream.Serialize(SpreadFactor);
	stream.Serialize(CellSpread);
	stream.Serialize(PercentAtMax);
	stream.Serialize(WebDuration);
	stream.Serialize(WebDurationVariation);
	stream.Serialize(WebRadius);
	stream.Serialize(LimpetFactor);
	stream.Serialize(Particle);
	stream.Serialize(IsWallDestroyer);
	stream.Serialize(IsWebby);
	stream.Serialize(IsWoodDestroyer);
	stream.Serialize(IsTiberiumDestroyer);
	stream.Serialize(Organic);
	stream.Serialize(IsSparky);
	stream.Serialize(IsFire);
	stream.Serialize(IsConventional);
	stream.Serialize(IsRocker);
	stream.Serialize(IsBright);
	stream.Serialize(IsEMEffect);
	stream.Serialize(IsVeinhole);
	stream.Serialize(MinDamage);
	stream.Serialize(IsAffectsAllies);
	stream.Serialize(Scorch.Chance);
	stream.Serialize(Scorch.PercentAtMax);
	stream.Serialize(Crater.Chance);
	stream.Serialize(Crater.PercentAtMax);
	stream.Serialize(CellAnimation.Chance);
	stream.Serialize(CellAnimation.PercentAtMax);
	stream.Serialize(CellAnim);
}


/// <summary>
/// Fetches the warhead of the name specified, creating it if it does not exist yet.
/// Use this routine while processing the rules so that a warhead mentioned before its own
/// section has been read will still resolve to a real object.
/// </summary>
/// <param name="name">The INI name of the warhead desired.</param>
/// <returns>Returns with a pointer to the warhead type of that name.</returns>
WarheadTypeClass * WarheadTypeClass::Find_Or_Make(const char * name)
{
	return(TFind_Or_Make<WarheadTypeClass>(name, Warheads));
}


/// <summary>
/// Removes any reference this warhead holds to the specified object.
/// This routine is called when an object is about to be destroyed so that the warhead
/// will not be left pointing at it.
/// </summary>
void WarheadTypeClass::Detach(AbstractClass const * target, bool all)
{
	if (target == (AbstractClass *)Particle) {
		Particle = NULL;
	}
	ExplosionSet.Delete((AnimTypeClass *)target);
	CellAnim.Delete((AnimTypeClass *)target);
}


/// <summary>
/// Finds the warhead type that goes by the name specified.
/// This routine is used when resolving a warhead reference in the rules database.
/// </summary>
/// <param name="name">The INI name of the warhead to search for.</param>
/// <returns>Returns with a pointer to the warhead type. Otherwise, NULL is returned.</returns>
WarheadTypeClass *WarheadTypeClass::From_Name(char const * name)
{
	for (int index = 0; index < Warheads.Count(); index++) {
		if (stricmp(Warheads[index]->Name(), name) == 0) {
			return(Warheads[index]);
		}
	}
	return(NULL);
}


/// <summary>
/// Fetches the RTTI type of this object.
/// </summary>
/// <returns>Returns with the RTTI identifier that marks this object as a warhead type.</returns>
RTTIType WarheadTypeClass::Fetch_RTTI(void) const
{
	return(RTTI_WARHEADTYPE);
}
