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

#include <optional>
#include <string>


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

		void Request_File(char const * path);
		void Request_Spawn_File(void);
		void Note_Switch(char const * name);

		bool Read_Request(void);

		bool Prepare(bool & gameloaded);
		bool Apply(Launch::Game const & game, Launch::Machine const & machine, std::string & fault);
		static Launch::Game::LimitsType Limits(void);
		void Announce_Master(void);

		void On_Scenario_Started(void);
		void On_All_Players_Loaded(void);
		void On_Scenario_Ended(Launch::ScenarioEnd end);

		char const * Refusal(void) const;
		bool Has_Result_File(void) const;
		void Write_Result(void);

	private:
		bool Read_Spawn_INI(std::optional<Launch::INIConfig> & config, std::string & fault);
		void Register_Crash_Result(void);
		bool Record_Refusal(Launch::ResultCode code, std::string const & text);
		bool Refuse_In_Game(Launch::ResultCode code, std::string const & text);

		static bool Can_Resume_Save(Launch::Message::Load const & request, std::string & fault, Launch::FaultSite * site);
		static bool Apply_Load(Launch::Message::Load const & request, bool & gameloaded, std::string & fault);
		static bool Wire_Network(Launch::Machine const & machine, std::string & fault);
		void Start_Picture(Launch::Message::Picture const & picture);

		std::string RequestFile;
		bool IsSpawnFileRequested = false;
		char const * ConflictingSwitch = nullptr;
		Launch::Message::Request Request;
		bool IsGameRequested = false;
		bool IsStarted = false;
		bool IsFromSpawnINI = false;
		int SessionIdentity = 0;
		bool IsHost = false;
		bool IsPicture = false;
		std::string RefusalText;

		// Empty if no result is needed or it has already been written.
		std::string ResultPath;
		Launch::Message::Result Result;
		bool IsScenarioRunning = false;
		bool HaveAllPlayersLoaded = false;
		// If this is set, it replaces ResultCode::OK.
		Launch::ResultCode EndCode = Launch::ResultCode::UNKNOWN;
		// Not set for saved games.
		std::optional<SetupType> GameSetup;
};

extern LauncherClass Launcher;
