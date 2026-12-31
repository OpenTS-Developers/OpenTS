/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/


#pragma once

#include "launch/gamelaunch.h"
#include "launch/launchini.h"

#include <array>
#include <optional>
#include <string>


// The first ones start a launch. TIME and SEED can't be used together with LAUNCH.
enum class LaunchSwitch {
	LAUNCH,
	SPAWN,
	PICTURE,
	PICTURE_MAP,
	PICTURE_OUT,
	REPLAY,
	VERIFY_REPLAY,
	TIME,
	SEED,
	COUNT
};


// Starts what the command line asks for instead of the menu, and writes the result file.
class LauncherClass
{
	public:
		struct SetupType {
			Launch::Game Game;
			Launch::Machine Machine;
		};

		bool Is_Game_Requested(void) const;
		bool Has_Started(void) const;
		bool Is_From_Spawn_INI(void) const;
		int Session_Identity(void) const;
		bool Replaces_Menu(void) const;

		bool Parse_Switch(char const * argument);
		bool Read_Request(void);
		bool Read_Spawn_INI(void);

		bool Start(bool & gameloaded);
		bool Apply(Launch::Game const & game, Launch::Machine const & machine, std::string & fault);
		static Launch::Game::LimitsType Limits(void);
		void Announce_Master(void);
		void Start_Recording(void);
		void Finish_Recording(Launch::ScenarioEnd end);
		void Start_Playback(void);
		void Finish_Playback(void);

		void On_Scenario_Started(void);
		void On_All_Players_Loaded(void);
		void On_Scenario_Ended(Launch::ScenarioEnd end);
		void On_Frame_Begun(int frame);
		void On_Statistics_Written(std::string const & path);

		char const * Error_Text(void) const;
		bool Has_Result_File(void) const;
		int Exit_Code(void);
		void Write_Result(void);

	private:
		void Register_Crash_Result(void);
		bool Register_Crash_Result(Launch::Message::Result const & crashed);
		bool End_Launch(Launch::ResultCode code, std::string const & text);
		bool End_Launch_In_Game(Launch::ResultCode code, std::string const & text);
		bool Reject_Setting(Launch::FaultSite const & site, std::string const & fault);

		static bool Check_Saved_Game(Launch::Message::Load const & request, Launch::Machine & machine, std::string & fault, Launch::FaultSite & site);
		static bool Apply_Load(Launch::Message::Load const & request, Launch::Machine const & machine, std::string & fault);
		static bool Wire_Network(Launch::Machine const & machine, std::string & fault);
		bool Is_Set(LaunchSwitch which) const;
		std::string Switch_Value(LaunchSwitch which) const;
		std::optional<LaunchSwitch> Find_Launch_Switch(std::optional<LaunchSwitch> & other) const;
		bool Read_Launch_File(std::string & fault);
		bool Make_Request(LaunchSwitch launch_switch, std::string & fault);
		bool Read_Picture_INI(std::string const & path, Launch::Message::Picture & picture, std::string & fault);
		void Run_Picture(void);
		void Run_Verify(void);
		bool Load_Replay(void);
		bool Start_Saved_Game(void);
		bool Start_New_Game(void);
		void Verify_Replay(Launch::Message::Verify const & request);
		bool Open_Replay(std::string const & file, std::string const & map_path, Launch::ResultCode & code, std::string & message);
		Launch::NotRecorded Why_Not_Recorded(void) const;
		void Set_Recording_Result(std::string const & path, Launch::NotRecorded reason);
		void Set_Result(Launch::ResultCode code, std::string message);
		void Set_Missing_Result_Code(void);

		// Empty for options without a value.
		std::array<std::optional<std::string>, std::size_t(LaunchSwitch::COUNT)> SwitchValues;

		Launch::Message::Request Request;
		// For error messages, which name the section and the key.
		std::optional<Launch::INIConfig> FileConfig;
		bool IsStarted = false;
		int SessionIdentity = 0;
		bool IsHost = false;
		std::string ErrorText;

		// Empty if no result is needed or it has already been written.
		std::string ResultPath;
		Launch::Message::Result Result;
		bool IsScenarioRunning = false;
		bool HaveAllPlayersLoaded = false;
		std::optional<int> LastFrame;	// Of the current scenario.
		// If this is set, it replaces ResultCode::OK.
		Launch::ResultCode EndCode = Launch::ResultCode::UNKNOWN;
		// Not set for saved games.
		std::optional<SetupType> GameSetup;
};

extern LauncherClass Launcher;
