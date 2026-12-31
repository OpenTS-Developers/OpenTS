/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "replay/replaywriter.h"

#include "replay/replayfields.hh"

#include <climits>
#include <cstdio>
#include <exception>
#include <utility>


namespace Replay
{

FileWriter::FileWriter(FileClass & file) :
	Output(file),
	State(StateType::IDLE),
	Offset(0),
	FramesOffset(0),
	FramesRaw(0),
	FramesStored(0),
	RecordsSinceFlush(0)
{
}


WriteResult FileWriter::Fail(void)
{
	State = StateType::FAILED;
	Checkpoints.clear();
	return(WriteResult::FAILED);
}


// Writing to a closed FileClass would open it, write and close it again.
bool FileWriter::Write_Bytes(void const * data, std::size_t size)
{
	if (!Output.Is_Open() || size > std::uint64_t(INT_MAX) - Offset) {
		return(false);
	}
	if (size > 0 && Output.Write(data, int(size)) != int(size)) {
		return(false);
	}
	Offset += size;
	return(true);
}


// Goes back to the end of the file afterwards.
bool FileWriter::Write_Bytes_At(std::uint64_t offset, void const * data, std::size_t size)
{
	if (!Output.Is_Open() || offset > Offset || size > Offset - offset) {
		return(false);
	}
	bool const placed = Output.Seek(int(offset), SEEK_SET) == int(offset);
	bool const written = placed && Output.Write(data, int(size)) == int(size);
	bool const returned = Output.Seek(int(Offset), SEEK_SET) == int(Offset);
	return(written && returned);
}


bool FileWriter::Write_Section_Header(std::uint32_t tag, Codec codec, std::uint64_t stored, std::uint64_t raw)
{
	SectionHeader const header = { tag, std::uint32_t(codec), stored, raw };
	return(Write_Bytes(&header, sizeof(header)));
}


bool FileWriter::Write_Section(std::uint32_t tag, Codec codec, ByteSpan body)
{
	if (codec == Codec::STORED) {
		return(Write_Section_Header(tag, codec, body.size(), body.size()) && Write_Bytes(body.data(), body.size()));
	}

	Bytes packed;
	if (!Deflate_All(body, packed)) {
		return(false);
	}
	return(Write_Section_Header(tag, codec, packed.size(), body.size()) && Write_Bytes(packed.data(), packed.size()));
}


// Writes the sections that Begin has stored.
bool FileWriter::Start_File(void)
{
	FileHeader const header;

	bool written = Write_Bytes(&header, sizeof(header)) && Write_Section(TAG_INFO, Codec::STORED, InfoBody) && Write_Section(TAG_LNCH, Codec::STORED, LaunchBody) && (!MapBody || Write_Section(TAG_MAP, Codec::DEFLATE, *MapBody)) && Write_Section(TAG_INIT, Codec::DEFLATE, InitBody);
	if (!written) {
		return(false);
	}

	FramesOffset = Offset;
	if (!Write_Section_Header(TAG_FRMS, Codec::DEFLATE, OPEN_SIZE, OPEN_SIZE) || !Output.Flush()) {
		return(false);
	}

	InfoBody = Bytes();
	LaunchBody = Bytes();
	InitBody = Bytes();
	MapBody.reset();
	State = StateType::FRAMES;
	return(true);
}


bool FileWriter::Drain(void)
{
	if (Pending.empty()) {
		return(true);
	}
	if (!Write_Bytes(Pending.data(), Pending.size())) {
		return(false);
	}
	FramesStored += Pending.size();
	Pending.clear();
	return(true);
}


bool FileWriter::Write_Frame_Bytes(ByteSpan data)
{
	FramesRaw += data.size();
	return(Stream.Write(data, Pending) && Drain());
}


bool FileWriter::Sync(void)
{
	RecordsSinceFlush = 0;
	return(Stream.Sync_Flush(Pending) && Drain() && Output.Flush());
}


/// <summary>
/// Nothing is written until the first Put_Frame. The SealVersion in info is ignored.
/// </summary>
WriteResult FileWriter::Begin(Message::RecordingInfo const & info, Launch::Message::Game const & launch, ByteSpan init, std::optional<ByteSpan> map)
{
	if (State == StateType::FAILED) {
		return(WriteResult::FAILED);
	}
	if (State != StateType::IDLE) {
		return(WriteResult::STATE);
	}
	try {
		return(Begin_Body(info, launch, init, map));
	} catch (std::exception const &) {
		return(Fail());
	}
}


WriteResult FileWriter::Begin_Body(Message::RecordingInfo const & info, Launch::Message::Game const & launch, ByteSpan init, std::optional<ByteSpan> map)
{
	Message::RecordingInfo sealed_info = info;
	sealed_info.SealVersion = SEAL_VERSION;

	if (Check_Limits(sealed_info, Limits) != RuleError::NONE || Check_Order(sealed_info) != RuleError::NONE || Check_Income_Kinds(sealed_info) != RuleError::NONE || Check_Limits(launch, Limits) != RuleError::NONE || Check_Order(launch) != RuleError::NONE) {
		return(WriteResult::REJECTED);
	}
	if (init.size() > Limits.LargeSection || (map && map->size() > Limits.LargeSection)) {
		return(WriteResult::REJECTED);
	}

	Bytes info_body;
	Bytes launch_body;
	Encode(sealed_info, info_body);
	Encode(launch, launch_body);
	if (info_body.size() > Limits.SmallSection || launch_body.size() > Limits.SmallSection) {
		return(WriteResult::REJECTED);
	}

	InfoBody = std::move(info_body);
	LaunchBody = std::move(launch_body);
	InitBody.assign(init.begin(), init.end());
	if (map) {
		MapBody = Bytes(map->begin(), map->end());
	}
	Chain.emplace(Seal_Start(SEAL_VERSION, sealed_info.Engine, sealed_info.DataVersion, LaunchBody, InitBody));
	Kinds = IncomeKindSet(sealed_info);
	State = StateType::HOLDING;
	return(WriteResult::OK);
}


/// <summary>
/// Call this in the order of the frames. The writer sets Skipped and Seals itself and ignores empty
/// records.
/// </summary>
WriteResult FileWriter::Put_Frame(std::uint32_t frame, Message::Frame record)
{
	if (State == StateType::FAILED) {
		return(WriteResult::FAILED);
	}
	if (State != StateType::HOLDING && State != StateType::FRAMES) {
		return(WriteResult::STATE);
	}
	try {
		return(Put_Frame_Body(frame, record));
	} catch (std::exception const &) {
		return(Fail());
	}
}


WriteResult FileWriter::Put_Frame_Body(std::uint32_t frame, Message::Frame & record)
{
	if (LastRecord && frame <= *LastRecord) {
		return(WriteResult::STATE);
	}

	record.Skipped = 0;
	record.Seals.clear();
	if (Check_Limits(record, Limits) != RuleError::NONE || Check_Order(record) != RuleError::NONE || Kinds.Check(record) != RuleError::NONE) {
		return(WriteResult::REJECTED);
	}

	SealChain chain = *Chain;
	chain.Add(frame, record, record.Seals);

	// Encode the record without Skipped first, to see if it is empty.
	Bytes rest;
	Encode(record, rest);
	if (rest.empty()) {
		return(WriteResult::OK);
	}

	std::uint32_t const skipped = LastRecord ? frame - *LastRecord - 1 : frame;
	Bytes body;
	WireWriter(body).Uint(Field::Frame::SKIPPED, skipped);
	body.insert(body.end(), rest.begin(), rest.end());
	if (body.size() > Limits.FrameRecord) {
		return(WriteResult::REJECTED);
	}

	if (State == StateType::HOLDING && !Start_File()) {
		return(Fail());
	}

	Bytes framed;
	Put_Varint(framed, body.size());
	framed.insert(framed.end(), body.begin(), body.end());
	if (!Write_Frame_Bytes(framed)) {
		return(Fail());
	}

	*Chain = std::move(chain);
	Seals.insert(Seals.end(), record.Seals.begin(), record.Seals.end());
	LastRecord = frame;

	if (++RecordsSinceFlush >= FLUSH_RECORDS && !Sync()) {
		return(Fail());
	}
	return(WriteResult::OK);
}


/// <summary>
/// The checkpoint is only written in Close. Call this in the order of the frames.
/// </summary>
WriteResult FileWriter::Put_Checkpoint(Message::Checkpoint const & checkpoint)
{
	if (State == StateType::FAILED) {
		return(WriteResult::FAILED);
	}
	if (State != StateType::HOLDING && State != StateType::FRAMES) {
		return(WriteResult::STATE);
	}
	try {
		return(Put_Checkpoint_Body(checkpoint));
	} catch (std::exception const &) {
		return(Fail());
	}
}


WriteResult FileWriter::Put_Checkpoint_Body(Message::Checkpoint const & checkpoint)
{
	if (!Checkpoints.empty() && checkpoint.Frame <= Checkpoints.back().Frame) {
		return(WriteResult::REJECTED);
	}

	Bytes raw;
	Encode(checkpoint, raw);
	if (raw.size() > Limits.Checkpoint) {
		return(WriteResult::REJECTED);
	}

	HeldCheckpoint held;
	held.Frame = checkpoint.Frame;
	held.RawSize = raw.size();
	if (!Deflate_All(raw, held.Body)) {
		return(Fail());
	}
	Checkpoints.push_back(std::move(held));
	return(WriteResult::OK);
}


WriteResult FileWriter::Flush(void)
{
	if (State == StateType::FAILED) {
		return(WriteResult::FAILED);
	}
	if (State == StateType::CLOSED) {
		return(WriteResult::STATE);
	}
	if (State != StateType::FRAMES) {
		return(WriteResult::OK);
	}
	try {
		return(Sync() ? WriteResult::OK : Fail());
	} catch (std::exception const &) {
		return(Fail());
	}
}


/// <summary>
/// Set summary.LastFrame if there were any records. The writer sets the seals itself.
/// </summary>
WriteResult FileWriter::Close(Message::RecordingSummary summary, Launch::Message::Statistics const * statistics)
{
	if (State == StateType::FAILED) {
		return(WriteResult::FAILED);
	}
	if (State != StateType::HOLDING && State != StateType::FRAMES) {
		return(WriteResult::STATE);
	}
	try {
		return(Close_Body(summary, statistics));
	} catch (std::exception const &) {
		return(Fail());
	}
}


WriteResult FileWriter::Close_Body(Message::RecordingSummary & summary, Launch::Message::Statistics const * statistics)
{
	if (LastRecord && (!summary.LastFrame || *summary.LastFrame < *LastRecord)) {
		return(WriteResult::REJECTED);
	}

	Bytes statistics_body;
	if (statistics != nullptr) {
		if (Check_Limits(*statistics, Limits) != RuleError::NONE || Check_Order(*statistics) != RuleError::NONE) {
			return(WriteResult::REJECTED);
		}
		Encode(*statistics, statistics_body);
		if (statistics_body.size() > Limits.LargeSection) {
			return(WriteResult::REJECTED);
		}
	}

	summary.Seals = Seals;
	if (summary.LastFrame) {
		SealChain chain = *Chain;
		chain.Finish(*summary.LastFrame, summary.Seals);
	}
	Bytes summary_body;
	Encode(summary, summary_body);
	if (summary_body.size() > Limits.SmallSection) {
		return(WriteResult::REJECTED);
	}

	if (State == StateType::HOLDING && !Start_File()) {
		return(Fail());
	}

	// Write the raw size before the stored size. If we crash in between, the section still counts
	// as unfinished.
	Bytes const terminator = { 0 };
	bool closed = Write_Frame_Bytes(terminator) && Stream.Finish(Pending) && Drain() && Output.Flush();
	closed = closed && Write_Bytes_At(FramesOffset + offsetof(SectionHeader, Raw), &FramesRaw, sizeof(FramesRaw)) && Write_Bytes_At(FramesOffset + offsetof(SectionHeader, Stored), &FramesStored, sizeof(FramesStored)) && Output.Flush();
	if (!closed) {
		return(Fail());
	}

	for (HeldCheckpoint const & checkpoint : Checkpoints) {
		if (!Write_Section_Header(TAG_CKPT, Codec::DEFLATE, checkpoint.Body.size(), checkpoint.RawSize) || !Write_Bytes(checkpoint.Body.data(), checkpoint.Body.size())) {
			return(Fail());
		}
	}
	Checkpoints.clear();

	if (statistics != nullptr && !Write_Section(TAG_STAT, Codec::DEFLATE, statistics_body)) {
		return(Fail());
	}
	if (!Write_Section(TAG_END, Codec::STORED, summary_body) || !Output.Flush()) {
		return(Fail());
	}

	State = StateType::CLOSED;
	return(WriteResult::OK);
}

}
