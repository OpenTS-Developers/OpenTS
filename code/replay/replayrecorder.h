/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "replay/replaymessages.h"
#include "replay/replaywriter.h"

#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <vector>
class FileClass;


// Records the game to a replay file. Everything belongs to the frame of the last Begin_Frame. If
// nothing is being recorded, only Start has an effect.
class ReplayRecorderClass
{
	public:
		Replay::WriteResult Start(std::shared_ptr<FileClass> file, Replay::Message::RecordingInfo const & info, Launch::Message::Game const & launch, Replay::ByteSpan init, std::optional<Replay::ByteSpan> map, std::vector<bool> defeated);

		void Begin_Frame(int frame, int frame_rate);

		void Record_Hash(unsigned int hash);
		void Record_Defeats(std::vector<bool> const & defeated);
		void Record_Event(Replay::Message::Event event);
		void Record_Event_Result(bool ran);
		void Record_Desync(int frame);
		Replay::WriteResult Finish(bool completed, std::uint64_t ended_at, std::optional<std::uint64_t> elapsed_micros);

		// False after a write error, even before Finish.
		bool Is_Recording(void) const { return(Writer != nullptr && Result == Replay::WriteResult::OK); }

	private:
		void Write_Frame(void);

		std::shared_ptr<FileClass> File;
		std::unique_ptr<Replay::FileWriter> Writer;				// Null if nothing is being recorded.
		Replay::WriteResult Result = Replay::WriteResult::OK;	// The first error. Nothing is written after it.

		std::optional<std::uint32_t> CurrentFrame;
		Replay::Message::Frame Record;	// Of the current frame.
		std::optional<std::uint32_t> FrameMicros;
		std::uint64_t GameMicros = 0;
		std::vector<bool> Defeated;	// Indexed by house.
		std::optional<std::uint32_t> DesyncFrame;
};
