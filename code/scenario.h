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

/* $Header: /CounterStrike/SCENARIO.H 1     3/03/97 10:25a Joe_bostic $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : SCENARIO.H                                                   *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : 02/26/96                                                     *
 *                                                                                             *
 *                  Last Update : February 26, 1996 [JLB]                                      *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#pragma once

#include "addon.h"
#include "coord.h"
#include "ftimer.h"
#include "random.h"
#include "scenfile.h"
#include "special.h"
#include "stimer.h"
#include "timer.h"
#include "typelist.h"
#include "types.h"

#include "campaign.hh"
#include "diff.hh"
#include "house.hh"
#include "side.hh"
#include "theater.hh"
#include "theme.hh"
#include "vq.hh"
#include "waypoint.hh"

#include <cstdlib>
#include <vector>

#define SCEN_LOCAL_COUNT 50
#define SCEN_GLOBAL_COUNT 50

class CRCEngine;
class INIClass;
class SaveStreamClass;
class TechnoTypeClass;
class AbstractClass;
class CellClass;
class ObjectClass;

namespace StateHash
{
	struct Checkpoint;
}


/*
**	This class holds the information about the current game being played. This information is
**	global to the scenario and is generally of a similar nature to the information that was held
**	in the controlling scenario INI file.
*/
class ScenarioClass {
	public:

		// Constructor.
		ScenarioClass(void);
		void Set_Scenario_Name(char const * name);
		void Reset(void);

		int Get_Unique_ID(void);

		bool Fetch_Global_Value(int global, bool & value);
		bool Fetch_Global_Value(char const * variable_name, bool & value);
		bool Set_Global_To(int global, bool value);
		bool Set_Global_To(char const * variable_name, bool value);
		int Global_From_Name(char const * variable_name);
		bool Read_Global_INI(CCINIClass const & ini);

		int Used_Local_Count(void);
		bool Fetch_Local_Value(int index, bool & value);
		bool Fetch_Local_Value(char const * variable_name, bool & value);
		bool Set_Local_To(int index, bool value);
		bool Set_Local_To(char const * variable_name, bool value);
		int First_Unused_Local(void) const;
		int Local_From_Name(char const * variable_name);
		bool Read_Local_INI(CCINIClass const & ini);
		bool Write_Local_INI(CCINIClass & ini) const;

		bool Read_INI(CCINIClass const & ini);
		bool Write_INI(CCINIClass & ini, bool mplayer=false) const;

		void Save(SaveStreamClass & stream) const;
		void Load(SaveStreamClass & stream);

		void Serialize(SaveStreamClass & stream);

		void Compute_CRC(CRCEngine & crc, std::vector<StateHash::Checkpoint> * checkpoints = nullptr) const;

		bool Is_Campaign_Base_AI(void) const;

		Cell Get_Waypoint_Cell(WAYPOINT waypoint) const;
		Coord Get_Waypoint_Coord(WAYPOINT waypoint) const;
		CellClass * Get_Waypoint_CellClass(WAYPOINT waypoint) const;
		AbstractClass * Get_Waypoint_Target(WAYPOINT waypoint) const;

		char const * First_Unused_Waypoint_Name(void) const;

		void Read_Waypoints(CCINIClass const & ini);
		void Flag_Waypoint_Cells(void);
		void Write_Waypoints(CCINIClass & ini) const;

		bool Is_Valid_Waypoint(WAYPOINT waypoint) const;
		void Set_Waypoint(WAYPOINT waypoint, Cell cell);
		void Clear_Waypoint(WAYPOINT waypoint);
		void Clear_All_Waypoints(void);

	public:

		/*
		**	This class records the special command override options that C&C
		**	supports.
		*/
		SpecialClass Special;

		char NextScenarioName[_MAX_PATH];
		char AltNextScenarioName[_MAX_PATH];	// Used if global variable 1 is set.

		WAYPOINT Home;
		WAYPOINT AltHome;	// Used if global variable 0 is set.

		int UniqueID;

		/*
		**	This is the source of the random numbers used in the game. This controls
		**	the game logic and thus must be in sync with any networked machines.
		*/
		Random2Class RandomNumber;

		/*
		**	This is the difficulty setting of the game.
		*/
		// For the AI, DIFF_EASY is the strongest setting.
		DiffType Difficulty;    // For human player.
		DiffType CDifficulty;   // For computer players.

