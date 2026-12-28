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

#include <cstdint>
#include <optional>
#include <vector>

// Reads the sections of a replay. We check every size in the file before we allocate memory for it.

namespace Replay
{
	enum class ReadResult : std::uint8_t {
		OK,
		NOT_REPLAY,	// The file doesn't start with CNCR.
		VERSION,	// The version of the file format is unknown.
		MALFORMED,	// The file breaks a rule of the format.
		LIMIT,		// A size or count is above our limits.
		MISSING,	// The file doesn't have this section.
		IO,			// The file couldn't be read.
		MEMORY,		// Out of memory.
	};

	struct SectionInfo {
		std::uint32_t Tag = 0;
		std::uint32_t Codec = 0;
		std::uint64_t Offset = 0;	// Of the data, from the start of the file.
		std::uint64_t Stored = 0;	// Size of the data in the file.
		std::uint64_t Raw = 0;		// Size after decompression. OPEN_SIZE if it isn't known.
		bool Open = false;			// The section goes to the end of the file, because it isn't finished or the file is cut off.
	};

	// Open the file for reading first. It can't be larger than 2 GiB. The functions don't throw
	// exceptions.
	class Reader
	{
		public:
			explicit Reader(FileClass & file, LimitsType const & limits = LimitsType());
			Reader(Reader const &) = delete;
			Reader & operator = (Reader const &) = delete;

			ReadResult Open(void);

			std::vector<SectionInfo> const & Sections(void) const { return(List); }
			SectionInfo const * Find(std::uint32_t tag) const;

			// False if the recording was never finished, for example after a crash.
			bool Complete(void) const { return(Find(TAG_END) != nullptr); }

			bool Unknown_Codec(void) const;

			ReadResult Read_Info(Message::RecordingInfo & info);
			ReadResult Read_Launch(Launch::Message::Game & launch);
			ReadResult Read_Statistics(Message::Statistics & statistics);
			ReadResult Read_Summary(Message::RecordingSummary & summary);

			ReadResult Read_Body(SectionInfo const & section, Bytes & body);

			std::vector<SectionInfo const *> const & Checkpoints(void) const { return(CheckpointList); }
			ReadResult Read_Checkpoint(SectionInfo const & section, Message::Checkpoint & checkpoint);

			ReadResult Read_Checkpoint_Frame(SectionInfo const & section, std::uint32_t & frame);

			ReadResult Check_Checkpoints(void);

			FileClass & Input(void) { return(In); }
			LimitsType const & Limits(void) const { return(Limit); }

		private:

			ReadResult Open_Sections(void);
			ReadResult Check_Structure(void) const;
			ReadResult Read_Body_Pieces(SectionInfo const & section, Bytes & body);
			ReadResult Read_Checkpoint_Body(SectionInfo const & section, Message::Checkpoint & checkpoint);
			ReadResult Read_Checkpoint_Start(SectionInfo const & section, std::uint32_t & frame);
			ReadResult Check_Checkpoint_Bodies(void);
			std::uint64_t Raw_Limit(std::uint32_t tag) const;

			template<typename T>
			ReadResult Read_Record(std::uint32_t tag, T & record);

			FileClass & In;
			LimitsType Limit;
			std::vector<SectionInfo> List;
			std::vector<SectionInfo const *> CheckpointList;
	};

	enum class FrameStep : std::uint8_t {
		RECORD,
		END,	// The end of a finished recording.
		CUT,	// The file ended first. An incomplete record is ignored.
		FAILED,	// Error has the reason.
	};

	// Reads the frames. Next returns CUT if the codec is unknown.
	class FrameReader
	{
		public:
			explicit FrameReader(Reader & reader);

			FrameStep Next(std::uint32_t & frame, Message::Frame & record);
			ReadResult Error(void) const { return(Failure); }

		private:
			FrameStep Fail(ReadResult result);
			FrameStep Next_Record(std::uint32_t & frame, Message::Frame & record);
			FrameStep End_Closed(void);
			bool Fill(void);

			Reader & Owner;
			SectionInfo Section;
			bool Present;
			InflaterClass Stream;
			Bytes Buffer;
			std::size_t Consumed;
			std::uint64_t Position;
			bool InputDone;
			bool StreamDone;
			std::int64_t Previous;
			std::optional<IncomeKindSet> Kinds;
			ReadResult Failure;
	};

	enum class SealStatus : std::uint8_t {
		VERIFIED,		// All seals are correct.
		MISMATCH,		// See FirstMismatch.
		NOT_CHECKED,	// The seal version or a codec is unknown.
		MALFORMED,		// See Error.
	};

	struct SealReport {
		SealStatus Status = SealStatus::MALFORMED;
		ReadResult Error = ReadResult::OK;
		std::size_t Compared = 0;
		std::optional<std::uint32_t> FirstMismatch;
		std::optional<std::uint32_t> FirstMisplaced;	// The seal is missing or in the wrong record.
		std::optional<std::uint32_t> LateRecord;		// The frame of a record after last_frame.
	};

	SealReport Verify_Seals(Reader & reader);

	// The results in REPLAY-FORMAT.md, and LIMIT.
	enum class FileStatus : std::uint8_t {
		COMPLETE,		// All seals are correct.
		INCOMPLETE,		// There is no END section, but all seals are correct.
		NOT_VERIFIED,	// The seal version or a codec is unknown.
		MISMATCH,		// See Seals.
		MALFORMED,		// The file breaks a rule of the format, or Error is IO or MEMORY.
		LIMIT,			// A size or count is above our limits.
		NOT_REPLAY,		// It isn't a replay, or the version of the file format is unknown.
	};

	struct FileReport {
		FileStatus Status = FileStatus::MALFORMED;
		ReadResult Error = ReadResult::OK;
		std::optional<SealReport> Seals;	// Not set if there was an error before the seals.
	};

	FileReport Verify_File(Reader & reader);
}
