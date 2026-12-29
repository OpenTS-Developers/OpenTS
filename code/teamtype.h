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

/* $Header: /CounterStrike/TEAMTYPE.H 1     3/03/97 10:25a Joe_bostic $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : TEAMTYPE.H                                                   *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : 07/02/96                                                     *
 *                                                                                             *
 *                  Last Update : July 2, 1996 [JLB]                                           *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#pragma once

#include "abstype.h"
#include "ccini.h"
#include "typelist.h"
#include "types.h"

#include "dialog.hh"
#include "tmission.hh"

/*
**	Forward declarations.
*/
class TechnoTypeClass;
class TriggerTypeClass;
class TeamClass;
class HouseClass;
class ScriptTypeClass;
class TaskForceClass;
class TagTypeClass;
class TeamTypeClass;

typedef TypeList<TeamTypeClass const *> SUGGESTED_TEAM_LIST;

/*
**	TeamTypeClass declaration
*/
class TeamTypeClass : public AbstractTypeClass
{
		typedef AbstractTypeClass BASECLASS;

	public:
		/*
		**	Constructor/Destructor
		*/
		TeamTypeClass(char const * name = NULL);
		virtual ~TeamTypeClass(void) override;

		virtual ClassID Class_ID(void) const override;

		static TeamTypeClass * Find_Or_Make(char const * ininame = NULL);

		virtual void Serialize(SaveStreamClass & stream) override;

		virtual void Compute_CRC(CRCEngine & crc) const override;
		virtual RTTIType Fetch_RTTI(void) const override {return(RTTI_TEAMTYPE);}
		virtual int Fetch_Heap_ID(void) const override {return(HeapID);};

		/*
		**	File I/O routines
		*/
		static void Read_All(CCINIClass const & ini, INIScopeType scope);
		static void Write_All(CCINIClass & ini, INIScopeType scope);
		virtual bool Read_INI(CCINIClass const & ini) override;
		virtual bool Write_INI(CCINIClass & ini) const override;
		/*
		**	Processing routines
		*/
		TeamClass * Create_One_Of(HouseClass *house=NULL) const;
		void Destroy_All_Of(void) const;
		void Detach(AbstractClass const * target, bool all=true) override;

		/*
		**	Utility routines
		*/
		static char const * Name_From_Mission(TeamMissionType order);
		static TeamMissionType Mission_From_Name(char const *name);
		static SUGGESTED_TEAM_LIST Suggested_New_Team(HouseClass * house, bool);
		static TeamTypeClass * From_Name(char const * name);
#ifdef _DEBUG
		char const * Member_Description(void) const;
		char const * Description(void) const;
		operator const char * (void) const {return(Description());};
#endif
		TeamClass *Find_First_Of_Type(void);

		int Get_Group(void) const;
		Cell Get_Origin(void) const;

		bool Can_Recruit(FootClass * foot, HouseClass * house) const;
		void Flash(int);

		int HeapID;

		int Group;	// -1 = group of the TaskForce, -2 = recruit from any group.

		int VeteranLevel;	// 0 = worse than a rookie, 1 = rookie, 2 = veteran, 3 = elite.

		bool IsLoadable;	// The player can load passengers into the transports.

		bool IsFull;	// Reinforcements arrive with full Tiberium storage.

		bool IsAnnoyance;	// The team regroups if it's attacked on the way.

		bool IsGuardSlower;	// The others stay close to the slow members.

		bool IsRecruiter;	// Recruit from any group.

		bool IsAutocreate;

		/*
		**	This flag tells the computer that it should build members to fill
		**	a team of this type regardless of whether there actually is a team
		**	of this type active.
		*/
		bool IsPrebuilt;	// Unused.

		/*
		**	If this team should allow recruitment of new members, then this flag
		**	will be true. A false value results in a team that fights until it
		**	is dead. This is similar to IsSuicide, but they will defend themselves.
		*/
		bool IsReinforcable;

		bool IsWhiner;	// An attack on a member counts as an attack on the base.

		bool IsAggressive;	// Members with a target finish the fight before they move on.

		bool IsLooseRecruit;	// Unused.

		/*
		**	If Suicide, the team won't stop until it achieves its mission or it's
		**	dead
		*/
		bool IsSuicide;

		bool IsDroppod;	// Only works if all members are infantry.

		bool IsDropship;	// Created by Do_Reinforcements for a dropship loadout.

		bool OnTransOnly;	// Only transports get the tag.

		/*
		**	Priority given the team for recruiting purposes; higher priority means
		**	it can steal members from other teams (scale: 0 - 15)
		*/
		int RecruitPriority;

		/*
		**	Max # of this type of team allowed at one time
		*/
		int MaxAllowed;	// Below 0 = no limit.

		/*
		**	Fear level of this team
		*/
		int Fear;	// Unused.

		/*
		**	House the team belongs to
		*/
		HouseClass * House;

		int TechLevel;	// Unused.

		/*
		**	Trigger to assign to each object as it joins this team.
		*/
		TagTypeClass * Tag;

		/*
		**	This is the waypoint origin to use when creating this team or
		**	when bringing the team on as a reinforcement.
		*/
		WAYPOINT Origin;

		/*
		**	This records the number of teams of this type that are currently
		**	active.
		*/
		int Number;

		ScriptTypeClass * Script;

		TaskForceClass * TaskForce;

		INIScopeType Scope;

		bool AvoidThreats;

		bool IsIonImmune;

		bool TransportsReturnOnUnload;

		bool AreTeamMembersRecruitable;	// Members keep this setting after they leave the team.

		bool IsBaseDefense;

		bool OnlyTargetHouseEnemy;
};
