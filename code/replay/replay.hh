/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "proto/message.h"

#include <bit>
#include <cstddef>
#include <cstdint>

// docs/replay/REPLAY-FORMAT.md describes these values.

namespace Replay
{
	inline constexpr char const * ENGINE_NAME = "opents";

	// Increase this if the INIT section, the payload of an event or a field from 100 on changes.
	// Older replays can't be played then.
	constexpr std::uint32_t REPLAY_DATA_VERSION = 1;

	constexpr std::uint32_t CONTAINER_VERSION = 1;

	// The size of a section that isn't finished yet.
	constexpr std::uint64_t OPEN_SIZE = 0xFFFFFFFFFFFFFFFFull;

	constexpr std::uint32_t SEAL_VERSION = 1;
	constexpr std::uint32_t SEAL_INTERVAL = 900;

	// The writer flushes the frames after this many records.
	constexpr std::uint32_t FLUSH_RECORDS = 60;

	// The characters are in the order of the file, so "INFO" is 0x4F464E49.
	constexpr std::uint32_t Make_Tag(char a, char b, char c, char d)
	{
		return(std::uint32_t(std::uint8_t(a)) | (std::uint32_t(std::uint8_t(b)) << 8) | (std::uint32_t(std::uint8_t(c)) << 16) | (std::uint32_t(std::uint8_t(d)) << 24));
	}

	constexpr std::uint32_t MAGIC = Make_Tag('C', 'N', 'C', 'R');
	constexpr std::uint32_t TAG_INFO = Make_Tag('I', 'N', 'F', 'O');
	constexpr std::uint32_t TAG_LNCH = Make_Tag('L', 'N', 'C', 'H');
	constexpr std::uint32_t TAG_MAP = Make_Tag('M', 'A', 'P', ' ');
	constexpr std::uint32_t TAG_INIT = Make_Tag('I', 'N', 'I', 'T');
	constexpr std::uint32_t TAG_FRMS = Make_Tag('F', 'R', 'M', 'S');
	constexpr std::uint32_t TAG_CKPT = Make_Tag('C', 'K', 'P', 'T');
	constexpr std::uint32_t TAG_STAT = Make_Tag('S', 'T', 'A', 'T');
	constexpr std::uint32_t TAG_END = Make_Tag('E', 'N', 'D', ' ');

	enum class Codec : std::uint32_t {
		STORED = 0,
		DEFLATE = 1,
	};

	// These two are in the file exactly as they are in memory. The format is little-endian.
	struct FileHeader {
		std::uint32_t Magic = MAGIC;
		std::uint32_t Version = CONTAINER_VERSION;
	};

	struct SectionHeader {
		std::uint32_t Tag = 0;
		std::uint32_t Codec = 0;
		std::uint64_t Stored = 0;	// Size of the data in the file.
		std::uint64_t Raw = 0;		// Size after decompression.
	};

	static_assert(std::endian::native == std::endian::little);
	static_assert(sizeof(FileHeader) == 8 && sizeof(SectionHeader) == 24);

	// The limits of the format for messages and sections.
	struct LimitsType : ProtoMessage::LimitsType {
		std::size_t EventsPerFrame = 16384;
		std::size_t EventPayload = 4096;	// In bytes.
		std::size_t IncomeKinds = 4096;
		std::uint64_t SmallSection = 1u << 20;	// In bytes, for INFO, LNCH and END.
		std::uint64_t LargeSection = 32u << 20;	// In bytes, for MAP, INIT and STAT.
		std::uint64_t Checkpoint = 64u << 20;
		std::uint64_t FrameRecord = 1u << 20;
	};

	// A newer version can have more values. They are kept when a file is read, so expect them.
	enum class EventRole : std::int32_t {
		NONE = 0,
		CHAT_PROOF = 1,
	};

	enum class MessageScope : std::int32_t {
		UNKNOWN = 0,
		ALL = 1,
		TEAM = 2,
		PRIVATE = 3,
		OBSERVERS = 4,
	};

	enum class ObjectCategory : std::int32_t {
		UNKNOWN = 0,
		BUILDING = 1,
		INFANTRY = 2,
		VEHICLE = 3,
		AIRCRAFT = 4,
	};

	enum class Outcome : std::int32_t {
		UNKNOWN = 0,
		WON = 1,
		LOST = 2,
		DRAW = 3,
	};

	enum class LeaveReason : std::int32_t {
		NONE = 0,
		RESIGNED = 1,
		DISCONNECTED = 2,
	};

	enum class CountKind : std::int32_t {
		UNKNOWN = 0,
		BUILT = 1,
		KILLED = 2,
		LOST = 3,
		CAPTURED = 4,
		REMAINING = 5,
	};
}
