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

/* $Header: /CounterStrike/UNIT.H 1     3/03/97 10:26a Joe_bostic $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : UNIT.H                                                       *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : April 14, 1994                                               *
 *                                                                                             *
 *                  Last Update : April 14, 1994   [JLB]                                       *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#pragma once

#include "foot.h"

#include <cstdint>

class Surface;

/****************************************************************************
**	For each instance of a unit (vehicle) in the game, there is one of
**	these structures. This structure holds information that is specific
**	and dynamic for a particular unit.
*/
class UnitClass : public FootClass
{
		typedef FootClass BASECLASS;

	public:

		// Frames until the firing animation ends, or -1.
		int FiringSyncDelay;

		/*
		**	This is the timer that controls the reload rate. The MSAM rocket
		**	launcher is the primary user of this.
		*/
		CDTimerClass<FrameTimerClass> Reload;

		/*
		**	This points to the static control data that gives 'this' unit its characteristics.
		*/
		UnitTypeClass * Class;

		// The next car of a train.
		UnitClass * FollowingMe;

		// The harvester waits for this dock to become free. Other harvesters count it when they
		// choose a dock.
		BuildingClass * QueuedDock;

		/*
		**	This records the house flag that this object is currently carrying.
		*/
		HousesType Flagged;

		// This is a train car behind another one.
		bool IsFollowing;

		/*
		**	This flag is used for when the harvester dumps ore, to track its
		**	special animation.
		*/
		bool IsDumping;

		bool IsHarvesting;

		mutable bool IsCompositingToEightBitSurface;

		// The last random direction of a visceroid, or FACING_NONE.
		FacingType VisceroidFacing;

		// In frames, for IsMobileEMP.
		unsigned Charge;

		// Frames since the unit was destroyed, or -1. For units with a death animation.
		int DeathCounter;

		/*---------------------------------------------------------------------
		**	Constructors, Destructors, and overloaded operators.
		*/
		UnitClass(UnitTypeClass const * type = NULL, HouseClass * house = NULL);
		virtual ~UnitClass(void) override;

		virtual ClassID Class_ID(void) const override;
		virtual bool Load(SaveStreamClass & stream) override;
		virtual void Serialize(SaveStreamClass & stream) override;
		virtual void Post_Load(void) override;

		/*---------------------------------------------------------------------
		**	Member function prototypes.
		*/
		virtual ObjectTypeClass const * Class_Of(void) const override;
		virtual char const * Full_Name(void) const override;
		virtual void Detach(AbstractClass const * target, bool all = true) override;
		virtual RTTIType Fetch_RTTI(void) const override;
		virtual void Compute_CRC(CRCEngine &) const override;

		bool Goto_Clear_Spot(void);
		bool Try_To_Deploy(void);
		virtual void Scatter(Coord const &, bool forced=false, bool nokidding=false) override;

		bool Flag_Attach(HousesType house);
		bool Flag_Remove(void);
		bool Harvesting(void);
		void APC_Close_Door(void);
		void APC_Open_Door(void);

		/*
		**	Query functions.
		*/
		virtual bool Considered_Vehicle(void) const override;
		virtual bool Is_Ready_To_Move(void) const override;
		bool Should_Crush_It(TechnoClass const * it) const;
		int Credit_Load(void) const;
		virtual DirType Turret_Facing(void) const override;
		virtual int Pip_Count(void) const override;
		virtual InfantryTypeClass const * Crew_Type(void) const override;
		virtual DirType Fire_Direction(void) const override;
		virtual FireErrorType Can_Fire(AbstractClass * target, int which) const override;
		virtual double Tiberium_Load(void) const override;
		virtual double Weed_Load(void) const override;
		virtual bool Is_Immobilized(void) const override;
		virtual int Get_Max_Speed(void) const override;
		bool Is_Route_Broken(Cell const & from, Cell const & to) const;
		AbstractClass * Plan_Route(AbstractClass const & object) const;
		virtual bool Can_Deploy_Now(void) const override;

		/*
		**	Object entry and exit from the game system.
		*/
		virtual bool Limbo(void) override;
		virtual bool Unlimbo(Coord const & , Dir256 facing=DIR_N) override;
		virtual void Record_The_Kill(TechnoClass * ) override;

