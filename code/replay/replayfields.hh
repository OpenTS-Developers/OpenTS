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

// These numbers are in the files, so they must match docs/replay/replay.proto. Only OpenTS uses
// StartState and the numbers from 100 on, which docs/replay/REPLAY-FORMAT.md lists.

namespace Replay::Field
{
	namespace RecordingInfo
	{
		constexpr std::uint32_t ENGINE = 1;
		constexpr std::uint32_t ENGINE_VERSION = 2;
		constexpr std::uint32_t DATA_VERSION = 3;
		constexpr std::uint32_t PACKAGE = 4;
		constexpr std::uint32_t PACKAGE_VERSION = 5;
		constexpr std::uint32_t FILES = 6;
		constexpr std::uint32_t RECORDED_AT = 7;
		constexpr std::uint32_t RECORDER = 8;
		constexpr std::uint32_t MAP_NAME = 9;
		constexpr std::uint32_t MAP_PATH = 10;
		constexpr std::uint32_t MAP_SHA256 = 11;
		constexpr std::uint32_t GAME_MODE = 12;
		constexpr std::uint32_t SEAL_VERSION = 13;
		constexpr std::uint32_t COLORS = 14;
		constexpr std::uint32_t INCOME_KINDS = 15;
		constexpr std::uint32_t BUILD_VERSION = 100;
		constexpr std::uint32_t BUILD_RULES = 101;
		constexpr std::uint32_t BUILD_ART = 102;
		constexpr std::uint32_t BUILD_AI = 103;
	}

	namespace PlayerColor
	{
		constexpr std::uint32_t NUMBER = 1;
		constexpr std::uint32_t RGB = 2;
	}

	namespace IncomeKind
	{
		constexpr std::uint32_t NUMBER = 1;
		constexpr std::uint32_t ID = 2;
	}

	namespace Frame
	{
		constexpr std::uint32_t SKIPPED = 1;
		constexpr std::uint32_t HASH = 2;
		constexpr std::uint32_t EVENTS = 3;
		constexpr std::uint32_t VIEW = 4;
		constexpr std::uint32_t MESSAGES = 5;
		constexpr std::uint32_t FRAME_MICROS = 6;
		constexpr std::uint32_t SAMPLES = 7;
		constexpr std::uint32_t INCOME = 8;
		constexpr std::uint32_t SEALS = 9;
		constexpr std::uint32_t DEFEATED = 10;
	}

	namespace Event
	{
		constexpr std::uint32_t TYPE = 1;
		constexpr std::uint32_t HOUSE = 2;
		constexpr std::uint32_t DUE = 3;
		constexpr std::uint32_t PAYLOAD = 4;
		constexpr std::uint32_t LOCAL = 5;
		constexpr std::uint32_t ROLE = 6;
		constexpr std::uint32_t SEALED_PAYLOAD = 7;
		constexpr std::uint32_t REJECTED = 100;
	}

	namespace StartState
	{
		constexpr std::uint32_t HASH = 1;
		constexpr std::uint32_t RANDOM_INDEX_1 = 2;
		constexpr std::uint32_t RANDOM_INDEX_2 = 3;
		constexpr std::uint32_t RANDOM_TABLE = 4;
		constexpr std::uint32_t UNIQUE_ID = 5;
		constexpr std::uint32_t HOUSE_COUNT = 6;
	}

	namespace ViewState
	{
		constexpr std::uint32_t CAMERA = 1;
		constexpr std::uint32_t SELECTION = 2;
	}

	namespace Point
	{
		constexpr std::uint32_t X = 1;
		constexpr std::uint32_t Y = 2;
	}

	namespace Selection
	{
		constexpr std::uint32_t IDS = 1;
	}

	namespace PlayerMessage
	{
		constexpr std::uint32_t HOUSE = 1;
		constexpr std::uint32_t SENDER = 2;
		constexpr std::uint32_t TEXT = 3;
		constexpr std::uint32_t COLOR = 4;
		constexpr std::uint32_t SCOPE = 5;
		constexpr std::uint32_t RECIPIENTS = 6;
		constexpr std::uint32_t SALT = 7;
	}

	namespace Income
	{
		constexpr std::uint32_t HOUSE = 1;
		constexpr std::uint32_t KIND = 2;
		constexpr std::uint32_t AMOUNT = 3;
	}

	namespace Seal
	{
		constexpr std::uint32_t THROUGH = 1;
		constexpr std::uint32_t HASH = 2;
	}

	namespace Checkpoint
	{
		constexpr std::uint32_t FRAME = 1;
		constexpr std::uint32_t CRC32 = 2;
		constexpr std::uint32_t STATE = 3;
	}

	namespace RecordingSummary
	{
		constexpr std::uint32_t LAST_FRAME = 1;
		constexpr std::uint32_t ENDED_AT = 2;
		constexpr std::uint32_t DESYNC_FRAME = 3;
		constexpr std::uint32_t COMPLETED = 4;
		constexpr std::uint32_t SEALS = 5;
		constexpr std::uint32_t ELAPSED_MICROS = 6;
		constexpr std::uint32_t GAME_MICROS = 7;
	}
}
