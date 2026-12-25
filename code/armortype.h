/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "abstype.h"

#include "armor.hh"

#include <optional>
#include <string>
#include <vector>

class CCINIClass;


// An armor that object types name with Armor=. The first ARMOR_COUNT entries of ArmorTypes are the
// built-in armors, and those [ArmorTypes] adds follow them.
class ArmorTypeClass : public AbstractTypeClass
{
		typedef AbstractTypeClass BASECLASS;

	public:
		ArmorTypeClass(char const * ininame = NULL);
		virtual ~ArmorTypeClass(void) override;

		virtual ClassID Class_ID(void) const override;
		virtual RTTIType Fetch_RTTI(void) const override {return(RTTI_ARMORTYPE);}
		virtual void Serialize(SaveStreamClass & stream) override;
		virtual void Compute_CRC(CRCEngine & crc) const override;

		virtual bool Read_INI(CCINIClass const & ini) override;

		// Creates the built-in armors. ArmorTypes must be empty.
		static void Create_Builtin(void);

		static ArmorTypeClass * Find_Or_Make(char const * name);

		// Returns ARMOR_INVALID for a name no armor has.
		static ArmorType From_Name(char const * name);

		// The damage multiplier of a warhead that gives a value neither for this armor nor for any
		// armor it is based on.
		double Modifier;

		// Whether a warhead's weapon may fire at this armor, pick it as a target by itself and answer
		// its fire, for a warhead that sets no value as described for Modifier.
		bool IsForceFire;
		bool IsPassiveAcquire;
		bool IsRetaliate;

		// The armor whose values stand in for those a warhead does not give this one, or
		// ARMOR_INVALID.
		ArmorType BaseArmor;

	private:
		bool Is_Based_On(ArmorTypeClass const * armor) const;
};


// The values one warhead gives, by armor. DEFAULT is the armor's member that stands in for a value
// the warhead does not give.
template<typename T, T ArmorTypeClass::* DEFAULT>
class ArmorValues
{
	public:
		void Set(ArmorType armor, T value);

		// Sets the armors in heap order from comma separated values: percentages or fractions for a
		// number, yes or no for a flag. Armors past the end of the text keep what they had, as does
		// an armor whose flag is neither, and entries past the last armor are ignored.
		void Read_List(std::string text);

		// Sets each armor that has a <key>.<armor name> entry in the section.
		void Read_Keys(CCINIClass const & ini, char const * section, char const * key);

		// Returns the armor's value or, when it has none, that of the nearest armor it is based on
		// that has one, or the default of the last armor in that chain.
		T Against(ArmorType armor) const;

		template<typename S>
		void Serialize(S & stream)
		{
			stream.Serialize(Values);
		}

	private:
		std::vector<std::optional<T>> Values;
};

using ArmorModifiers = ArmorValues<double, &ArmorTypeClass::Modifier>;
using ArmorForceFire = ArmorValues<bool, &ArmorTypeClass::IsForceFire>;
using ArmorPassiveAcquire = ArmorValues<bool, &ArmorTypeClass::IsPassiveAcquire>;
using ArmorRetaliate = ArmorValues<bool, &ArmorTypeClass::IsRetaliate>;