		/*
		**	Display and rendering support functionality. Supports imagery and how
		**	object interacts with the map and thus indirectly controls rendering.
		*/
		virtual void Set_Occupy_Bit(Coord const & coord) override;
		virtual void Clear_Occupy_Bit(Coord const & coord) override;
		virtual bool Render(Rect &, bool forced, bool extras_only) const override;
		virtual void Draw_It(Point2D const & point, Rect const & cliprect) const override;
		virtual void Unit_Draw_Voxel(Point2D xyoff, Rect rect, int intensity) const;
		virtual void Unit_Draw_Shape(Point2D xyoff, Rect rect, int intensity) const;
		virtual void Unit_Blit_Voxel(Surface& surface, Point2D xyoff, Rect rect, int alpha) const;

		/*
		**	User I/O.
		*/
		virtual ActionType What_Action(Cell const &, bool check_fog = false, bool disallow_force = false) const override;
		virtual ActionType What_Action(ObjectClass const *, bool disallow_force = false) const override;
		virtual bool Active_Click_With(ActionType action, ObjectClass * object, bool) override;
		virtual bool Active_Click_With(ActionType , Cell const &, bool) override;

		/*
		**	Combat related.
		*/
		virtual ResultType Take_Damage(int & damage, int distance, WarheadTypeClass const * warhead, TechnoClass * source=0, bool forced=false, bool=false) override;
		virtual BulletClass * Fire_At(AbstractClass * target, int which=0) override;
		virtual bool Captured(HouseClass * newowner) override;
		virtual bool Deploy_To_Fire(void) const override;
		void EMPulse_Blast(void);
		void Explode(void);

		/*
		**	AI.
		*/
		virtual AbstractClass * Greatest_Threat(ThreatType threat, Coord const & coord, bool) const override;
		virtual FacingType Desired_Load_Dir(ObjectClass * passenger, Cell & moveto) const override;
		virtual RadioMessageType Receive_Message(RadioClass * from, RadioMessageType message, intptr_t & param) override;
		virtual void AI(void) override;
		virtual bool Ready_To_Commence(void) override;
		virtual int Do_MISSION_ATTACK(void) override;
		virtual int Do_MISSION_GUARD_AREA(void) override;
		virtual int Do_MISSION_UNLOAD(void) override;
		virtual int Do_MISSION_GUARD(void) override;
		virtual int Do_MISSION_HARVEST(void) override;
		virtual int Do_MISSION_HUNT(void) override;
		virtual int Do_MISSION_REPAIR(void) override;
		virtual int Do_MISSION_MOVE(void) override;
		virtual int Do_MISSION_PATROL(void) override;
		void Rotation_AI(void);
		void Firing_AI(void);
		void Reload_AI(void);
		bool Edge_Of_World_AI(void);
		void Tunnel_AI(void);
		void Visceroid_AI(void);
		void Jellyfish_AI(void);
		void Start_Sinking(bool destroyed);
		virtual bool Can_Sense(void) const override;
		void Change_Type(UnitTypeClass * type);

		/*
		**	Scenario and debug support.
		*/
#ifdef _DEBUG
		virtual void Debug_Dump(MonoClass *mono) const override;
#endif

		/*
		**	Movement and animation.
		*/
		virtual void Assign_Destination(AbstractClass * target, bool = true) override;
		virtual void Overrun_Square(Cell const & cell, bool threaten=true) override;
		virtual void Approach_Target(void) override;
		virtual bool Enter_Idle_Mode(bool initial=false, bool=true) override;
		virtual MoveType Can_Enter_Cell(CellClass const * cell, FacingType dir = FACING_NONE, int cell_height = -1, CellClass const * = 0, bool = true) const override;
		virtual void Per_Cell_Process(PCPType why) override;

		/*
		**	File I/O.
		*/
		static void Read_INI(CCINIClass const & ini);
		static void Write_INI(CCINIClass & ini);

	private:

		MissionType Idle_Guard_Mission(void) const;
		int Queue_Wait_Distance(BuildingClass * dock) const;

		static int Visceroid_Fire_List[FACING_COUNT];

		/*
		**	The animation stage list for harvester loading up on ore.
		*/
		static int Harvester_Load_List[FACING_COUNT];

		static char const * const INI_NAME;
};

inline UnitClass * AbstractClass::As_UnitClass(void)
{
	return(dynamic_cast<UnitClass *>(this));
}


inline UnitClass const * AbstractClass::As_UnitClass(void) const
{
	return(dynamic_cast<UnitClass const *>(this));
}


extern Rect UnitCompositeDirtyRect;
