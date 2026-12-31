/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "launch/launchmessages.h"

#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <variant>
#include <vector>


namespace Launch
{
	// Where a launch request is wrong.
	struct FaultSite {
		int Player = -1;	// Index in the list of players. -1 if it isn't about a player.
		std::string Field;	// Such as network.port. Can be empty.
	};

	class Game;
	class Machine;
}


// The settings of a game, which are the same on all computers.
class Launch::Game
{
	public:

		static constexpr int PLAYER_MAX = 8;
		static constexpr int START_MAX = 8;

		// The same as in the engine. launcher_apply.cpp checks these.
		static constexpr int GAME_SPEED_COUNT = 7;
		static constexpr int DIFFICULTY_COUNT = 3;
		static constexpr int NAME_LENGTH_MAX = 63; // In bytes.

		struct PlayerType {
			std::string Name;
			bool Human = false;
			bool Observer = false;
			// -1 is random for these three.
			int Country = 0;
			int Color = 0;
			int Start = 0;
			std::optional<int> AILevel;	// 0 is the hardest. If it isn't set, AIDifficulty is used.
			std::vector<int> Allies;	// Indexes in the list of players.
		};

		struct OptionsType {
			bool AlliesAllowed = false;
			bool AttackNeutralUnits = false;
			bool AutoDeployMCV = false;
			bool Bases = true;
			bool BridgeDestruction = true;
			bool BuildOffAlly = false;
			bool CoachMode = false;
			bool Crates = false;
			bool FogOfWar = false;
			bool HarvesterTruce = false;
			bool MCVRedeploy = true;
			bool MultiEngineer = false;
			bool PlayMovies = false;
			bool ScrapMetal = false;
			bool SharedControl = false;
			bool ShortGame = false;
			bool SurrenderOnDisconnect = true;
			int AIDifficulty = 1; // 0 is the easiest, unlike AILevel.
			int Credits = 10000;
			int TechLevel = 10;
			int UnitCount = 0;

			bool Firestorm = true;
			int GameSpeed = 0;

			int Campaign = -1;
			int CampaignPlayerDifficulty = 1;	// 0 is the easiest.
			int CampaignComputerDifficulty = 1;	// 0 is the hardest.
		};

		enum class OptionType {
			FLAG,
			NUMBER,
		};

		static constexpr unsigned KIND_CAMPAIGN = 1u << 0;
		static constexpr unsigned KIND_SKIRMISH = 1u << 1;
		static constexpr unsigned KIND_MULTIPLAYER = 1u << 2;

		struct OptionEntry {
			char const * Key;
			OptionType Type;
			unsigned Kinds; // KIND_ flags of the games that have this option.
			std::variant<bool OptionsType::*, int OptionsType::*> Member;
			std::int64_t Lowest;
			std::int64_t Highest; // For Campaign, LimitsType::Campaigns is used instead.
		};

		struct LimitsType { // How many the rules have.
			int Countries = 0;
			int Colors = 0;
			int Campaigns = 0;
			int GlobalFlags = 0;
		};

		static std::span<OptionEntry const> Option_Table(void);
		bool From_Message(Launch::Message::Game const & message, LimitsType const & limits, std::string & fault, Launch::FaultSite * site = nullptr);
		Launch::Message::Game To_Message(void) const;
		int Human_Count(void) const;

		Launch::GameKind Kind = Launch::GameKind::UNKNOWN;
		std::optional<std::uint32_t> Seed;
		std::vector<PlayerType> Players;
		OptionsType Options;
		bool Anonymous = false;
		std::vector<int> GlobalFlags;
};


// The settings that are different on each computer.
class Launch::Machine
{
	public:

		// In ticks of 16 ms.
		static constexpr int TIMEOUT_MIN = 60;
		static constexpr int TIMEOUT_MAX = 36000;
		static constexpr int CONNECT_TIMEOUT_DEFAULT = 3600;
		static constexpr int RECONNECT_TIMEOUT_DEFAULT = 2400;

		struct PeerType {
			int Player = 0;
			std::string Address;
			// With a tunnel, this is the number of the player on the tunnel and can be negative.
			int Port = 0;
		};

