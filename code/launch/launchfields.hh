/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include <cstdint>


// The field numbers of docs/launch/launch.proto. A test compares them.
namespace Launch::Field
{
	namespace Game
	{
		constexpr std::uint32_t KIND = 1;
		constexpr std::uint32_t SEED = 2;
		constexpr std::uint32_t PLAYERS = 3;
		constexpr std::uint32_t OPTIONS = 4;
		constexpr std::uint32_t ANONYMOUS = 5;
		constexpr std::uint32_t GLOBAL_FLAGS = 6;
	}

	namespace Player
	{
		constexpr std::uint32_t HOUSE = 1;
		constexpr std::uint32_t NAME = 2;
		constexpr std::uint32_t HUMAN = 3;
		constexpr std::uint32_t OBSERVER = 4;
		constexpr std::uint32_t COUNTRY = 5;
		constexpr std::uint32_t COUNTRY_NAME = 6;
		constexpr std::uint32_t COLOR = 7;
		constexpr std::uint32_t START = 8;
		constexpr std::uint32_t AI_LEVEL = 9;
		constexpr std::uint32_t ALLIES = 10;
		constexpr std::uint32_t RESOLVED_COUNTRY = 11;
		constexpr std::uint32_t RESOLVED_COLOR = 12;
		constexpr std::uint32_t RESOLVED_START = 13;
	}

	namespace Option
	{
		constexpr std::uint32_t KEY = 1;
		constexpr std::uint32_t NUMBER = 2;
		constexpr std::uint32_t FLAG = 3;
		constexpr std::uint32_t TEXT = 4;
	}

	namespace FileHash
	{
		constexpr std::uint32_t PATH = 1;
		constexpr std::uint32_t HASH = 2;
	}

	namespace Request
	{
		constexpr std::uint32_t VERSION = 1;
		constexpr std::uint32_t PLAY = 2;
		constexpr std::uint32_t LOAD = 3;
		constexpr std::uint32_t REPLAY = 4;
		constexpr std::uint32_t VERIFY = 5;
		constexpr std::uint32_t PICTURE = 6;
		constexpr std::uint32_t RESULT_PATH = 7;
		constexpr std::uint32_t CHANNEL = 8;
		constexpr std::uint32_t REQUEST_ID = 9;
	}

	namespace Play
	{
		constexpr std::uint32_t GAME = 1;
		constexpr std::uint32_t MAP_PATH = 2;
		constexpr std::uint32_t SESSION = 3;
		constexpr std::uint32_t NETWORK = 4;
		constexpr std::uint32_t RECORDING = 5;
		constexpr std::uint32_t FIXTURE = 6;
	}

	namespace Session
	{
		constexpr std::uint32_t LOCAL_PLAYER = 1;
		constexpr std::uint32_t HOST = 2;
		constexpr std::uint32_t AUTOSAVE_INTERVAL = 3;
		constexpr std::uint32_t NEXT_CAMPAIGN_AUTOSAVE = 4;
		constexpr std::uint32_t NEXT_SKIRMISH_AUTOSAVE = 5;
		constexpr std::uint32_t SKIP_SCORE_SCREEN = 6;
		constexpr std::uint32_t WRITE_STATISTICS = 7;
		constexpr std::uint32_t GAME_ID = 8;
		constexpr std::uint32_t MAP_HASH = 9;
		constexpr std::uint32_t MAP_NAME = 10;
		constexpr std::uint32_t GAME_MODE = 11;
		constexpr std::uint32_t LOAD_SCREEN = 12;
		constexpr std::uint32_t DIFFICULTY_NAME = 13;
	}

	namespace LoadScreen
	{
		constexpr std::uint32_t IMAGE = 1;
		constexpr std::uint32_t X = 2;
		constexpr std::uint32_t Y = 3;
	}

