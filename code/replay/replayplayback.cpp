/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "replay/replayplayback.h"

#include "replay/replay.hh"
#include "wwfile.h"

#include <algorithm>
#include <map>
#include <utility>


// Names the part that differs, for error messages. Null if the states are the same.
static char const * Start_Difference(Replay::Message::StartState const & recorded, Replay::Message::StartState const & current)
{
	if (recorded.HouseCount != current.HouseCount) {
		return("the number of houses");
	}
	if (recorded.UniqueId != current.UniqueId) {
		return("the next object ID");
	}
	if (recorded.RandomIndex1 != current.RandomIndex1 || recorded.RandomIndex2 != current.RandomIndex2 || recorded.RandomTable != current.RandomTable) {
		return("the state of the random number generator");
	}
	if (recorded.Hash != current.Hash) {
		return("the game state");
	}
	return(nullptr);
}


/// <summary>
/// If the result isn't OK, no replay is open. After OTHER_ENGINE and OTHER_VERSION, Info still
/// describes the recording.
/// </summary>
/// <param name="file">Open it for reading first.</param>
Replay::OpenResult ReplayPlaybackClass::Open(std::unique_ptr<FileClass> file)
{
	Close();
	File = std::move(file);
	Input = std::make_unique<Replay::FileReader>(*File);

	Replay::OpenResult const result = Read_Start();
	if (result != Replay::OpenResult::OK) {
		Input.reset();
		File.reset();
	}
	return(result);
}


Replay::OpenResult ReplayPlaybackClass::Read_Start(void)
{
	using Replay::OpenResult;
	using Replay::ReadResult;

	if (Input->Open() != ReadResult::OK || Input->Get_Info(Recording) != ReadResult::OK) {
		return(OpenResult::UNREADABLE);
	}
	// INIT can't be read if it is from another engine, so check this first.
	if (Recording.Engine != Replay::ENGINE_NAME) {
		return(OpenResult::OTHER_ENGINE);
	}
	if (Recording.DataVersion != Replay::REPLAY_DATA_VERSION) {
		return(OpenResult::OTHER_VERSION);
	}

	// Without the frames, it would look like a recording without any orders.
	if (Input->Unknown_Codec()) {
		return(OpenResult::UNREADABLE);
	}

	Replay::SectionInfo const * const init = Input->Find(Replay::TAG_INIT);
	Replay::Bytes body;
	if (Input->Get_Launch(Launched) != ReadResult::OK || init == nullptr || Input->Get_Body(*init, body) != ReadResult::OK || !Replay::Decode(body, RecordedStart) || !RecordedStart.Hash) {
		return(OpenResult::UNREADABLE);
	}

	if (Input->Complete()) {
		Replay::Message::RecordingSummary summary;
		if (Input->Get_Summary(summary) != ReadResult::OK) {
			return(OpenResult::UNREADABLE);
		}
		LastFrame = summary.LastFrame;
	}

	return(OpenResult::OK);
}


/// <summary>
/// This deletes Differences and the other results, so read them first.
/// </summary>
void ReplayPlaybackClass::Close(void)
{
	Input.reset();
	*this = ReplayPlaybackClass();
}


bool ReplayPlaybackClass::Read_Map(Replay::Bytes & map) const
{
	Replay::SectionInfo const * const section = Input->Find(Replay::TAG_MAP);
	return(section != nullptr && Input->Get_Body(*section, map) == Replay::ReadResult::OK && !map.empty());
}


/// <summary>
/// Call this once, before the first Begin_Frame. Returns false if the game starts differently than in
/// the recording.
/// </summary>
bool ReplayPlaybackClass::Start(Replay::Message::StartState const & current_state, Replay::Message::BuildIdentity const & current_build)
{
	Started = true;
	Found.Build = Recording.Build != current_build;
	Found.Start = Start_Difference(RecordedStart, current_state);
	return(Found.Start == nullptr);
}


// Does nothing if Next still has a record. Returns false at the end of the recording.
bool ReplayPlaybackClass::Read_Next(void)
{
	if (NextFrame) {
		return(true);
	}
	if (Step != Replay::FrameStep::RECORD) {
		return(false);
	}

	std::uint32_t frame = 0;
	Step = Input->Get_Frame(frame, Next);
	if (Step != Replay::FrameStep::RECORD) {
		return(false);
	}
	NextFrame = frame;
	return(true);
}


