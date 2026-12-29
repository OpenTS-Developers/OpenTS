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

/* $Header: /CounterStrike/BUILDING.H 1     3/03/97 10:24a Joe_bostic $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : BUILDING.H                                                   *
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

#include "builtype.h"
#include "rect.h"
#include "techno.h"

#include "banim.hh"
#include "bstate.hh"
#include "check.hh"
#include "exitresult.hh"

#include <cstdint>
#include <vector>

#define	MAX_DOOR_STAGE			18	// # of frames of door opening on weapons factory
#define	DOOR_OPEN_STAGE			9	// frame on which the door is entirely open
#define	MAX_REPAIR_ANIM_STAGE	5	// # of stages of anim for repair center cycling
#define BUILDING_UPGRADE_MAX	3
#define MAX_FIRESTORM_WALL_FRAMES 15

class BuildingLightClass;
class LightSourceClass;
class ConvertClass;
template<class T>
class DynamicVectorClass;
class FoggedObjectClass;

/****************************************************************************
**	For each instance of a building in the game, there is one of
**	these structures. This structure holds information that is specific
**	and dynamic for a particular building.
*/
class BuildingClass : public TechnoClass
{
		typedef TechnoClass BASECLASS;

	public:

		/*
		**	This points to the control data that gives this building its characteristics.
		*/
		BuildingTypeClass * Class;

		/*
		**	Special countdown to destruction value. If the building is destroyed,
		**	it won't actually be removed from the map until this value reaches
		**	zero. This delay is for cosmetic reasons.
		*/
		CDTimerClass<FrameTimerClass> CountDown;

		/*
		**	This is the current animation processing state that the building is
		**	in.
		*/
		BStateType BState;
		BStateType QueueBState;

		/*
		**	For multiplayer games, this keeps track of the last house to damage
		**	this building, so if it burns to death or otherwise gradually dies,
		**	proper credit can be given for the kill.
		*/
		HousesType WhoLastHurtMe;

		/*
		**	This is the saboteur responsible for this building's destruction.
		*/
		AbstractClass * WhomToRepay;

		/*
		**	This is a record of the last strength of the building. Every so often,
		**	it will compare this strength to the current strength. If there is a
		**	discrepancy, then the owner power is adjusted accordingly.
		*/
		int LastStrength;

		/*
		**	This is a target id of an animation we're keeping track of.  Examples
		**	of this usage are the advanced tech center, which needs to know
		**	when the sputdoor animation has reached a certain stage.
		*/
		// Unused.
		AbstractClass * AnimToTrack;

		AnimClass * Anims[BANIM_COUNT];

		BuildingTypeClass const * Upgrades[BUILDING_UPGRADE_MAX];

		// The superweapon that is launched from here, or -1.
		int LastSuperWeaponIndex;

		// Letter at the end of the name of the turret animation: 0 is B, 1 is C, 2 is D. -1 for
		// none.
		int TurretIndex;

		BuildingLightClass *BuildingLight;

		ProgressTimerClass<FrameTimerClass> GateTimer;

		LightSourceClass *LightSource;

		// For laser fences, 8 and 12 mean switched off and lower values switched on. For fence
		// posts, one bit per side that had a fence.
		int LaserFenceFrame;

		// One bit per neighboring firestorm wall, plus 32 while the firestorm defense is active.
		int FirestormWallFrame;

		// Charge of the turret, or the progress of a repair.
		StageClass BuildingStage;

		// The last result of Get_Render_Rect and the values that it was calculated from.
		Rect LastRenderRect;
		Coord LastRenderCoord;
		Point2D LastRenderOffset;

		// False if the player has switched the building off.
		bool IsOn;

		// Show the real name of the building to enemies.
		bool IsNominal;

		/*
		**	This building should be rebuilt if it is destroyed. This is in spite
		**	of the condition of the prebuilt base list.
		*/
		bool IsToRebuild;

		/*
		**	Is the building allowed to repair itself?
		*/
		bool IsToRepair;

