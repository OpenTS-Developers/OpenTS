/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "deflate.h"
#include "replay/replaymessages.h"
#include "replay/replayseal.h"
#include "wwfile.h"

#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace Replay
{
	enum class WriteResult : std::uint8_t {
		OK,
		FAILED,		// Nothing more is written after this.
		REJECTED,	// The data breaks a rule of the format and wasn't written.
		STATE,		// The call isn't possible now, such as Put_Frame after Close.
	};

	// The file has to be empty and open for writing, and it can't become larger than 2 GiB. The
	// functions don't throw exceptions.
	class FileWriter
	{
		public:
			explicit FileWriter(FileClass & file);

			WriteResult Begin(Message::RecordingInfo const & info, Launch::Message::Game const & launch, ByteSpan init, std::optional<ByteSpan> map);
			WriteResult Put_Frame(std::uint32_t frame, Message::Frame record);
			WriteResult Put_Checkpoint(Message::Checkpoint const & checkpoint);
			WriteResult Flush(void);
			WriteResult Close(Message::RecordingSummary summary, Launch::Message::Statistics const * statistics);

			bool Failed(void) const { return(State == StateType::FAILED); }

		private:
			enum class StateType : std::uint8_t {
				IDLE,
				HOLDING,
				FRAMES,
				CLOSED,
				FAILED,
			};

			struct HeldCheckpoint {
				std::uint32_t Frame = 0;
				std::uint64_t RawSize = 0;
				Bytes Body;
			};

			WriteResult Begin_Body(Message::RecordingInfo const & info, Launch::Message::Game const & launch, ByteSpan init, std::optional<ByteSpan> map);
			WriteResult Put_Frame_Body(std::uint32_t frame, Message::Frame & record);
			WriteResult Put_Checkpoint_Body(Message::Checkpoint const & checkpoint);
			WriteResult Close_Body(Message::RecordingSummary & summary, Launch::Message::Statistics const * statistics);
			WriteResult Fail(void);
			bool Write_Bytes(void const * data, std::size_t size);
			bool Write_Bytes_At(std::uint64_t offset, void const * data, std::size_t size);
			bool Write_Section(std::uint32_t tag, Codec codec, ByteSpan body);
			bool Write_Section_Header(std::uint32_t tag, Codec codec, std::uint64_t stored, std::uint64_t raw);
			bool Start_File(void);
			bool Write_Frame_Bytes(ByteSpan data);
			bool Drain(void);
			bool Sync(void);

			FileClass & Output;
			StateType State;
			LimitsType Limits;
			std::uint64_t Offset;

			Bytes InfoBody;
			Bytes LaunchBody;
			Bytes InitBody;
			std::optional<Bytes> MapBody;

			std::optional<SealChain> Chain;
			std::vector<Message::Seal> Seals;
			std::optional<std::uint32_t> LastRecord;
			IncomeKindSet Kinds;

			DeflaterClass Stream;
			Bytes Pending;
			std::uint64_t FramesOffset;
			std::uint64_t FramesRaw;
			std::uint64_t FramesStored;
			std::uint32_t RecordsSinceFlush;

			std::vector<HeldCheckpoint> Checkpoints;
	};
}
