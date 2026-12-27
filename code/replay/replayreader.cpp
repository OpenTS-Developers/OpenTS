/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "replay/replayreader.h"

#include "crc.h"

#include <algorithm>
#include <climits>
#include <cstdio>
#include <exception>


namespace Replay
{

namespace
{

constexpr std::size_t READ_PIECE = 64 * 1024;
constexpr std::size_t FRAME_PIECE = 4 * 1024;
constexpr std::uint64_t NO_LIMIT = ~0ull;

// Enough bytes for the first field of a checkpoint.
constexpr std::size_t CHECKPOINT_PEEK = 11;


// Every exception counts as MEMORY, so body may only throw std::bad_alloc.
template<typename Body>
ReadResult Guarded(Body body)
{
	try {
		return(body());
	} catch (std::exception const &) {
		return(ReadResult::MEMORY);
	}
}


}


FileReader::FileReader(FileClass & file, LimitsType const & limits) :
	In(file),
	Limit(limits),
	FrameFailure(ReadResult::OK)
{
}


// Returns false if the file ends before size bytes have been read.
bool FileReader::Read_Bytes_At(std::uint64_t offset, void * data, std::size_t size)
{
	if (!In.Is_Open() || offset > std::uint64_t(INT_MAX) || size > std::uint64_t(INT_MAX) - offset) {
		return(false);
	}
	return(In.Seek(int(offset), SEEK_SET) == int(offset) && In.Read(data, int(size)) == int(size));
}


std::uint64_t FileReader::Raw_Limit(std::uint32_t tag) const
{
	switch (tag) {
		case TAG_INFO:
		case TAG_LNCH:
		case TAG_END:
			return(Limit.SmallSection);

		case TAG_MAP:
		case TAG_INIT:
		case TAG_STAT:
			return(Limit.LargeSection);

		case TAG_CKPT:
			return(Limit.Checkpoint);

		default:
			return(NO_LIMIT);
	}
}


/// <summary>
/// True if INIT or FRMS has an unknown codec. Find doesn't return them then, and the seals can't be
/// checked.
/// </summary>
bool FileReader::Unknown_Codec(void) const
{
	for (SectionInfo const & section : List) {
		if ((section.Tag == TAG_INIT || section.Tag == TAG_FRMS) && !section.Is_Known_Codec()) {
			return(true);
		}
	}
	return(false);
}


SectionInfo const * FileReader::Find(std::uint32_t tag) const
{
	for (SectionInfo const & section : List) {
		if (section.Tag == tag && section.Is_Known_Codec()) {
			return(&section);
		}
	}
	return(nullptr);
}


/// <summary>
/// Call this first. If the file is cut off, the last section is ignored unless it is FRMS.
/// </summary>
ReadResult FileReader::Open(void)
{
	return(Guarded([&] { return(Open_Sections()); }));
}


ReadResult FileReader::Open_Sections(void)
{
	List.clear();
	CheckpointList.clear();
	Rewind_Frames();

	// Size would open a closed file.
	int const file_size = In.Is_Open() ? In.Size() : 0;
	if (file_size < int(sizeof(FileHeader))) {
		return(ReadResult::NOT_REPLAY);
	}
	std::uint64_t const size = std::uint64_t(file_size);
	FileHeader file_header;
	if (!Read_Bytes_At(0, &file_header, sizeof(file_header))) {
		return(ReadResult::IO);
	}
	if (file_header.Magic != MAGIC) {
		return(ReadResult::NOT_REPLAY);
	}
	if (file_header.Version != CONTAINER_VERSION) {
		return(ReadResult::VERSION);
	}

	std::uint64_t offset = sizeof(FileHeader);
	while (size - offset >= sizeof(SectionHeader)) {
		SectionHeader header;
		if (!Read_Bytes_At(offset, &header, sizeof(header))) {
			return(ReadResult::IO);
		}

		SectionInfo section;
		section.Tag = header.Tag;
		section.Codec = header.Codec;
		section.Raw = header.Raw;
		section.Offset = offset + sizeof(header);
		std::uint64_t const remaining = size - section.Offset;

		if (header.Stored == OPEN_SIZE) {
			if (section.Tag != TAG_FRMS) {
				return(ReadResult::MALFORMED);
			}
			section.Open = true;
			section.Stored = remaining;
			List.push_back(section);
			break;
		}
		if (section.Raw == OPEN_SIZE) {
			return(ReadResult::MALFORMED);
		}

		// The file is cut off. We can still use the frames up to here.
		if (header.Stored > remaining) {
			if (section.Tag == TAG_FRMS) {
				section.Open = true;
				section.Stored = remaining;
				List.push_back(section);
			}
			break;
		}

		section.Stored = header.Stored;
		if (section.Codec == std::uint32_t(Codec::STORED) && section.Stored != section.Raw) {
			return(ReadResult::MALFORMED);
		}

		// Check this even if the codec is unknown.
		if (section.Raw > Raw_Limit(section.Tag)) {
			return(ReadResult::LIMIT);
		}
		List.push_back(section);
		offset = section.Offset + section.Stored;
	}

	ReadResult const result = Check_Structure();
	if (result != ReadResult::OK) {
		return(result);
	}
	for (SectionInfo const & section : List) {
		if (section.Tag == TAG_CKPT && section.Is_Known_Codec()) {
			CheckpointList.push_back(&section);
		}
	}
	return(ReadResult::OK);
}


// Sections with an unknown codec count too.
ReadResult FileReader::Check_Structure(void) const
{
	int info = 0;
	int launch = 0;
	int map = 0;
	int init = 0;
	int frames = 0;
	int statistics = 0;
	int end = 0;
	std::size_t position = 0;

	for (SectionInfo const & section : List) {
		if (end > 0) {
			return(ReadResult::MALFORMED);
		}

		// Readers that don't know a codec still have to be able to read INFO, LNCH and END.
		if (section.Tag == TAG_END && !section.Is_Known_Codec()) {
			return(ReadResult::MALFORMED);
		}
		if (position == 0 && (section.Tag != TAG_INFO || !section.Is_Known_Codec())) {
			return(ReadResult::MALFORMED);
		}
		if (position == 1 && (section.Tag != TAG_LNCH || !section.Is_Known_Codec())) {
			return(ReadResult::MALFORMED);
		}
		position++;

		switch (section.Tag) {
			case TAG_INFO: info++; break;
			case TAG_LNCH: launch++; break;
			case TAG_MAP:
				map++;
				if (frames > 0) {
					return(ReadResult::MALFORMED);
				}
				break;
			case TAG_INIT:
				init++;
				if (frames > 0) {
					return(ReadResult::MALFORMED);
				}
				break;
			case TAG_FRMS: frames++; break;
			case TAG_CKPT:
			case TAG_STAT:
				if (frames == 0) {
					return(ReadResult::MALFORMED);
				}
				statistics += (section.Tag == TAG_STAT) ? 1 : 0;
				break;
			case TAG_END: end++; break;
			default: break;
		}
	}

	if (info != 1 || launch != 1 || init != 1 || map > 1 || frames > 1 || statistics > 1 || end > 1) {
		return(ReadResult::MALFORMED);
	}
	if (end > 0 && frames == 0) {
		return(ReadResult::MALFORMED);
	}
	return(ReadResult::OK);
}


ReadResult FileReader::Get_Body(SectionInfo const & section, Bytes & body)
{
	return(Guarded([&] { return(Read_Body_Pieces(section, body)); }));
}


ReadResult FileReader::Read_Body_Pieces(SectionInfo const & section, Bytes & body)
{
	body.clear();
	if (section.Open || !section.Is_Known_Codec()) {
		return(ReadResult::MALFORMED);
	}
	if (section.Raw > Raw_Limit(section.Tag)) {
		return(ReadResult::LIMIT);
	}

	if (section.Codec == std::uint32_t(Codec::STORED)) {
		body.resize(std::size_t(section.Raw));
		if (!Read_Bytes_At(section.Offset, body.data(), body.size())) {
			return(ReadResult::IO);
		}
		return(ReadResult::OK);
	}

	InflaterClass inflater(section.Raw);
	Bytes piece;
	InflateStatus status = InflateStatus::MORE;
	std::uint64_t position = 0;
	while (position < section.Stored && status == InflateStatus::MORE) {
		piece.resize(std::size_t(std::min<std::uint64_t>(section.Stored - position, READ_PIECE)));
		if (!Read_Bytes_At(section.Offset + position, piece.data(), piece.size())) {
			return(ReadResult::IO);
		}
		position += piece.size();
		status = inflater.Write(piece, body);
	}
	if (status == InflateStatus::MEMORY) {
		return(ReadResult::MEMORY);
	}

	if (status != InflateStatus::DONE || inflater.Total_In() != section.Stored || body.size() != section.Raw) {
		return(ReadResult::MALFORMED);
	}
	return(ReadResult::OK);
}


template<typename T>
ReadResult FileReader::Read_Record(std::uint32_t tag, T & record)
{
	SectionInfo const * section = Find(tag);
	if (section == nullptr) {
		return(ReadResult::MISSING);
	}
	Bytes body;
	ReadResult result = Read_Body_Pieces(*section, body);
	if (result != ReadResult::OK) {
		return(result);
	}
	RuleBreak broken;
	if (!Decode(body, record, Limit, broken)) {
		return((broken != RuleError::NONE) ? ReadResult::LIMIT : ReadResult::MALFORMED);
	}
	return(ReadResult::OK);
}


ReadResult FileReader::Get_Info(Message::RecordingInfo & info)
{
	return(Guarded([&] {
		ReadResult const result = Read_Record(TAG_INFO, info);
		if (result == ReadResult::OK && Check_Income_Kinds(info) != RuleError::NONE) {
			return(ReadResult::MALFORMED);
		}
		return(result);
	}));
}


ReadResult FileReader::Get_Launch(Launch::Message::Game & launch)
{
	return(Guarded([&] { return(Read_Record(TAG_LNCH, launch)); }));
}


ReadResult FileReader::Get_Statistics(Message::Statistics & statistics)
{
	return(Guarded([&] { return(Read_Record(TAG_STAT, statistics)); }));
}


ReadResult FileReader::Get_Summary(Message::RecordingSummary & summary)
{
	return(Guarded([&] { return(Read_Record(TAG_END, summary)); }));
}


ReadResult FileReader::Get_Checkpoint(SectionInfo const & section, Message::Checkpoint & checkpoint)
{
	return(Guarded([&] { return(Read_Checkpoint_Body(section, checkpoint)); }));
}


ReadResult FileReader::Read_Checkpoint_Body(SectionInfo const & section, Message::Checkpoint & checkpoint)
{
	Bytes body;
	ReadResult result = Read_Body_Pieces(section, body);
	if (result != ReadResult::OK) {
		return(result);
	}
	if (!Decode(body, checkpoint)) {
		return(ReadResult::MALFORMED);
	}
	if (CRC::Memory(checkpoint.State) != checkpoint.Crc32) {
		return(ReadResult::MALFORMED);
	}
	return(ReadResult::OK);
}


/// <summary>
/// Only decompresses the start of the section, so this relies on frame being the first field.
/// </summary>
ReadResult FileReader::Get_Checkpoint_Frame(SectionInfo const & section, std::uint32_t & frame)
{
	return(Guarded([&] { return(Read_Checkpoint_Start(section, frame)); }));
}


ReadResult FileReader::Read_Checkpoint_Start(SectionInfo const & section, std::uint32_t & frame)
{
	frame = 0;
	if (section.Open || !section.Is_Known_Codec()) {
		return(ReadResult::MALFORMED);
	}
	if (section.Raw > Raw_Limit(section.Tag)) {
		return(ReadResult::LIMIT);
	}

	std::size_t const wanted = std::size_t(std::min<std::uint64_t>(section.Raw, CHECKPOINT_PEEK));
	Bytes start;
	if (section.Codec == std::uint32_t(Codec::STORED)) {
		start.resize(wanted);
		if (!Read_Bytes_At(section.Offset, start.data(), start.size())) {
			return(ReadResult::IO);
		}
	} else {
		InflaterClass inflater(wanted);
		Bytes piece;
		std::uint64_t position = 0;
		InflateStatus status = InflateStatus::MORE;
		while (start.size() < wanted && position < section.Stored && status == InflateStatus::MORE) {
			piece.resize(std::size_t(std::min<std::uint64_t>(section.Stored - position, 256)));
			if (!Read_Bytes_At(section.Offset + position, piece.data(), piece.size())) {
				return(ReadResult::IO);
			}
			position += piece.size();
			status = inflater.Write(piece, start);
		}
		if (status == InflateStatus::MEMORY) {
			return(ReadResult::MEMORY);
		}
		if (status == InflateStatus::BROKEN || start.size() < wanted) {
			return(ReadResult::MALFORMED);
		}
	}

	// 0x08 is the tag of the frame field. It is missing for frame 0.
	if (start.empty() || start[0] != 0x08) {
		return(ReadResult::OK);
	}
	std::size_t offset = 1;
	std::uint64_t value = 0;
	if (Read_Varint(start, offset, value) != WireError::NONE) {
		return(ReadResult::MALFORMED);
	}
	frame = std::uint32_t(value);
	return(ReadResult::OK);
}


/// <summary>
/// Checks the checksums and the order of the frames.
/// </summary>
ReadResult FileReader::Check_Checkpoints(void)
{
	return(Guarded([&] { return(Check_Checkpoint_Bodies()); }));
}


ReadResult FileReader::Check_Checkpoint_Bodies(void)
{
	std::optional<std::uint32_t> previous;
	for (SectionInfo const * section : CheckpointList) {
		Message::Checkpoint checkpoint;
		ReadResult const result = Read_Checkpoint_Body(*section, checkpoint);
		if (result != ReadResult::OK) {
			return(result);
		}
		if (previous && checkpoint.Frame <= *previous) {
			return(ReadResult::MALFORMED);
		}
		previous = checkpoint.Frame;
	}
	return(ReadResult::OK);
}


FileReader::FrameStream::FrameStream(SectionInfo const & section, Message::RecordingInfo const & info) :
	Section(section),
	Inflater(NO_LIMIT),
	Kinds(info)
{
}


/// <summary>
/// Returns CUT at the end of an unfinished recording, or if the codec is unknown.
/// </summary>
FrameStep FileReader::Get_Frame(std::uint32_t & frame, Message::Frame & record)
{
	if (FrameFailure != ReadResult::OK) {
		return(FrameStep::FAILED);
	}
	SectionInfo const * const section = Find(TAG_FRMS);
	if (section == nullptr) {
		return(FrameStep::CUT);
	}
	try {
		if (!Frames) {
			Message::RecordingInfo info;
			ReadResult const result = Get_Info(info);
			if (result != ReadResult::OK) {
				return(Fail_Frames(result));
			}
			Frames.emplace(*section, info);
		}
		return(Next_Record(*Frames, frame, record));
	} catch (std::exception const &) {
		return(Fail_Frames(ReadResult::MEMORY));
	}
}


/// <summary>
/// Get_Frame starts with the first record again, even after an error.
/// </summary>
void FileReader::Rewind_Frames(void)
{
	Frames.reset();
	FrameFailure = ReadResult::OK;
}


FrameStep FileReader::Fail_Frames(ReadResult result)
{
	FrameFailure = result;
	return(FrameStep::FAILED);
}


// Returns false at the end of the input or after an error, which sets FrameFailure.
bool FileReader::Fill(FrameStream & stream)
{
	if (stream.InputDone || stream.StreamDone) {
		return(false);
	}
	std::uint64_t const remaining = stream.Section.Stored - stream.Position;
	if (remaining == 0) {
		stream.InputDone = true;
		return(false);
	}

	if (stream.Consumed > (1u << 20)) {
		stream.Buffer.erase(stream.Buffer.begin(), stream.Buffer.begin() + std::ptrdiff_t(stream.Consumed));
		stream.Consumed = 0;
	}

	std::uint8_t piece[FRAME_PIECE];
	std::size_t const wanted = std::size_t(std::min<std::uint64_t>(remaining, FRAME_PIECE));
	if (!Read_Bytes_At(stream.Section.Offset + stream.Position, piece, wanted)) {
		FrameFailure = ReadResult::IO;
		return(false);
	}
	stream.Position += wanted;

	if (stream.Section.Codec == std::uint32_t(Codec::STORED)) {
		stream.Buffer.insert(stream.Buffer.end(), piece, piece + wanted);
		return(true);
	}

	switch (stream.Inflater.Write(ByteSpan(piece, wanted), stream.Buffer)) {
		case InflateStatus::MORE:
			return(true);

		case InflateStatus::DONE:
			stream.StreamDone = true;
			return(true);

		// An unfinished recording can end with garbage, so ignore it and keep what came before.
		case InflateStatus::BROKEN:
			if (stream.Section.Open) {
				stream.InputDone = true;
				return(true);
			}
			FrameFailure = ReadResult::MALFORMED;
			return(false);

		case InflateStatus::MEMORY:
			FrameFailure = ReadResult::MEMORY;
			return(false);

		// Only a finished stream has a limit, and only after its end.
		case InflateStatus::LIMIT:
		default:
			FrameFailure = ReadResult::MALFORMED;
			return(false);
	}
}


FrameStep FileReader::Next_Record(FrameStream & stream, std::uint32_t & frame, Message::Frame & record)
{
	for (;;) {
		std::size_t offset = stream.Consumed;
		std::uint64_t length = 0;
		WireError error = Read_Varint(stream.Buffer, offset, length);
		bool complete = (error == WireError::NONE) && (length == 0 || stream.Buffer.size() - offset >= length);

		if (error == WireError::VARINT_TOO_LONG) {
			return(Fail_Frames(ReadResult::MALFORMED));
		}
		if (error == WireError::NONE && length > Limit.FrameRecord) {
			return(Fail_Frames(ReadResult::LIMIT));
		}
		if (!complete) {
			if (Fill(stream)) {
				continue;
			}
			if (FrameFailure != ReadResult::OK) {
				return(FrameStep::FAILED);
			}
			// A finished stream has to end with a length of 0.
			return(stream.Section.Open ? FrameStep::CUT : Fail_Frames(ReadResult::MALFORMED));
		}

		if (length == 0) {
			stream.Consumed = offset;
			return(stream.Section.Open ? FrameStep::END : End_Closed(stream));
		}

		RuleBreak broken;
		if (!Decode(ByteSpan(stream.Buffer.data() + offset, std::size_t(length)), record, Limit, broken)) {
			return(Fail_Frames((broken != RuleError::NONE) ? ReadResult::LIMIT : ReadResult::MALFORMED));
		}

		// The seals are calculated in ascending order, so no other order is valid.
		for (std::size_t i = 1; i < record.Defeated.size(); i++) {
			if (record.Defeated[i] <= record.Defeated[i - 1]) {
				return(Fail_Frames(ReadResult::MALFORMED));
			}
		}
		if (stream.Kinds.Check(record) != RuleError::NONE) {
			return(Fail_Frames(ReadResult::MALFORMED));
		}
		stream.Consumed = offset + std::size_t(length);

		std::int64_t const number = stream.Previous + 1 + std::int64_t(record.Skipped);
		if (number > std::int64_t(0xFFFFFFFFll)) {
			return(Fail_Frames(ReadResult::MALFORMED));
		}
		stream.Previous = number;
		frame = std::uint32_t(number);
		return(FrameStep::RECORD);
	}
}


// Nothing may follow the end of the frames.
FrameStep FileReader::End_Closed(FrameStream & stream)
{
	if (stream.Consumed != stream.Buffer.size()) {
		return(Fail_Frames(ReadResult::MALFORMED));
	}
	if (stream.Section.Codec == std::uint32_t(Codec::STORED)) {
		return((stream.Position == stream.Section.Stored) ? FrameStep::END : Fail_Frames(ReadResult::MALFORMED));
	}

	// With this limit, any further output is an error.
	stream.Inflater.Set_Limit(stream.Inflater.Total_Out());
	while (Fill(stream)) {
	}
	if (FrameFailure != ReadResult::OK) {
		return(FrameStep::FAILED);
	}
	if (!stream.StreamDone || stream.Inflater.Total_In() != stream.Section.Stored || stream.Inflater.Total_Out() != stream.Section.Raw) {
		return(Fail_Frames(ReadResult::MALFORMED));
	}
	return(FrameStep::END);
}


namespace
{

SealReport Check_Seals(FileReader & reader)
{
	SealReport report;

	Message::RecordingInfo info;
	report.Error = reader.Get_Info(info);
	if (report.Error != ReadResult::OK) {
		return(report);
	}

	// Open has checked that INIT exists. If it is missing here, its codec is unknown.
	SectionInfo const * launch_section = reader.Find(TAG_LNCH);
	SectionInfo const * init_section = reader.Find(TAG_INIT);
	if (launch_section == nullptr) {
		report.Error = ReadResult::MISSING;
		return(report);
	}
	Bytes launch;
	Bytes init;
	report.Error = reader.Get_Body(*launch_section, launch);
	if (report.Error == ReadResult::OK && init_section != nullptr) {
		report.Error = reader.Get_Body(*init_section, init);
	}
	if (report.Error != ReadResult::OK) {
		return(report);
	}

	// Read the file anyway, so that a damaged one is reported as MALFORMED and not as NOT_CHECKED.
	std::optional<SealVerifier> verifier;
	if (info.SealVersion == SEAL_VERSION && !reader.Unknown_Codec()) {
		verifier.emplace(Seal_Start(info.SealVersion, info.Engine, info.DataVersion, launch, init));
	}

	reader.Rewind_Frames();
	std::uint32_t frame = 0;
	std::optional<std::uint32_t> last_record;
	Message::Frame record;
	for (;;) {
		FrameStep step = reader.Get_Frame(frame, record);
		if (step == FrameStep::RECORD) {
			if (verifier) {
				verifier->Add(frame, record);
			}
			last_record = frame;
			continue;
		}
		if (step == FrameStep::FAILED) {
			report.Error = reader.Frame_Error();
			return(report);
		}
		break;
	}

	Message::RecordingSummary summary;
	if (reader.Complete()) {
		report.Error = reader.Get_Summary(summary);
		if (report.Error != ReadResult::OK) {
			return(report);
		}

		// Without last_frame, no frame ran.
		if (last_record && (!summary.LastFrame || *last_record > *summary.LastFrame)) {
			report.Error = ReadResult::MALFORMED;
			report.LateRecord = last_record;
			return(report);
		}
	}

	report.Error = reader.Check_Checkpoints();
	if (report.Error != ReadResult::OK) {
		return(report);
	}

	if (!verifier) {
		report.Status = SealStatus::NOT_CHECKED;
		return(report);
	}
	if (reader.Complete()) {
		verifier->Finish(summary);
	}

	report.Compared = verifier->Compared();
	report.FirstMismatch = verifier->First_Mismatch();
	report.FirstMisplaced = verifier->First_Misplaced();
	if (report.FirstMisplaced) {
		report.Error = ReadResult::MALFORMED;
		report.Status = SealStatus::MALFORMED;
	} else {
		report.Status = verifier->Good() ? SealStatus::VERIFIED : SealStatus::MISMATCH;
	}
	return(report);
}

}


/// <summary>
/// Only checks the seals and checkpoints. Use Verify_File to check the whole file.
/// </summary>
SealReport Verify_Seals(FileReader & reader)
{
	SealReport report;
	try {
		report = Check_Seals(reader);
	} catch (std::exception const &) {
		report = SealReport();
		report.Error = ReadResult::MEMORY;
	}
	reader.Rewind_Frames();
	return(report);
}


namespace
{

FileStatus Failed_Status(ReadResult result)
{
	return((result == ReadResult::LIMIT) ? FileStatus::LIMIT : FileStatus::MALFORMED);
}


FileReport Check_File(FileReader & reader)
{
	FileReport report;
	report.Error = reader.Open();
	if (report.Error == ReadResult::NOT_REPLAY || report.Error == ReadResult::VERSION) {
		report.Status = FileStatus::NOT_REPLAY;
		return(report);
	}

	// Verify_Seals doesn't decode these sections.
	Message::RecordingInfo info;
	Launch::Message::Game launch;
	Bytes map;
	Message::Statistics statistics;
	SectionInfo const * map_section = reader.Find(TAG_MAP);
	SectionInfo const * stat_section = reader.Find(TAG_STAT);
	if (report.Error == ReadResult::OK) {
		report.Error = reader.Get_Info(info);
	}
	if (report.Error == ReadResult::OK) {
		report.Error = reader.Get_Launch(launch);
	}
	if (report.Error == ReadResult::OK && map_section != nullptr) {
		report.Error = reader.Get_Body(*map_section, map);
	}
	if (report.Error == ReadResult::OK && stat_section != nullptr) {
		report.Error = reader.Get_Statistics(statistics);
	}
	if (report.Error != ReadResult::OK) {
		report.Status = Failed_Status(report.Error);
		return(report);
	}

	report.Seals = Verify_Seals(reader);
	switch (report.Seals->Status) {
		case SealStatus::VERIFIED:
			report.Status = reader.Complete() ? FileStatus::COMPLETE : FileStatus::INCOMPLETE;
			break;
		case SealStatus::MISMATCH:
			report.Status = FileStatus::MISMATCH;
			break;
		case SealStatus::NOT_CHECKED:
			report.Status = FileStatus::NOT_VERIFIED;
			break;
		case SealStatus::MALFORMED:
		default:
			report.Error = report.Seals->Error;
			report.Status = Failed_Status(report.Error);
			break;
	}
	return(report);
}

}


/// <summary>
/// Reads the whole file. If there are several errors, the result is the first one in the list in
/// REPLAY-FORMAT.md.
/// </summary>
FileReport Verify_File(FileReader & reader)
{
	try {
		return(Check_File(reader));
	} catch (std::exception const &) {
		FileReport report;
		report.Error = ReadResult::MEMORY;
		return(report);
	}
}

}