		/*
		**	If the computer owns this building, then it is allowed to sell it if
		**	the situation warrants it. In the other case, it cannot sell the
		**	building regardless of conditions.
		*/
		bool IsAllowedToSell;

		/*
		**	If the building is at a good point to change orders, then this
		**	flag will be set to true.
		*/
		bool IsReadyToCommence;

		/*
		**	If repair is currently in progress and this flag is true, then a wrench graphic
		**	will be overlaid on the building to give visual feedback for the repair process.
		*/
		bool IsWrenchVisible;

		/*
		**	This flag is set when a commando has raided the building and planted
		**	plastic explosives.  When the CommandoCountDown timer expires, the
		**	building takes massive damage.
		*/
		bool IsGoingToBlow;

		/*
		**	If this building was destroyed by some method that would prevent
		**	survivors, then this flag will be true.
		*/
		bool IsSurvivorless;

		/*
		**	These state control variables are used by the obelisk for the charging
		**	animation.
		*/
		bool IsCharging;
		bool IsCharged;

		/*
		**	A building that has been captured will not contain the full compliment
		**	of crew. This is true even if it subsequently gets captured back.
		*/
		bool IsCaptured;

		/*
		**	If Grand_Opening was already called for this building, then this
		**	flag will be true. By utilizing this flag, multiple inadvertant
		**	calls to Grand_Opening won't cause problems.
		*/
		bool HasOpened;

		bool IsDamagedAnims;

		bool IsFogged;

		/*
		**	If this building is currently spending money to repair itself, then
		**	this flag is true. It will automatically be set to false when the building
		**	has reached full strength, when money is exhausted, or if the player
		**	specifically stops the repair process.
		*/
		bool IsRepairing;

		bool HasBuildupData;

		// False if the building is switched off or disabled by an EMP. Low power doesn't change
		// this.
		bool IsPoweredOn;

		enum {
			CLOAK_COLLAPSING = -1,
			CLOAK_SETTLED = 0,
			CLOAK_GROWING = 1,
		} CloakGeneratorState;

		// In cells.
		char CurrentCloakRadius;

		// 1 for each cell that is cloaked by this building. Same layout as CloakingSurface.
		std::vector<std::uint8_t> CloakFieldCells;

		// 0 is visible, 15 is cloaked.
		char TranslucencyLevel;

		// 1000 is normal.
		unsigned short Brightness;

		// Number of installed upgrades.
		char UpgradeLevel;

		char GateFrame;

		CDTimerClass<FrameTimerClass> ProduceCashTimer;
		// -1 for no limit.
		int ProduceCashRemaining;
		bool IsProduceCashStartupPaid;

		// One bit per ProdCategoryType for which this is the primary building.
		std::uint16_t PrimaryCategories;

		bool IsUndeploying;

		/*---------------------------------------------------------------------
		**	Constructors, Destructors, and overloaded operators.
		*/
		BuildingClass(BuildingTypeClass const * type = NULL, HouseClass * house = NULL);
		virtual ~BuildingClass(void) override;

		virtual ClassID Class_ID(void) const override;
		virtual bool Load(SaveStreamClass & stream) override;
		virtual void Serialize(SaveStreamClass & stream) override;
		virtual void Post_Load(void) override;

		/*---------------------------------------------------------------------
		**	Member function prototypes.
		*/

		BuildingTypeClass::AnimControlType const * Fetch_Anim_Control(void) {return(&Class->Anims[BState]);};