	namespace Network
	{
		constexpr std::uint32_t PORT = 1;
		constexpr std::uint32_t PEERS = 2;
		constexpr std::uint32_t TUNNEL = 3;
		constexpr std::uint32_t PROTOCOL = 4;
		constexpr std::uint32_t FRAME_SEND_RATE = 5;
		constexpr std::uint32_t MAX_AHEAD = 6;
		constexpr std::uint32_t CONNECT_TIMEOUT = 7;
		constexpr std::uint32_t RECONNECT_TIMEOUT = 8;
	}

	namespace Peer
	{
		constexpr std::uint32_t PLAYER = 1;
		constexpr std::uint32_t ADDRESS = 2;
		constexpr std::uint32_t PORT = 3;
	}

	namespace Tunnel
	{
		constexpr std::uint32_t ADDRESS = 1;
		constexpr std::uint32_t PORT = 2;
	}

	namespace Recording
	{
		constexpr std::uint32_t ENABLED = 1;
		constexpr std::uint32_t FILE_OUT = 2;
		constexpr std::uint32_t PACKAGE = 3;
		constexpr std::uint32_t PACKAGE_VERSION = 4;
		constexpr std::uint32_t FILES = 5;
		constexpr std::uint32_t EMBED_MAP = 6;
	}

	namespace Fixture
	{
		constexpr std::uint32_t HEADLESS = 1;
		constexpr std::uint32_t STOP_FRAME = 2;
		constexpr std::uint32_t SCRIPT_PATH = 3;
		constexpr std::uint32_t CHECKPOINT_CHECK = 4;
	}

	namespace CheckpointCheck
	{
		constexpr std::uint32_t SAVE_FRAME = 1;
		constexpr std::uint32_t RUN_FRAMES = 2;
	}

	namespace Load
	{
		constexpr std::uint32_t SAVE = 1;
		constexpr std::uint32_t SESSION = 2;
		constexpr std::uint32_t NETWORK = 3;
		constexpr std::uint32_t PLAYERS = 4;
		constexpr std::uint32_t GAME_SPEED = 5;
		constexpr std::uint32_t ANONYMOUS = 6;
	}

	namespace Replay
	{
		constexpr std::uint32_t FILE = 1;
		constexpr std::uint32_t WATCH_PLAYER = 2;
		constexpr std::uint32_t FREE_VIEW = 3;
		constexpr std::uint32_t START_FRAME = 4;
		constexpr std::uint32_t MAP_PATH = 5;
		constexpr std::uint32_t LOAD_SCREEN = 6;
	}

	namespace Verify
	{
		constexpr std::uint32_t FILE = 1;
		constexpr std::uint32_t OUT_PATH = 2;
		constexpr std::uint32_t MAP_PATH = 3;
	}

	namespace Picture
	{
		constexpr std::uint32_t MAP_PATH = 1;
		constexpr std::uint32_t OUT_PATH = 2;
		constexpr std::uint32_t GAME = 3;
		constexpr std::uint32_t VIEW_PLAYER = 4;
		constexpr std::uint32_t SHROUD = 5;
		constexpr std::uint32_t AREA = 6;
		constexpr std::uint32_t FRAMES = 7;
	}

	namespace Result
	{
		constexpr std::uint32_t REQUEST_ID = 1;
		constexpr std::uint32_t CODE = 2;
		constexpr std::uint32_t MESSAGE = 3;
		constexpr std::uint32_t SCENARIOS = 4;
		constexpr std::uint32_t STATISTICS_PATH = 5;
		constexpr std::uint32_t DIFFERENT_BUILD = 6;
		constexpr std::uint32_t UNVERIFIED = 7;
		constexpr std::uint32_t MISMATCH_FRAME = 8;
		constexpr std::uint32_t OUTPUT_PATH = 9;
		constexpr std::uint32_t CRASH_PATH = 10;
	}

	namespace ScenarioResult
	{
		constexpr std::uint32_t MAP_PATH = 1;
		constexpr std::uint32_t OUTCOME = 2;
		constexpr std::uint32_t COMPLETED = 3;
		constexpr std::uint32_t LAST_FRAME = 4;
		constexpr std::uint32_t REPLAY_PATH = 5;
		constexpr std::uint32_t NOT_RECORDED = 6;
		constexpr std::uint32_t HOUSE = 7;
		constexpr std::uint32_t ELAPSED_MICROS = 8;
		constexpr std::uint32_t STATISTICS = 9;
	}

