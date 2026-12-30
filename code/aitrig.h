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
#include "ccini.h"

enum AITriggerEnum {
	// The values are part of the file format. AI trigger lines contain them as numbers.
	AIT_ENEMY_OWNS_X_COND_N = 0,
	AIT_HOUSE_OWNS_X_COND_N,
	AIT_POWER_YELLOW,	// The enemy has less than 100 spare power.
	AIT_POWER_RED,		// The enemy needs more power than it has.
	AIT_ENEMY_MONEY_COND_N,

	AIT_COUNT,
	AIT_NONE = -1,
};

enum ConditionEnum {
	COND_LT = 0,
	COND_LE,
	COND_EQ,
	COND_GE,
	COND_GT,
	COND_NE,
	COND_COUNT
};

enum AITriggerHouseType
{
	AITRIG_HOUSE_NONE,	// Never used in the campaign.
	AITRIG_HOUSE_INDEX,	// Only for the country in House.
	AITRIG_HOUSE_ALL,	// <any>
};

class HouseClass;
class TechnoTypeClass;
class TeamTypeClass;
class CCINIClass;
class CRCEngine;

class AITriggerTypeClass : public AbstractTypeClass
{
		typedef AbstractTypeClass BASECLASS;

	public:
		AITriggerTypeClass(const char *name = NULL);
		~AITriggerTypeClass(void) override;

		virtual ClassID Class_ID(void) const override;

		static AITriggerTypeClass * Find_Or_Make(char const * ininame);

		virtual void Serialize(SaveStreamClass & stream) override;

		virtual void Compute_CRC(CRCEngine & crc) const override;
		virtual RTTIType Fetch_RTTI(void) const override {return(RTTI_AITRIGGERTYPE);}

		virtual bool Read_INI(CCINIClass const & ini) override;
		virtual bool Write_INI(CCINIClass & ini) const override;
		static void Read_All(CCINIClass const & ini, INIScopeType scope);
		static void Write_All(CCINIClass & ini, INIScopeType scope);

		bool Process(HouseClass *house, HouseClass *enemy, bool skip_base_defense);

		double Get_Current_Weight(void) const { return(CurWeight); }

		void Set_Condition_Object(TechnoTypeClass *obj);

		TeamTypeClass * Get_First_TeamType(void){return(TeamTypeOne);}
		TeamTypeClass * Get_Second_TeamType(void){return(TeamTypeTwo);}

		void Set_First_TeamType(TeamTypeClass *team);
		void Set_Second_TeamType(TeamTypeClass *team);

		void Record_Success(void);
		void Record_Failure(void);

	private:
		bool Check_Enemy_Owns(HouseClass *house, HouseClass *enemy);
		bool Check_House_Owns(HouseClass *house, HouseClass *enemy);
		bool Check_Enemy_Yellow_Power(HouseClass *house, HouseClass *enemy);
		bool Check_Enemy_Red_Power(HouseClass *house, HouseClass *enemy);
		bool Check_Enemy_Money(HouseClass *house, HouseClass *enemy);

	private:
		AITriggerEnum Type;

		INIScopeType Scope;

		AITriggerHouseType TrigHouse;

		bool IsEnabled;

		int House;

		int MultiSide;	// Number of the side, starting at 1. 0 = all sides.

		int TechLevelNeeded;	// Highest tech level of the units in the teams.

		double CurWeight;

		double MinWeight;
		double MaxWeight;

		bool IsAvailableInSkirmish;

		bool IsForBaseDefense;	// Unused. The TeamTypes decide this.

		bool IsEnabledInEasy;
		bool IsEnabledInMedium;
		bool IsEnabledInHard;

		TechnoTypeClass *ConditionObject;

		TeamTypeClass *TeamTypeOne;
		TeamTypeClass *TeamTypeTwo;

		// The INI file has Data as hexadecimal text with two digits per byte.
		union {
			struct {
				int Number;
				ConditionEnum Condition;
			};
			char Data[32];
		} Params;

		int TimesSucceded;
		int TimesExecuted;

		static char const * const INI_NAME;
		static char const * const INI_NAME_ENABLE;
};