		/*
		**	This is the main mission timer. This is the timer that is reset at the
		**	start of the mission. It, effectively, holds the elapsed time of the
		**	mission.
		*/
		mutable TTimerClass<SystemTimerClass> ElapsedTimer;

	private:
		/*
		**	This is an array of waypoints; each waypoint corresponds to a letter of
		**	the alphabet, and points to a cell number.  -1 means unassigned.
		**	The CellClass has a bit that tells if that cell has a waypoint attached to
		**	it; the only way to find which waypoint it is, is to scan this array.  This
		**	shouldn't be needed often; usually, you know the waypoint & you want the CELL.
		*/
		Cell Waypoint[WAYPT_COUNT];
	public:

		/*
		**	This holds the system wide mission countdown timer. Time based missions
		**	are governed by this timer. Various trigger events can modify and examine
		**	this timer. The current value of this timer will display on the game
		**	screen.
		*/
		CDTimerClass<FrameTimerClass> MissionTimer;

		/*
		**	The shroud regrowth (if enabled) is regulated by this timer. When the
		**	timer expires, the shroud will regrow one step.
		*/
		CDTimerClass<FrameTimerClass> ShroudTimer;

		CDTimerClass<FrameTimerClass> FogTimer;

		CDTimerClass<FrameTimerClass> IceGrowthTimer;

		CDTimerClass<FrameTimerClass> AmbientChangeTimer;

		/*
		**	The scenario number.
		*/
		int Scenario;

		/*
		**	The theater of the current scenario.
		*/
		TheaterType Theater;

		/*
		**	The full name of the scenario (as it exists on disk).
		*/
		char ScenarioName[_MAX_PATH];

		ScenarioFileClass SourceFile;

		/*
		**	Description of the scenario.
		*/
		char Description[DESCRIP_MAX];

		/*
		**	The filename of the introduction movie.
		*/
		VQType IntroMovie;

		/*
		**	The filename of the briefing movie.
		*/
		VQType BriefMovie;

		/*
		**	The filename of the movie to play if the scenario is won.
		*/
		VQType WinMovie;

		/*
		**	The filename of the movie to play if the scenario is lost.
		*/
		VQType LoseMovie;

		/*
		**	The filename of the movie to play right after the briefing and
		**	just before the game.
		*/
		VQType ActionMovie;

		VQType PostScoreMovie;

		VQType PreMapSelectMovie;

		/*
		**	This is the full text of the briefing. This text will be
		**	displayed when the player commands the "restate mission
		**	objectives" operation.
		*/
		char BriefingText[1024];

		/*
		**	This is the theme to start playing at the beginning of the action
		**	movie. A score started in this fashion will continue to play as
		**	the game progresses.
		*/
		ThemeType TransitTheme;

		HousesType PlayerHouse;
		SideType PlayerSide;

		char LoadScreen[_MAX_PATH];
		// Position of the loading bars in LoadScreen. If either is 0, the default position is used.
		int LoadScreenX;
		int LoadScreenY;

		/*
		**	The percentage of money that is allowed to be carried over into the
		**	following scenario.
		*/
		double CarryOverPercent;	// 0 to 1.

		/*
		**	This specifies the maximum amount of money that is allowed to be
		**	carried over from the previous scenario. This limits the amount
		**	regardless of what the carry over percentage is set to.
		*/
		int CarryOverCap;	// -1 means no limit.

		/*
		**	This is the percent that the computer controlled base is to be
		**	built up to at the scenario start.
		*/
		int Percent;	// Unused.

		struct ScenarioFlagType {
			char VariableName[40];
			bool Value;

			template<typename S>
			void Serialize(S & stream)
			{
				stream.Serialize(VariableName);
				stream.Serialize(Value);
			}
		};

		/*
		**	Global flags that are used in the trigger system and are persistent
		**	over the course of the game.
		*/
		ScenarioFlagType GlobalFlags[SCEN_GLOBAL_COUNT];

		ScenarioFlagType LocalFlags[SCEN_LOCAL_COUNT];

		/*
		**	This records the bookmark view locations the player has recorded.
		*/
		Cell Views[4];

		/*
		**	This is the number of active passable bridges in the current game.
		*/
		int BridgeCount;	// Unused.

		bool IsFreeRadar;

		bool IsFreeRadarOnLowPower;

		bool IsTrainCargo;

		bool IsTibGrowth;
		bool IsVeinGrowth;
		bool IsIceGrowth;

		/*
		**	If a bridge has been destroyed, then this flag will be set to true.
		**	If there is a trigger that depends on this, it might be triggered.
		*/
		bool IsBridgeChanged;