		/*
		**	Query functions.
		*/
		virtual RTTIType Fetch_RTTI(void) const override;
		virtual void Compute_CRC(CRCEngine &) const override;
		virtual void const * Get_Image_Data(void) const override;
		virtual int How_Many_Survivors(void) const override;
		virtual void Scatter_Incoming_Infantry(void) const override;
		virtual int Get_Collateral_Damage(void) const override;
		virtual int Get_Z_Adjust(void) const override;
		virtual bool Is_Move_Override(void) const override;
		virtual DirType Turret_Facing(void) const override;
		virtual bool Is_Ready_To_Cloak(void) const override;
		virtual bool Should_Uncloak(void) const override;
		virtual DirType Barrel_Pitch(AbstractClass * target) const override;
		virtual Cell Find_Exit_Cell(TechnoClass const * techno) const override;
		virtual Coord Turret_Coord(int which=0) const override;
		virtual InfantryTypeClass const * Crew_Type(void) const override;
		virtual int Pip_Count(void) const override;
		virtual bool Can_Player_Move(void) const override;
		virtual ActionType What_Action(ObjectClass const * target, bool disallow_force = false) const override;
		virtual ActionType What_Action(Cell const & cell, bool check_fog = false, bool disallow_force = false) const override;
		virtual bool Can_Repair(void) const override;
		virtual bool Can_Demolish(void) const override;
		bool Can_Upgrade(BuildingTypeClass const * upgrade, HouseClass const * upgrader) const;
		bool Can_Redeploy(void) const;
		bool Can_Toggle_Power(void) const;
		bool Add_Upgrade(void);
		bool Remove_Upgrade(void);
		void Sell_All_Upgrades(void);
		virtual ObjectTypeClass const * Class_Of(void) const override;
		virtual char const * Full_Name(void) const override;
		virtual DirType Fire_Direction(void) const override;
		virtual bool Considered_Vehicle(void) const override;
		virtual bool Is_Radar_Visible(DetectedType & detected) const override;
		int Set_Turret_Frame(void);
		void Set_Turret_Index(int index);
		int Shape_Number(void) const;
		int Power_Output(void) const;
		int Power_Drain(void) const;
		Cell Check_Point(CheckPointType cp) const;
		bool Is_Powered_On(void) const;
		SuperWeaponType Fetch_Super_Weapon(void) const;
		SuperWeaponType Fetch_Super_Weapon2(void) const;
		bool Grants_Super_Weapon(SuperWeaponType super) const;
		bool Should_Fog(void) const;
		Matrix3D Get_Barrel_Matrix(void) const;

		/*
		**	Coordinate inquiry functions. These are used for both display and
		**	combat purposes.
		*/
		virtual Coord Target_Coord(void) const override;
		virtual Coord Docking_Coord(void) const override;
		virtual Coord Render_Coord(void) const override;
		virtual Coord Fire_Coord(int which) const override;
		virtual Coord Center_Coord(void) const override;
		virtual Coord Destination_Coord(void) const override;
		virtual int Sort_Y(void) const override;
		virtual Coord Exit_Coord(void) const override;

		Coord Voxel_Fire_Coord(int which, bool just_fired) const;

		/*
		**	Object entry and exit from the game system.
		*/
		virtual void Init(void) override;
		virtual void Detach(AbstractClass const * target, bool all) override;
		virtual void Detach_All(bool all=true) override;
		virtual void Grand_Opening(bool captured = false);
		virtual void Update_Buildables(void);
		virtual MoveType Can_Enter_Cell(CellClass const * cell, FacingType dir = FACING_NONE, int cell_height = -1, CellClass const * = 0, bool = true) const override;
		virtual bool Unlimbo(Coord const & , Dir256 dir = DIR_N) override;
		virtual bool Limbo(void) override;
		void Reserve_Base_Area(bool=false);
		void Release_Base_Area(void);

		/*
		**	Display and rendering support functionality. Supports imagery and how
		**	object interacts with the map and thus indirectly controls rendering.
		*/
		virtual VisualType Visual_Character(bool raw = false, HouseClass const * = NULL) const override;
		virtual void Set_Occupy_Bit(Coord const & coord) override;
		virtual void Clear_Occupy_Bit(Coord const & coord) override;
		virtual int Exit_Object(TechnoClass * base) override;
		ExitResultType Exit_Through_Other_Factory(TechnoClass * base);
		virtual bool Render(Rect &, bool forced, bool extras_only) const override;
		virtual void Draw_It(Point2D const & point, Rect const & cliprect) const override;
		virtual void Editor_Draw_It(Point2D const & point, Rect const & cliprect) const override;
		virtual bool Mark(MarkType mark=MARK_CHANGE) override;
		virtual Rect Get_Render_Rect(void) override;
		virtual void Draw_Radial_Indicator(void) const override;
		void Draw_Overlays(Point2D const & point, Rect const & cliprect) const;
		void Begin_Mode(BStateType bstate);
		virtual void Draw_Extras(Point2D &point, Rect &rect);
		virtual DirType Aim_Direction(AbstractClass * target) const;
		void Make_Fogged(DynamicVectorClass<FoggedObjectClass *> * fogged_objects = NULL, CellClass * cellptr = NULL, bool fade = false);
		void Charge_Turret(void);
		void Discharge_Turret(void);

