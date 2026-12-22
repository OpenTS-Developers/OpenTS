/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "armortype.h"

#include "ccini.h"
#include "classids.h"
#include "crc.h"
#include "dbgprint.h"
#include "findmake.h"
#include "globals.h"
#include "savestream.h"
#include "tracker.h"
#include "vector.h"

#include <cassert>
#include <cstddef>
#include <cstring>


/***************************************************************************
**	These are the text names for the various armor types a unit may possess.
*/
static char const * const ArmorName[ARMOR_COUNT] = {
	"none",
	"wood",
	"light",
	"heavy",
	"concrete"
};


ArmorTypeClass::ArmorTypeClass(char const * ininame) :
	BASECLASS(ininame),
	Modifier(1.0),
	BaseArmor(ARMOR_INVALID)
{
	Create_ID();
	ArmorTypes.Add(this);
}


ArmorTypeClass::~ArmorTypeClass(void)
{
	Detach_This_From_All(this);
	ArmorTypes.Delete(this);
}


void ArmorTypeClass::Create_Builtin(void)
{
	assert(ArmorTypes.Count() == 0);

	// Find_Or_Make reads the name "none" as no armor at all.
	for (char const * name : ArmorName) {
		new ArmorTypeClass(name);
	}
}


ArmorTypeClass * ArmorTypeClass::Find_Or_Make(char const * name)
{
	return(TFind_Or_Make<ArmorTypeClass>(name, ArmorTypes));
}


ArmorType ArmorTypeClass::From_Name(char const * name)
{
	for (int index = 0; index < ArmorTypes.Count(); index++) {
		if (stricmp(ArmorTypes[index]->Name(), name) == 0) {
			return(ArmorType(index));
		}
	}
	return(ARMOR_INVALID);
}


bool ArmorTypeClass::Is_Based_On(ArmorTypeClass const * armor) const
{
	for (ArmorType base = BaseArmor; base != ARMOR_INVALID; base = ArmorTypes[base]->BaseArmor) {
		if (ArmorTypes[base] == armor) {
			return(true);
		}
	}
	return(false);
}


/// <summary>
/// Reads the armor's section. A BaseArmor that is unknown, or that would make the armor its own
/// base, is logged and leaves the earlier base in place.
/// </summary>
/// <returns>bool; Was a section for this armor present?</returns>
bool ArmorTypeClass::Read_INI(CCINIClass const & ini)
{
	if (!BASECLASS::Read_INI(ini)) {
		return(false);
	}

	std::string const modifier = ini.Get_String(Name(), "Modifier");
	if (!modifier.empty()) {
		Modifier = Parse_Percentage(modifier.c_str());
	}

	std::string const basename = ini.Get_String(Name(), "BaseArmor");
	if (!basename.empty()) {
		ArmorType const base = From_Name(basename.c_str());
		if (base == ARMOR_INVALID) {
			DebugString("[%s] BaseArmor=%s is not an armor; ignored.\n", Name(), basename.c_str());
		} else if (ArmorTypes[base] == this || ArmorTypes[base]->Is_Based_On(this)) {
			DebugString("[%s] BaseArmor=%s would base the armor on itself; ignored.\n", Name(), basename.c_str());
		} else {
			BaseArmor = base;
		}
	}

	return(true);
}


void ArmorTypeClass::Compute_CRC(CRCEngine & crc) const
{
	BASECLASS::Compute_CRC(crc);
	crc(Modifier);
	crc((int)BaseArmor);
}


ClassID ArmorTypeClass::Class_ID(void) const
{
	return(ClassID_ArmorTypeClass);
}


void ArmorTypeClass::Serialize(SaveStreamClass & stream)
{
	BASECLASS::Serialize(stream);

	stream.Serialize(Modifier);
	stream.Serialize(BaseArmor);
}


void ArmorModifiers::Set(ArmorType armor, double modifier)
{
	if (std::size_t(armor) >= Modifiers.size()) {
		Modifiers.resize(std::size_t(armor) + 1);
	}
	Modifiers[armor] = modifier;
}


void ArmorModifiers::Read_List(std::string text)
{
	char const * value = strtok(text.data(), ",");
	for (int index = 0; index < ArmorTypes.Count() && value != NULL; index++) {
		Set(ArmorType(index), Parse_Percentage(value));
		value = strtok(NULL, ",");
	}
}


void ArmorModifiers::Read_Keys(CCINIClass const & ini, char const * section, char const * key)
{
	for (int index = 0; index < ArmorTypes.Count(); index++) {
		std::string const entry = std::string(key) + "." + ArmorTypes[index]->Name();
		std::string const value = ini.Get_String(section, entry.c_str());
		if (!value.empty()) {
			Set(ArmorType(index), Parse_Percentage(value.c_str()));
		}
	}
}


double ArmorModifiers::Against(ArmorType armor) const
{
	for (;;) {
		if (std::size_t(armor) < Modifiers.size() && Modifiers[armor]) {
			return(*Modifiers[armor]);
		}
		ArmorTypeClass const * type = ArmorTypes[armor];
		if (type->BaseArmor == ARMOR_INVALID) {
			return(type->Modifier);
		}
		armor = type->BaseArmor;
	}
}
