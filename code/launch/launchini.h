/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/


#pragma once

#include "house.hh"

#include <array>
#include <optional>
#include <string>

class INIClass;

namespace Launch::Message {
	struct Request;
	struct Network;
	struct Picture;
	struct Session;
}

namespace Launch {
	struct FaultSite;
	class INIConfig;

	void Read_Spawn_INI(INIClass const & ini, Message::Request & request, INIConfig & config);
	bool Read_Picture_INI(INIClass const & ini, std::string const & path, Message::Picture & picture, std::optional<INIConfig> & players, std::string & fault);
	bool Check_Listed_Players(INIConfig const & players, std::string & fault);
}


// The settings from SPAWN.INI, or from a file with the settings of a map picture.
class Launch::INIConfig
{
	public:

		static constexpr int SLOT_COUNT = 8;
		static constexpr int GLOBAL_FLAG_COUNT = 50;

		enum class LaunchType {
			Skirmish,
			Campaign,
			Multiplayer,
			Resume,
		};

		enum class OccupancyType {
			Empty,
			Human,
			Computer,
		};

		struct SlotType {
			OccupancyType Occupancy = OccupancyType::Empty;
			// 0 for [Settings], otherwise the number of the [Other...] section.
			int FilePosition = -1;
			std::string Name;
			int Color = -1;
			int Country = -1;
			// 0 is the hardest AI. -1 uses AIDifficulty.
			int Handicap = -1;
			bool IsSpectator = false;
			// -1 for a random one. This and Alliances count from 0.
			int StartingPosition = -1;
			std::array<int, SLOT_COUNT> Alliances = {-1, -1, -1, -1, -1, -1, -1, -1};
			std::string Address = "0.0.0.0";
			int Port = 0;
		};

		void Read_INI(INIClass const & ini);
		LaunchType Launch_Type(void) const;
		bool Is_Launchable(std::string & fault) const;
		std::string Describe_Fault(Launch::FaultSite const & site, std::string const & text) const;
		static int Playable_Handicap(int asked);
		std::string Computer_Name(SlotType const & slot) const;
		void To_Request(Launch::Message::Request & request) const;

		// For error messages.
		std::string File = "SPAWN.INI";

		bool IsCampaign = false;
		bool IsHost = false;
		int CampaignID = -1;

		std::string ScenarioName = "spawnmap.ini";
		std::string MapName;
		bool LoadSaveGame = false;
		std::string SaveGameName;
		int AutoSaveInterval = 0;
		int NextCampaignAutoSave = 0;
		int NextSkirmishAutoSave = 0;

		bool Bases = true;
		int Credits = 10000;
		bool BridgeDestroy = true;
		bool Crates = false;
		bool ShortGame = false;
		bool BuildOffAlly = false;
		int GameSpeed = 0;
		bool MultiEngineer = false;
		int UnitCount = 0;
		int AIPlayers = 0;
		// 0 is the easiest AI, unlike Handicap.
		int AIDifficulty = 1;
		bool AlliesAllowed = false;
		bool HarvesterTruce = false;
		bool FogOfWar = false;
		bool MCVRedeploy = true;
		bool AutoDeployMCV = false;
		int Seed = 0;
		int TechLevel = 10;
		bool Firestorm = true;
		int CampaignDifficulty = 1;
		int CampaignCDifficulty = 1;
		bool CoachMode = false;
		bool AutoSurrender = true;
		bool AttackNeutralUnits = false;
		bool ScrapMetal = false;
		bool SharedControl = false;
		bool PlayMoviesInMultiplayer = false;
		std::array<bool, GLOBAL_FLAG_COUNT> GlobalFlags = {};

		int TunnelId = 0;
		int ListenPort = 1234;
		std::string TunnelAddress = "0.0.0.0";
		// 0 if there is no tunnel.
		int TunnelPort = 0;

		// In ticks of 16 milliseconds.
		static constexpr int TIMEOUT_MIN = 60;
		static constexpr int TIMEOUT_MAX = 36000;
		int ConnTimeout = 3600;
		int ReconnectTimeout = 2400;

		bool QuickMatch = false;
		bool SkipScoreScreen = false;
		bool AINamesByDifficulty = false;
		std::string CustomLoadScreen;
		int CustomLoadScreenX = 0;
		int CustomLoadScreenY = 0;
		std::string DifficultyName;

		bool WriteStatistics = false;
		int GameID = 0;
		std::string MapHash;

		bool EnableReplayRecording = true;

		// If this is set, the game settings in the file are ignored.
		std::string ReplayFile;

		// Players, then the AI, then empty slots. The index is the number of the house.
		std::array<SlotType, SLOT_COUNT> Slots;
		int HumanCount = 0;
		int LocalSlot = 0;

	private:

		void Read_Slots(INIClass const & ini);
		void To_Session(Launch::Message::Session & session) const;
		void To_Network(Launch::Message::Network & network) const;
};