		/*
		**	User I/O.
		*/
		virtual bool Active_Click_With(ActionType action, ObjectClass * object, bool) override;
		virtual bool Active_Click_With(ActionType action, Cell const & cell, bool) override;
		virtual void Clicked_As_Target(int = 7) override;

		/*
		**	Combat related.
		*/
		virtual void Death_Announcement(TechnoClass const * source=0) const override;
		virtual FireErrorType Can_Fire(AbstractClass *, int which) const override;
		virtual AbstractClass * Greatest_Threat(ThreatType threat, Coord const & coord, bool) const override;
		virtual ResultType Take_Damage(int & damage, int distance, WarheadTypeClass const * warhead, TechnoClass * source=0, bool forced=false, bool=false) override;
		virtual bool Captured(HouseClass * newowner) override;
		virtual WeaponDataStruct const * Get_Class_Weapon_Data(int which=0) const override;
		virtual bool Is_Turret_Equipped() const override;
		void Update_Radar_Spied(void);
		void Spied_By(HouseClass * house);

		void Update_FS_Wall_State(void);
		bool Crossing_Firestorm(ObjectClass * object, bool do_damage);

		int Anti_Air_Defense_Value(void);
		int Anti_Armor_Defense_Value(void);
		int Anti_Infantry_Defense_Value(void);

		/*
		**	AI.
		*/
		void Charging_AI(void);
		void Rotation_AI(void) {}
		void Factory_AI(void);
		void Repair_AI(void);
		void Produce_Cash_AI(void);
		void Animation_AI(void);
		virtual bool Revealed(HouseClass * house) override;
		virtual void Repair(int control) override;
		virtual void Sell_Back() override;
		virtual RadioMessageType Receive_Message(RadioClass * from, RadioMessageType message, intptr_t & param) override;
		virtual void AI(void) override;
		virtual void Cloaking_AI(bool fast) override;
		virtual void Assign_Target(AbstractClass * target) override;
		virtual void Do_Destruction(TechnoClass * last_contact, TechnoClass * source, bool forced, Cell const * offset);
		virtual bool Toggle_Primary(void);
		bool Is_Primary_For(ProdCategoryType category) const;
		virtual unsigned entry_380(void); // Unused.
		void Turn_On(void);
		void Turn_Off(void);
		void Power_On(void);
		void Power_Off(void);
		bool Open_Gate(void);
		bool Is_Gate_Open(void) const;
		bool Is_Blocked_By_Occupier(void);
		int Flush_For_Placement(TechnoClass * techno, Cell const & cell);
		void Enable_Cloak_Generator(void);
		void Disable_Cloak_Generator(void);
		bool Cover_Cloak_Cell(int index, CellClass * cellptr, bool cover);
		void Update_Sensor_Array(void);
		virtual int Sensor_Radius(void) const override;
		virtual void Set_Owner(HouseClass * newowner) override;