		struct TunnelType {
			std::string Address;
			int Port = 0;
		};

		struct NetworkType {
			// With a tunnel, this is our number on the tunnel and can be negative.
			int Port = 0;
			std::vector<PeerType> Peers;
			std::optional<TunnelType> Tunnel;
			int ConnectTimeout = CONNECT_TIMEOUT_DEFAULT;
			int ReconnectTimeout = RECONNECT_TIMEOUT_DEFAULT;
		};

		bool From_Request(Launch::Message::Play const & request, Launch::Game const & game, std::string & fault, Launch::FaultSite * site = nullptr);
		bool From_Load(Launch::Message::Load const & request, bool network, std::string & fault, Launch::FaultSite * site = nullptr);
		static int Timeout_Ticks(std::uint32_t milliseconds, int fallback);

		int LocalPlayer = 0;
		bool Host = false;
		std::string MapPath; // When loading, the name of the saved game.
		std::string MapName;
		std::string GameMode;
		int AutosaveInterval = 0; // In frames. 0 is off.
		int NextCampaignAutosave = 0;
		int NextSkirmishAutosave = 0;
		bool SkipScoreScreen = false;
		bool WriteStatistics = false;
		std::uint32_t GameId = 0;
		std::string MapHash;
		std::string DifficultyName;
		std::string LoadScreen;
		std::optional<int> LoadScreenX;
		std::optional<int> LoadScreenY;
		std::optional<NetworkType> Network;
		Launch::Message::Recording Recording;

		// These two don't come from the request. Standalone means that all players are on this
		// computer.
		bool Standalone = false;
		bool Playback = false;
};


namespace Launch
{
	bool Fault(std::string & fault, char const * format, ...);
	bool Is_Address(std::string const & text);
	bool Is_Tunnel_Number(int value);

	bool Can_Combine_Switches(char const * launch_switch, char const * other, std::string & reason);
	bool Can_Run_Request(RequestFault fault, Message::Request const & request, std::string & reason);
	bool Can_Play_Setup(Game const & game, Machine const & machine, std::string & fault);
	bool Set_Up_Picture(Message::Picture const & picture, bool campaign_map, Game::LimitsType const & limits, Game & game, Machine & machine, std::string & fault, FaultSite * site = nullptr);
	bool Is_Headless(Message::Request const & request);
	bool From_Recording(Message::Game const & recorded, std::optional<std::uint32_t> recorder, Message::Game & request, int & local, std::string & fault);
	int Exit_Code_Of(ResultCode code);

	// The values of a player after the game has replaced the random ones.
	struct SeatType {
		std::uint32_t House = 0;
		std::string CountryName;
		int Country = 0;
		int Color = 0;
		std::optional<int> Start;
	};

	Message::Game To_Recording(Message::Game launch, std::vector<SeatType> const & seats, int local, std::uint32_t & recorder);

	enum class ScenarioEnd {
		LEFT,
		WON,
		LOST,
		DESYNC,
		CONNECTION_LOST,
		WAIT_CANCELLED,
		START_MISMATCH, // The computers started with different settings.
	};

	// A house at the end of a game.
	struct HouseEndType {
		bool IsPlaying = false;		// Not a neutral house or an observer.
		bool IsLocal = false;
		bool IsCampaign = false;
		bool HasLeft = false;
		bool CanWin = false;		// The house is alive, or an ally can still win for it.
		bool HasEnemy = false;		// An enemy is alive.
	};

	Message::ScenarioResult Scenario_Result(std::string const & map_path);
	void Close_Scenario(Message::ScenarioResult & entry, ScenarioEnd end, bool all_loaded, bool observer, std::uint32_t frame);
	GameOutcome House_Outcome(HouseEndType const & house, ScenarioEnd end);
	ResultCode Scenario_End_Code(ScenarioEnd end, bool all_loaded);
	Message::Result Crash_Result(Message::Result const & result);

	// For files that include sun.h. They can't include launchfields.hh, because sun.h has a macro with
	// the name NETWORK.
	extern std::uint32_t const RESULT_CRASH_PATH_FIELD;
}