/// <summary>
/// Call this for each frame before its logic runs. Returns false at the end of the recording.
/// </summary>
bool ReplayPlaybackClass::Begin_Frame(int frame)
{
	std::uint32_t const number = std::uint32_t(frame);
	if (CurrentFrame != number) {
		CurrentFrame = number;
		Current = Replay::Message::Frame();
		EventsRead = 0;

		while (Read_Next() && *NextFrame < number) {
			NextFrame.reset();
		}
		if (NextFrame == number) {
			Current = std::move(Next);
			Next = Replay::Message::Frame();
			NextFrame.reset();
			LastRecord = number;
			FrameMicros = Current.FrameMicros.value_or(FrameMicros);
		}
	}

	if (LastRecord == number) {
		return(true);
	}
	if (Is_Damaged()) {
		return(false);
	}
	return(LastFrame ? number <= *LastFrame : NextFrame.has_value());
}


/// <summary>
/// Returns fallback if no replay is open or the game had no limit.
/// </summary>
int ReplayPlaybackClass::Get_Frame_Rate(int fallback) const
{
	return(FrameMicros != 0 ? int(1000000u / FrameMicros) : fallback);
}


/// <summary>
/// Returns false only for the first frame that differs.
/// </summary>
bool ReplayPlaybackClass::Check_Hash(unsigned int hash)
{
	if (!Current.Hash) {
		return(true);
	}

	Checked++;
	if (*Current.Hash == hash || Found.HashFrame) {
		return(true);
	}
	Found.HashFrame = CurrentFrame;
	Found.RecordedHash = *Current.Hash;
	Found.CurrentHash = hash;
	return(false);
}


/// <summary>
/// Returns null if the frame has no more events. An event is only valid until the next Begin_Frame.
/// </summary>
Replay::Message::Event const * ReplayPlaybackClass::Get_Next_Event(void)
{
	return(EventsRead < Current.Events.size() ? &Current.Events[EventsRead++] : nullptr);
}


/// <summary>
/// Call this for each event from Get_Next_Event. ran is false if the game rejected it.
/// </summary>
bool ReplayPlaybackClass::Check_Event_Result(bool ran)
{
	if (EventsRead == 0 || ran != Current.Events[EventsRead - 1].Rejected) {
		return(true);
	}
	if (!Found.OutcomeFrame) {
		Found.OutcomeFrame = CurrentFrame;
	}
	return(false);
}


/// <summary>
/// Reads all frames. After that, Get_Frame starts with the first one again.
/// </summary>
Replay::SealsType Replay::Read_Seals(FileReader & reader)
{
	SealsType read;
	reader.Rewind_Frames();
	std::uint32_t frame = 0;
	Message::Frame record;
	FrameStep step = FrameStep::RECORD;
	while ((step = reader.Get_Frame(frame, record)) == FrameStep::RECORD) {
		read.LastRecord = frame;
		read.Seals.insert(read.Seals.end(), record.Seals.begin(), record.Seals.end());
	}
	if (step == FrameStep::FAILED) {
		read.Result = reader.Frame_Error();
	}
	reader.Rewind_Frames();
	if (read.Result != ReadResult::OK) {
		return(read);
	}

	if (reader.Complete()) {
		Message::RecordingSummary summary;
		read.Result = reader.Get_Summary(summary);
		read.Seals.insert(read.Seals.end(), summary.Seals.begin(), summary.Seals.end());
	}
	return(read);
}


/// <summary>
/// Returns the last frame of the first interval that differs, or nothing if all seals match.
/// </summary>
std::optional<std::uint32_t> Replay::First_Seal_Difference(SealsType const & recorded, SealsType const & again)
{
	std::map<std::uint32_t, Bytes const *> hashes;
	for (Message::Seal const & seal : again.Seals) {
		hashes.emplace(seal.Through, &seal.Hash);
	}

	std::optional<std::uint32_t> through;
	for (Message::Seal const & seal : recorded.Seals) {
		auto const match = hashes.find(seal.Through);
		if (match == hashes.end() || *match->second != seal.Hash) {
			through = std::min(through.value_or(seal.Through), seal.Through);
		}
	}
	return(through);
}