		virtual bool Ready_To_Commence(void) override;
		virtual int Do_MISSION_UNLOAD(void) override;
		virtual int Do_MISSION_REPAIR(void) override;
		virtual int Do_MISSION_ATTACK(void) override;
		virtual int Do_MISSION_HARVEST(void) override;
		virtual int Do_MISSION_GUARD(void) override;
		virtual int Do_MISSION_GUARD_AREA(void) override;
		virtual int Do_MISSION_CONSTRUCTION(void) override;
		virtual int Do_MISSION_DECONSTRUCTION(void) override;
		virtual int Do_MISSION_MISSILE(void) override;
		virtual int Do_MISSION_OPEN(void) override;
		bool Can_Be_Undeployed(void);
		virtual int Apparent_Brightness(int brightness = 1000) const override;
		virtual void Assign_Destination(AbstractClass * target, bool = true) override;
		void Assign_Rally_Point(Cell const & cell);
		AbstractClass * Rally_Point_For(TechnoClass const * techno) const;
		AbstractClass * Rally_Destination_For(TechnoClass const * techno, Cell const & from) const;
		virtual bool Enter_Idle_Mode(bool initial=false,  bool = true) override;
		virtual void Radar_Track(void) override;
		virtual void Radar_Untrack(void) override;
		virtual void Plot_On_Radar(void) const override;

		bool Clear_Weapons_Factory_Bib(void);

		void Init_Laser_Fence(void);
		void Update_Laser_Fence_Connections(int explode);
		BuildingClass * Find_Laser_Fence_Post(FacingType dir, bool connected, int range);
		static void Init_All_Laser_Fences(void);
		void Connect_Laser_Fence(FacingType dir);
		void Disconnect_Laser_Fence(FacingType dir, bool explode);
		static void Unlimbo_Laser_Fence_Helper(Cell const & cell);
		void Init_Laser_Fence_Frame(void);
		void Toggle_Laser_Fence_Post(bool force);

		int Get_Firestorm_Wall_Frame(void);

		void Begin_Anim(BAnimType anim, bool damaged, int delay = 0);
		void Set_Anim_Coords(void);
		void Create_Anim(char const * name, BAnimType anim, bool damaged, int delay);
		void Detach_Anim(AnimClass * anim);
		void End_Anim(BAnimType anim);
		void Set_Anim_Damage_State(bool damaged);
		void Set_Anim_Drawer(ConvertClass * drawer, int brightness);
		void Update_Anim_Appearance(void);
		void Set_Anim_Translucency(int translucency);
		bool Anim_Active(BAnimType anim) { return(Anims[anim] != NULL); }
		void Exit_Object_After_Repairs_Done();
		void Undeploy();
		bool Should_Enable_AI_Repair(void) const;
		virtual bool Can_Deploy_Now(void) const override;

		/*
		**	Scenario and debug support.
		*/
#ifdef _DEBUG
		virtual void Debug_Dump(MonoClass *mono) const override;
#endif

		/*
		**	File I/O.
		*/
		static void Read_INI(CCINIClass const & ini);
		static void Write_All(CCINIClass & ini);
		void Write_INI(CCINIClass & ini);

	private:
		void Drop_Debris(AbstractClass * source = NULL);
		AircraftClass * Place_Free_Aircraft(AircraftTypeClass const * type);
		void Place_Free_Unit(void);
		void Produce_Cash_Startup(void);

		Cell Find_Vehicle_Exit_Cell(TechnoClass const * techno) const;
		void Assign_Default_Naval_Rally_Point(void);

		ExitResultType Exit_Aircraft_At_Building(TechnoClass * base);
		ExitResultType Exit_Aircraft_From_Map_Edge(TechnoClass * base);
		ExitResultType Exit_From_Weapons_Factory(TechnoClass * base);
		ExitResultType Exit_Vehicle_Beside(TechnoClass * base);
		ExitResultType Exit_From_Unit_Factory(TechnoClass * base);
		ExitResultType Exit_From_Barracks(TechnoClass * base);
		ExitResultType Exit_From_Refinery(TechnoClass * base);
		ExitResultType Place_Computer_Building(TechnoClass * base);

		static char const * const INI_NAME;
};

void Adjust_House_Power(HouseClass * house);
BuildingClass * Find_Unit_Repair_Facility(HouseClass * house, TechnoClass * obj);


inline BuildingClass * AbstractClass::As_BuildingClass(void)
{
	return(dynamic_cast<BuildingClass *>(this));
}


inline BuildingClass const * AbstractClass::As_BuildingClass(void) const
{
	return(dynamic_cast<BuildingClass const *>(this));
}
