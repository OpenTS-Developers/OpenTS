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
#include <iterator>
#include <map>
#include <utility>


// The frame rate at normal speed if the match had no limit.
static int const DEFAULT_FRAME_RATE = 60;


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
	Read_Length();

	return(OpenResult::OK);
}


// Reads all frames. Without END or in a damaged file, the replay ends with the last frame that can
// be read.
void ReplayPlaybackClass::Read_Length(void)
{
	FrameTimes.assign(1, FrameTimeType{ 0, 1000000u / DEFAULT_FRAME_RATE, 0 });

	std::optional<std::uint32_t> last;
	std::uint32_t frame = 0;
	Replay::Message::Frame record;
	Replay::FrameStep step = Replay::FrameStep::RECORD;
	while ((step = Input->Get_Frame(frame, record)) == Replay::FrameStep::RECORD) {
		last = frame;
		if (record.FrameMicros) {
			std::uint32_t const micros = *record.FrameMicros != 0 ? *record.FrameMicros : 1000000u / DEFAULT_FRAME_RATE;
			FrameTimes.push_back(FrameTimeType{ frame, micros, Time_At(frame) });
		}
	}
	Input->Rewind_Frames();

	if (!Input->Complete() || step == Replay::FrameStep::FAILED) {
		LastFrame = last;
	}
}


// When the frame begins, in microseconds.
std::uint64_t ReplayPlaybackClass::Time_At(std::uint32_t frame) const
{
	auto const next = std::upper_bound(FrameTimes.begin(), FrameTimes.end(), frame, [](std::uint32_t number, FrameTimeType const & time) { return(number < time.Frame); });
	if (next == FrameTimes.begin()) {
		return(0);
	}
	FrameTimeType const & time = *std::prev(next);
	return(time.Time + std::uint64_t(frame - time.Frame) * time.Micros);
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

	Over = !LastFrame || number > *LastFrame;
	return(!Over);
}


/// <summary>
/// The frame rate of the recorded match. 0 means no limit.
/// </summary>
int ReplayPlaybackClass::Get_Frame_Rate(void) const
{
	return(FrameMicros != 0 ? int(1000000u / FrameMicros) : 0);
}


/// <summary>
/// The frame rate at the speed that the viewer has chosen. 0 means no limit.
/// </summary>
int ReplayPlaybackClass::Get_Play_Rate(void) const
{
	int const rate = FrameMicros != 0 ? Get_Frame_Rate() : DEFAULT_FRAME_RATE;
	switch (Speed) {
		case Replay::SpeedType::HALF:		return(std::max(rate / 2, 1));
		case Replay::SpeedType::NORMAL:		return(rate);
		case Replay::SpeedType::DOUBLE:		return(rate * 2);
		case Replay::SpeedType::QUADRUPLE:	return(rate * 4);
		case Replay::SpeedType::OCTUPLE:	return(rate * 8);
		case Replay::SpeedType::UNLIMITED:	return(0);
	}
	return(rate);
}


void ReplayPlaybackClass::Toggle_Pause(void)
{
	Paused = !Paused;
	Stepping = false;
}


/// <summary>
/// False while the replay is paused. Call this once per frame, because it uses up a Step_Frame.
/// </summary>
bool ReplayPlaybackClass::Is_Frame_Due(void)
{
	bool const due = !Paused || Stepping;
	Stepping = false;
	return(due);
}


/// <summary>
/// If the replay isn't paused, this only pauses it.
/// </summary>
void ReplayPlaybackClass::Step_Frame(void)
{
	Stepping = Paused;
	Paused = true;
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