	namespace Statistics
	{
		constexpr std::uint32_t TYPES = 1;
		constexpr std::uint32_t HOUSES = 2;
	}

	namespace ObjectType
	{
		constexpr std::uint32_t CATEGORY = 1;
		constexpr std::uint32_t INDEX = 2;
		constexpr std::uint32_t ID = 3;
		constexpr std::uint32_t NAME = 4;
		constexpr std::uint32_t COST = 5;
		constexpr std::uint32_t ICON = 6;
		constexpr std::uint32_t NAVAL = 7;
		constexpr std::uint32_t UNSCORED = 8;
		constexpr std::uint32_t INSIGNIFICANT = 9;
	}

	namespace HouseStatistics
	{
		constexpr std::uint32_t HOUSE = 1;
		constexpr std::uint32_t NAME = 2;
		constexpr std::uint32_t COUNTRY_NAME = 3;
		constexpr std::uint32_t COLOR = 4;
		constexpr std::uint32_t START = 5;
		constexpr std::uint32_t ALLIES = 6;
		constexpr std::uint32_t OUTCOME = 7;
		constexpr std::uint32_t LEAVE = 8;
		constexpr std::uint32_t FINAL = 9;
		constexpr std::uint32_t COUNTS = 10;
		constexpr std::uint32_t KILLS = 11;
		constexpr std::uint32_t CRATES = 12;
		constexpr std::uint32_t ROLE = 13;
		constexpr std::uint32_t SCORE_LINE = 14;
	}

	namespace ScoreLine
	{
		constexpr std::uint32_t SCORE = 1;
		constexpr std::uint32_t KILLS = 2;
		constexpr std::uint32_t LOSSES = 3;
		constexpr std::uint32_t ECONOMY = 4;
	}

	namespace TypeCount
	{
		constexpr std::uint32_t KIND = 1;
		constexpr std::uint32_t CATEGORY = 2;
		constexpr std::uint32_t INDEX = 3;
		constexpr std::uint32_t COUNT = 4;
	}

	namespace CrateCount
	{
		constexpr std::uint32_t ID = 1;
		constexpr std::uint32_t COUNT = 2;
	}

	namespace HouseKills
	{
		constexpr std::uint32_t HOUSE = 1;
		constexpr std::uint32_t UNITS = 2;
		constexpr std::uint32_t BUILDINGS = 3;
	}

	namespace HouseSample
	{
		constexpr std::uint32_t HOUSE = 1;
		constexpr std::uint32_t CREDITS = 2;
		constexpr std::uint32_t STORED_VALUE = 3;
		constexpr std::uint32_t SPENT = 4;
		constexpr std::uint32_t EARNED = 5;
		constexpr std::uint32_t POWER_OUTPUT = 6;
		constexpr std::uint32_t POWER_DRAIN = 7;
		constexpr std::uint32_t VEHICLES = 8;
		constexpr std::uint32_t INFANTRY = 9;
		constexpr std::uint32_t AIRCRAFT = 10;
		constexpr std::uint32_t BUILDINGS = 11;
		constexpr std::uint32_t ARMY_VALUE = 12;
		constexpr std::uint32_t BUILDING_VALUE = 13;
		constexpr std::uint32_t UNITS_KILLED = 14;
		constexpr std::uint32_t BUILDINGS_KILLED = 15;
		constexpr std::uint32_t UNITS_LOST = 16;
		constexpr std::uint32_t BUILDINGS_LOST = 17;
		constexpr std::uint32_t UNITS_BUILT = 18;
		constexpr std::uint32_t BUILDINGS_BUILT = 19;
		constexpr std::uint32_t SCORE = 20;
		constexpr std::uint32_t DEFEATED = 21;
	}
}