		/*
		**	If a global has changed and global change trigger events must be
		**	processed, then this flag will be set to true.
		*/
		bool IsGlobalChanged;

		bool IsAmbientLightChanged;

		/*
		**	If this scenario is to be the last mission of the game (for this side), then
		**	this flag will be true.
		*/
		bool IsEndOfGame;

		/*
		**	If the mission countdown timer is to be inherited from the previous
		**	scenario, then this flag will be set to true.
		*/
		bool IsInheritTimer;

		/*
		**	If the score screen (and "mission accomplished" voice) is to be skipped when
		**	this scenario is finished, then this flag will be true.
		*/
		bool IsSkipScore;

		/*
		**	If this is to be a one time only mission such that when it is completed, the game
		**	will return to the main menu, then this flag will be set to true.
		*/
		bool IsOneTimeOnly;

		/*
		**	If the map selection is to be skipped then this flag will be true. If this
		**	ins't a one time only scenario, then the next scenario will have the same
		**	name as the current one but will be for variation "B".
		*/
		bool IsNoMapSel;

		/*
		**	If trucks are supposed to drop wood crates when they explode, then this flag
		**	will be set to true.
		*/
		bool IsTruckCrate;

		/*
		**	If the initial money is to be assigned as ore in available silos, then
		**	this flag will be set to true.
		*/
		bool IsMoneyTiberium;

		bool IsTiberiumDeathToVisceroid;

		bool IsIgnoreGlobalAITriggers;

		bool IsMultiplayerOnly;	// Unused.

		bool IsMPAIBaseNodes;

		bool IsRandom;	// The map was generated.

		bool IsCrateBeenPickedUp;

		/*
		**	This is the fading countdown timer.  As this timer counts down, the
		**	fading to b&w or color will progress.  This timer represents a
		**	percentage of the Options.Get_Saturation() to fade towards.
		*/
		CDTimerClass<FrameTimerClass> FadeTimer;	// Unused.

		CampaignType Campaign;

		int StartingDropships;

		TypeList<TechnoTypeClass *> AllowableUnits;
		TypeList<int> AllowableUnitMaximums;	// Per entry of AllowableUnits. -1 means no limit.
		TypeList<int> AllowableUnitCounts;

		// The ambient light and the tints are in percent: 100 is normal.
		int AmbientLight;

		int CurrentAmbientLight;

		int DesiredAmbientLight;	// CurrentAmbientLight changes to this value over time.

		int RedTint;
		int GreenTint;
		int BlueTint;

		// NORMAL_LIGHT is 1.0 in the INI file. GroundLight is subtracted, LevelLight is added per
		// height level.
		int GroundLight;
		int LevelLight;

		// Used during an ion storm.
		int IonAmbientLight;
		int IonRedTint;
		int IonGreenTint;
		int IonBlueTint;
		int IonGroundLight;
		int IonLevelLight;

		bool IsReadingScenario;

		int InitTime;	// Unused.

		AddonType RequiredAddOn;

		SideType SpeechSide;

		unsigned short Stage;	// ID of the current stage on the map selection.

		bool IsInputLocked;
};


void Write_Scenario_INI(char const * root, bool mplayer=false);

enum class ScenarioState {
	Ok,
	NotRead,
	TerrainDamaged,
};

ScenarioState Read_Scenario_INI(CCINIClass const & ini, bool is_mapgen=false);
SideType Side_For_Player(void);
int Scan_Place_Object(ObjectClass * obj, Cell const & cell, int min_dist = 1, int max_dist = 31);
void Draw_Player_Choices(void);
void Assign_Houses(void);

void Post_Load_Game(void);
bool End_Game(void);
bool Read_Scenario(char const * root);
bool Start_Scenario(char const * name, bool briefing, CampaignType campaign);
HousesType Select_House(void);
void Clear_Scenario(void);
void Do_Lose(void);
void Do_Win(void);
void Do_Restart(void);
void Do_Abort(void);
void Fill_In_Data(void);
bool Restate_Mission(char const * name, int button1, int button2);

void Lock_Scenario_Input(void);
void Unlock_Scenario_Input(void);

void Pause_Scenario(void);
void Resume_Scenario(void);

int Adjust_To_CPU_Timing(int time);
void Toggle_Display_Mode(bool ingame);

extern ScenarioClass * Scen;
extern unsigned int ScenarioCRC;
