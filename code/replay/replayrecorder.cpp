/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "replay/replayrecorder.h"

#include "wwfile.h"

#include <algorithm>
#include <filesystem>
#include <system_error>
#include <utility>


/// <summary>
/// Finishes the recording that is still open. The new file stays empty until the second frame
/// begins.
/// </summary>
/// <param name="file">Not open yet.</param>
/// <param name="defeated">The houses that are already defeated, which aren't recorded. Indexed by
/// house.</param>
/// <returns>REJECTED if the data breaks a rule of the format, FAILED if the file can't be created.</returns>
Replay::WriteResult ReplayRecorderClass::Start(std::shared_ptr<FileClass> file, Replay::Message::RecordingInfo const & info, Launch::Message::Game const & launch, Replay::ByteSpan init, std::optional<Replay::ByteSpan> map, std::vector<bool> defeated)
{
	Finish(false, 0, std::nullopt);

	auto writer = std::make_unique<Replay::FileWriter>(*file);
	Replay::WriteResult const result = writer->Begin(info, launch, init, map);
	if (result != Replay::WriteResult::OK) {
		return(result);
	}

	std::error_code error;
	std::filesystem::path const folder = std::filesystem::path(file->File_Name()).parent_path();
	if (!folder.empty()) {
		std::filesystem::create_directories(folder, error);
	}
	if (!file->Open(FileClass::WRITE)) {
		return(Replay::WriteResult::FAILED);
	}

	File = std::move(file);
	Writer = std::move(writer);
	Defeated = std::move(defeated);
	return(Replay::WriteResult::OK);
}


/// <summary>
/// Call this before the logic of the frame.
/// </summary>
/// <param name="frame_rate">0 means no limit.</param>
void ReplayRecorderClass::Begin_Frame(int frame, int frame_rate)
{
	if (!Is_Recording() || frame < 0 || (CurrentFrame && std::uint32_t(frame) <= *CurrentFrame)) {
		return;
	}

	Write_Frame();
	if (!Is_Recording()) {
		return;
	}

	CurrentFrame = std::uint32_t(frame);
	std::uint32_t const micros = frame_rate > 0 ? 1000000u / unsigned(frame_rate) : 0u;
	GameMicros += micros;
	if (FrameMicros != micros) {
		Record.FrameMicros = micros;
		FrameMicros = micros;
	}
}


void ReplayRecorderClass::Record_Hash(unsigned int hash)
{
	if (Is_Recording() && CurrentFrame) {
		Record.Hash = hash;
	}
}


/// <summary>
/// Only records the houses that weren't defeated at the last call.
/// </summary>
void ReplayRecorderClass::Record_Defeats(std::vector<bool> const & defeated)
{
	if (!Is_Recording() || !CurrentFrame) {
		return;
	}

	Defeated.resize(std::max(Defeated.size(), defeated.size()));
	for (std::size_t house = 0; house < defeated.size(); house++) {
		if (defeated[house] && !Defeated[house]) {
			Defeated[house] = true;
			// The format requires ascending order.
			Record.Defeated.insert(std::lower_bound(Record.Defeated.begin(), Record.Defeated.end(), house), std::uint32_t(house));
		}
	}
}


void ReplayRecorderClass::Record_Event(Replay::Message::Event event)
{
	if (Is_Recording() && CurrentFrame) {
		Record.Events.push_back(std::move(event));
	}
}


/// <summary>
/// Call this after Record_Event, for the same event. ran is false if the game rejected the event.
/// </summary>
void ReplayRecorderClass::Record_Event_Result(bool ran)
{
	if (Is_Recording() && !Record.Events.empty()) {
		Record.Events.back().Rejected = !ran;
	}
}


/// <summary>
/// The frame can be an earlier one. Only the earliest is kept.
/// </summary>
void ReplayRecorderClass::Record_Desync(int frame)
{
	if (Is_Recording() && frame >= 0) {
		DesyncFrame = std::min(DesyncFrame.value_or(std::uint32_t(frame)), std::uint32_t(frame));
	}
}


/// <summary>
/// Returns STATE if nothing was being recorded, and otherwise the first error since Start.
/// </summary>
/// <param name="completed">False if the game was neither won nor lost.</param>
/// <param name="ended_at">Unix time in seconds.</param>
Replay::WriteResult ReplayRecorderClass::Finish(bool completed, std::uint64_t ended_at, std::optional<std::uint64_t> elapsed_micros, Launch::Message::Statistics const * statistics)
{
	if (Writer == nullptr) {
		return(Replay::WriteResult::STATE);
	}

	Write_Frame();
	if (Is_Recording()) {
		Replay::Message::RecordingSummary summary;
		summary.LastFrame = CurrentFrame;
		summary.EndedAt = ended_at;
		summary.DesyncFrame = DesyncFrame;
		summary.Completed = completed;
		summary.ElapsedMicros = elapsed_micros;
		if (CurrentFrame) {
			summary.GameMicros = GameMicros;
		}
		Result = Writer->Close(summary, statistics);
	}

	Replay::WriteResult const result = Result;
	File->Close();
	*this = ReplayRecorderClass();
	return(result);
}


// Without this record, its events would be missing, so stop recording after an error.
void ReplayRecorderClass::Write_Frame(void)
{
	if (Is_Recording() && CurrentFrame) {
		Result = Writer->Put_Frame(*CurrentFrame, std::move(Record));
		Record = Replay::Message::Frame();
	}
}
