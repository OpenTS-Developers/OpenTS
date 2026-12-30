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

		static void Create_Builtin(void);

		static ArmorTypeClass * Find_Or_Make(char const * name);

		static ArmorType From_Name(char const * name);

		double Modifier;

		bool IsForceFire;
		bool IsPassiveAcquire;
		bool IsRetaliate;

		// ARMOR_INVALID if there is none.
		ArmorType BaseArmor;

	private:
		bool Is_Based_On(ArmorTypeClass const * armor) const;
};


// One value per armor type. An armor type without a value uses the one of its BaseArmor, then its
// default.
template<typename T, T ArmorTypeClass::* DEFAULT>
class ArmorValues
{
	public:
		void Set(ArmorType armor, T value);

		void Read_List(std::string text);

		void Read_Keys(CCINIClass const & ini, char const * section, char const * key);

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
