/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "replay/replayplayback.h"
#include "replay/replayrecorder.h"

#include "fixtures.h"

#include "doctest/doctest.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

using namespace Replay;


namespace {

Message::StartState Sample_State(void)
{
	Message::StartState state;
	state.Hash = 0x12345678;
	state.RandomTable = { 0xAABBCCDD, 0 };
	state.UniqueId = 300;
	state.HouseCount = 2;
	return(state);
}


// An event, and whether it was rejected.
struct Played {
	std::uint32_t Type = 0;
	std::uint32_t House = 0;
	std::int32_t Due = 0;
	Bytes Payload;
	bool Rejected = false;

	bool operator == (Played const &) const = default;
};


using Script = std::map<int, std::vector<Played>>;


Played Event_Of(std::uint32_t type, std::uint32_t house, std::int32_t due, std::uint8_t tag, bool rejected = false)
{
	return(Played{ type, house, due, { tag, std::uint8_t(type), 7 }, rejected });
}


Script Sample_Script(void)
{
	Script script;
	script[0] = { Event_Of(4, 1, 3, 1) };
	script[10] = { Event_Of(4, 1, 3, 1), Event_Of(9, 0, 0, 2, true), Event_Of(4, 0, -2, 3) };
	script[905] = { Event_Of(4, 0, -2, 3) };
	script[1499] = { Event_Of(9, 0, 0, 2) };
	return(script);
}


// Values that can't be compressed well, like real checksums.
std::uint32_t Sample_Hash(int frame)
{
	return((std::uint32_t(frame) + 1) * 2654435761u);
}


std::shared_ptr<MemoryFile> New_File(void)
{
	auto file = std::make_shared<MemoryFile>();
	file->Close();
	return(file);
}


// With finished = false, the file ends as if the game had crashed.
ByteVector Record(Script const & script, int last, bool finished = true, std::optional<ByteVector> map = std::nullopt)
{
	auto const file = New_File();
	ReplayRecorderClass recorder;
	ByteVector const init = Encoded(Sample_State());
	REQUIRE(recorder.Start(file, Sample_Info(), Sample_Launch(), init, map ? std::optional<ByteSpan>(*map) : std::nullopt, {}) == WriteResult::OK);

	for (int frame = 0; frame <= last; frame++) {
		recorder.Begin_Frame(frame, 30);
		recorder.Record_Hash(Sample_Hash(frame));
		auto const events = script.find(frame);
		if (events == script.end()) {
			continue;
		}
		for (Played const & played : events->second) {
			Message::Event event;
			event.Type = played.Type;
			event.House = played.House;
			event.Due = played.Due;
			event.Payload = played.Payload;
			recorder.Record_Event(std::move(event));
			recorder.Record_Event_Result(!played.Rejected);
		}
	}
	if (!finished) {
		return(file->Flushed());
	}
	REQUIRE(recorder.Finish(true, 1794800100, 33333) == WriteResult::OK);
	return(file->Written());
}


ByteVector Record_Sections(Message::RecordingInfo const & info, ByteVector const & init)
{
	auto const file = New_File();
	ReplayRecorderClass recorder;
	REQUIRE(recorder.Start(file, info, Sample_Launch(), init, std::nullopt, {}) == WriteResult::OK);
	REQUIRE(recorder.Finish(false, 1794800100, std::nullopt) == WriteResult::OK);
	return(file->Written());
}


OpenResult Open(ReplayPlaybackClass & playback, ByteVector const & file)
{
	return(playback.Open(std::make_unique<InputFile>(file)));
}


ReplayPlaybackClass Opened(ByteVector const & file)
{
	ReplayPlaybackClass playback;
	REQUIRE(Open(playback, file) == OpenResult::OK);
	return(playback);
}


SealsType Seals_Of(ByteVector const & file)
{
	InputFile source(file);
	FileReader reader(source);
	REQUIRE(reader.Open() == ReadResult::OK);
	SealsType const read = Read_Seals(reader);
	REQUIRE(read.Result == ReadResult::OK);
	return(read);
}

}


TEST_CASE("a recording played back gives the same events at the same frames")
{
	Script const script = Sample_Script();
	int const last = 1600;
	ReplayPlaybackClass playback = Opened(Record(script, last));
	CHECK(playback.Info().MapName == "Synthetic Map");
	CHECK(playback.Has_End());

	Script played;
	int frame = 0;
	for (; playback.Begin_Frame(frame); frame++) {
		CHECK(playback.Get_Frame_Rate() == 30);
		CHECK(playback.Check_Hash(Sample_Hash(frame)));
		while (Message::Event const * const event = playback.Get_Next_Event()) {
			played[frame].push_back(Played{ event->Type, event->House, event->Due, event->Payload, event->Rejected });
			CHECK(playback.Check_Event_Result(!event->Rejected));
		}
	}

	CHECK(frame == last + 1);
	CHECK(played == script);
	CHECK(playback.Checked_Hashes() == std::size_t(last) + 1);
	CHECK_FALSE(playback.Differences().Any());
	CHECK_FALSE(playback.Is_Damaged());
	CHECK(playback.Last_Record() == std::uint32_t(last));

	playback.Close();
	CHECK_FALSE(playback.Is_Active());
	CHECK_FALSE(playback.Last_Record());
	CHECK(playback.Checked_Hashes() == 0);
	CHECK(playback.Get_Frame_Rate() == 0);
}


TEST_CASE("a recording that was never finished ends after its last record")
{
	ReplayPlaybackClass playback = Opened(Record(Sample_Script(), 200, false));
	CHECK_FALSE(playback.Has_End());

	int frame = 0;
	for (; playback.Begin_Frame(frame); frame++) {
		CHECK(playback.Last_Record() == std::uint32_t(frame));
	}
	CHECK(frame > 100);
	CHECK(frame <= 201);
	CHECK(playback.Last_Record() == std::uint32_t(frame - 1));
	CHECK_FALSE(playback.Is_Damaged());
}


TEST_CASE("records of skipped frames are dropped")
{
	ReplayPlaybackClass playback = Opened(Record(Sample_Script(), 20));

	REQUIRE(playback.Begin_Frame(10));
	CHECK(playback.Check_Hash(Sample_Hash(10)));
	int events = 0;
	while (playback.Get_Next_Event() != nullptr) {
		events++;
	}
	CHECK(events == 3);

	CHECK(playback.Begin_Frame(20));
	CHECK(playback.Last_Record() == 20u);
	CHECK(playback.Get_Next_Event() == nullptr);
	CHECK_FALSE(playback.Begin_Frame(21));
}


TEST_CASE("beginning a frame twice loses none of its events")
{
	ReplayPlaybackClass playback = Opened(Record(Sample_Script(), 20));
	REQUIRE(playback.Begin_Frame(10));
	CHECK(playback.Get_Next_Event() != nullptr);
	REQUIRE(playback.Begin_Frame(10));
	CHECK(playback.Get_Next_Event() != nullptr);
	CHECK(playback.Get_Next_Event() != nullptr);
	CHECK(playback.Get_Next_Event() == nullptr);
}


TEST_CASE("a recording without frames is over at once")
{
	ReplayPlaybackClass playback = Opened(Record_Sections(Sample_Info(), Encoded(Sample_State())));
	CHECK_FALSE(playback.Begin_Frame(0));
	CHECK_FALSE(playback.Last_Record());
	CHECK_FALSE(playback.Is_Damaged());
	CHECK(playback.Get_Length() == 0);
}


TEST_CASE("a damaged recording plays the frames read before the damage")
{
	int const last = 12000;
	ByteVector file = Record(Sample_Script(), last);
	for (SectionEntry const & section : Walk_Sections(file)) {
		if (section.Tag == TAG_FRMS) {
			std::size_t const late = section.Offset + std::size_t(section.Stored / 4 * 3);
			std::fill_n(file.begin() + std::ptrdiff_t(late), 64, std::uint8_t(0xFF));
		}
	}

	ReplayPlaybackClass playback = Opened(file);
	CHECK(playback.Has_End());
	int frame = 0;
	while (playback.Begin_Frame(frame)) {
		frame++;
	}
	CHECK(playback.Is_Damaged());
	CHECK(frame < last);
	CHECK(playback.Get_Length() == std::uint64_t(frame) * 33333);
	REQUIRE(playback.Last_Record());
	CHECK(*playback.Last_Record() == std::uint32_t(frame - 1));

	// The damage is found before any frame is played.
	SealsType const read = Opened(file).Read_Seals();
	CHECK(read.Result != ReadResult::OK);
	CHECK(read.LastRecord == playback.Last_Record());
}


TEST_CASE("only an OpenTS recording of this data version opens")
{
	ByteVector const init = Encoded(Sample_State());

	// INIT of another engine can't be read.
	Message::RecordingInfo info = Sample_Info();
	info.Engine = "other";
	ReplayPlaybackClass playback;
	CHECK(Open(playback, Record_Sections(info, From_Hex("08 05"))) == OpenResult::OTHER_ENGINE);
	CHECK_FALSE(playback.Is_Active());
	CHECK(playback.Info().Engine == "other");

	info = Sample_Info();
	info.DataVersion = REPLAY_DATA_VERSION + 1;
	CHECK(Open(playback, Record_Sections(info, From_Hex("08 05"))) == OpenResult::OTHER_VERSION);
	CHECK_FALSE(playback.Is_Active());
	CHECK(playback.Info().DataVersion == REPLAY_DATA_VERSION + 1);

	CHECK(Open(playback, Record_Sections(Sample_Info(), From_Hex("08 05"))) == OpenResult::UNREADABLE);
	CHECK(Open(playback, Record_Sections(Sample_Info(), init)) == OpenResult::OK);
	CHECK(Open(playback, From_Hex("00 01 02")) == OpenResult::UNREADABLE);

	// The codec comes after the tag.
	ByteVector file = Record({}, 5);
	ByteVector const tag = Bytes_Of("FRMS");
	auto const frames = std::search(file.begin(), file.end(), tag.begin(), tag.end());
	REQUIRE(frames != file.end());
	frames[4] = 9;
	CHECK(Open(playback, file) == OpenResult::UNREADABLE);
}


TEST_CASE("the stored map is read back, and a recording without one has none")
{
	ByteVector const map = From_Hex("5b 42 61 73 69 63 5d");
	ReplayPlaybackClass with_map = Opened(Record({}, 5, true, map));
	CHECK(with_map.Has_Map());
	Bytes read;
	REQUIRE(with_map.Read_Map(read));
	CHECK(read == map);

	ReplayPlaybackClass without = Opened(Record({}, 5));
	CHECK_FALSE(without.Has_Map());
	CHECK_FALSE(without.Read_Map(read));
}


TEST_CASE("a playback keeps the first difference of each kind")
{
	Script script = Sample_Script();
	script[12] = { Event_Of(4, 1, 3, 1) };
	ReplayPlaybackClass playback = Opened(Record(script, 20));

	Message::StartState current = Sample_State();
	current.HouseCount++;
	CHECK_FALSE(playback.Is_Started());
	CHECK_FALSE(playback.Start(current, Message::BuildIdentity()));
	CHECK(playback.Is_Started());
	CHECK(std::string(playback.Differences().Start) == "the number of houses");

	REQUIRE(playback.Begin_Frame(1));
	CHECK(playback.Check_Hash(Sample_Hash(1)));
	REQUIRE(playback.Begin_Frame(3));
	CHECK_FALSE(playback.Check_Hash(9));
	REQUIRE(playback.Begin_Frame(4));
	CHECK(playback.Check_Hash(10));
	CHECK(playback.Checked_Hashes() == 3);

	REQUIRE(playback.Begin_Frame(10));
	REQUIRE(playback.Get_Next_Event() != nullptr);
	CHECK(playback.Check_Event_Result(true));
	CHECK_FALSE(playback.Differences().OutcomeFrame);
	REQUIRE(playback.Get_Next_Event() != nullptr);
	CHECK_FALSE(playback.Check_Event_Result(true));
	REQUIRE(playback.Get_Next_Event() != nullptr);
	CHECK_FALSE(playback.Check_Event_Result(false));

	REQUIRE(playback.Begin_Frame(12));
	REQUIRE(playback.Get_Next_Event() != nullptr);
	CHECK_FALSE(playback.Check_Event_Result(false));

	DifferenceType const & found = playback.Differences();
	CHECK(found.HashFrame == 3u);
	CHECK(found.RecordedHash == Sample_Hash(3));
	CHECK(found.CurrentHash == 9);
	CHECK(found.OutcomeFrame == 10u);

	// There is no recorded checksum after the last frame.
	CHECK_FALSE(playback.Begin_Frame(21));
	CHECK(playback.Check_Hash(0));
	CHECK(playback.Checked_Hashes() == 3);
}


TEST_CASE("the difference at the start names the most specific part")
{
	ReplayPlaybackClass playback = Opened(Record(Sample_Script(), 20));
	Message::StartState current = Sample_State();
	auto const difference = [&] {
		CHECK_FALSE(playback.Start(current, Message::BuildIdentity()));
		return(std::string(playback.Differences().Start));
	};

	CHECK(playback.Start(current, Message::BuildIdentity()));
	CHECK(playback.Differences().Start == nullptr);

	current.Hash = 1;
	CHECK(difference() == "the game state");
	current.RandomTable[1] = 5;
	CHECK(difference() == "the state of the random number generator");
	current.UniqueId++;
	CHECK(difference() == "the next object ID");
	current.HouseCount++;
	CHECK(difference() == "the number of houses");
}


TEST_CASE("a recording from another build can still play out the same")
{
	Message::BuildIdentity const identity{ 1, 2, 3, 4 };
	Message::RecordingInfo info = Sample_Info();
	info.Build = identity;
	ByteVector const file = Record_Sections(info, Encoded(Sample_State()));

	ReplayPlaybackClass playback = Opened(file);
	CHECK(playback.Start(Sample_State(), identity));
	CHECK_FALSE(playback.Differences().Build);

	playback = Opened(file);
	CHECK(playback.Start(Sample_State(), Message::BuildIdentity{ 1, 2, 3, 5 }));
	CHECK(playback.Differences().Build);
	CHECK_FALSE(playback.Differences().Any());
}


TEST_CASE("the seals of two recordings of one game agree, and differ from the interval of a changed event")
{
	Script const script = Sample_Script();
	ByteVector const first = Record(script, 1600);

	SealsType const recorded = Seals_Of(first);
	CHECK(recorded.LastRecord == 1600u);
	// END contains all seals again, and the final one.
	REQUIRE(recorded.Seals.size() == 3);
	CHECK(recorded.Seals[0].Through == 899);
	CHECK(recorded.Seals[1].Through == 899);
	CHECK(recorded.Seals[2].Through == 1600);

	CHECK_FALSE(First_Seal_Difference(recorded, Seals_Of(Record(script, 1600))));

	Script changed = script;
	changed[1499][0].Payload[2] = 8;
	CHECK(First_Seal_Difference(recorded, Seals_Of(Record(changed, 1600))) == 1600u);

	changed = script;
	changed[10][0].Payload[2] = 8;
	CHECK(First_Seal_Difference(recorded, Seals_Of(Record(changed, 1600))) == 899u);

	SealsType partial = recorded;
	partial.Seals.pop_back();
	CHECK(First_Seal_Difference(recorded, partial) == 1600u);

	// An unfinished recording has fewer seals, which isn't a difference.
	CHECK_FALSE(First_Seal_Difference(Seals_Of(Record(script, 1600, false)), recorded));
}


TEST_CASE("a playback checks a recording's seals against its own frames, and can then play it")
{
	ReplayPlaybackClass playback = Opened(Record(Sample_Script(), 1600));
	SealReport report = playback.Verify_Seals();
	CHECK(report.Status == SealStatus::VERIFIED);
	CHECK(report.LastRecord == 1600u);
	CHECK(playback.Begin_Frame(0));
	CHECK(playback.Last_Record() == 0u);

	ByteVector const unfinished = Record(Sample_Script(), 1000, false);
	report = Opened(unfinished).Verify_Seals();
	CHECK(report.Status == SealStatus::VERIFIED);
	CHECK(report.LastRecord == Seals_Of(unfinished).LastRecord);

	ByteVector altered = Record(Sample_Script(), 1600);
	Bytes const seal = Seals_Of(altered).Seals.back().Hash;
	auto const place = std::search(altered.begin(), altered.end(), seal.begin(), seal.end());
	REQUIRE(place != altered.end());
	place[0] ^= 1;
	report = Opened(altered).Verify_Seals();
	CHECK(report.Status == SealStatus::MISMATCH);
	CHECK(report.FirstMismatch == 1600u);
}


TEST_CASE("the length of a recording is the time of all its frames, even if it was never finished")
{
	ReplayPlaybackClass playback = Opened(Record(Sample_Script(), 1600));
	CHECK(playback.Get_Time() == 0);
	CHECK(playback.Get_Length() == 1601u * 33333u);
	REQUIRE(playback.Begin_Frame(0));
	CHECK(playback.Get_Time() == 0);
	REQUIRE(playback.Begin_Frame(1));
	CHECK(playback.Get_Time() == 33333);
	REQUIRE(playback.Begin_Frame(1600));
	CHECK_FALSE(playback.Is_Over());
	CHECK_FALSE(playback.Begin_Frame(1601));
	CHECK(playback.Is_Over());
	CHECK_FALSE(playback.Begin_Frame(1601));
	CHECK(playback.Get_Time() == playback.Get_Length());

	ByteVector const unfinished = Record(Sample_Script(), 200, false);
	std::uint32_t const last = *Seals_Of(unfinished).LastRecord;
	CHECK(Opened(unfinished).Get_Length() == std::uint64_t(last + 1) * 33333);
}


TEST_CASE("a paused playback waits, and continues for a single frame at a time")
{
	ReplayPlaybackClass playback = Opened(Record(Sample_Script(), 20));
	REQUIRE(playback.Begin_Frame(0));
	CHECK(playback.Is_Frame_Due());

	playback.Toggle_Pause();
	CHECK(playback.Is_Paused());
	REQUIRE(playback.Begin_Frame(1));
	CHECK_FALSE(playback.Is_Frame_Due());
	REQUIRE(playback.Begin_Frame(1));
	CHECK_FALSE(playback.Is_Frame_Due());

	playback.Step_Frame();
	REQUIRE(playback.Begin_Frame(1));
	CHECK(playback.Is_Frame_Due());
	REQUIRE(playback.Begin_Frame(2));
	CHECK_FALSE(playback.Is_Frame_Due());

	// The next step can already be requested before the next frame begins.
	playback.Step_Frame();
	REQUIRE(playback.Begin_Frame(2));
	CHECK(playback.Is_Frame_Due());
	playback.Step_Frame();
	REQUIRE(playback.Begin_Frame(3));
	CHECK(playback.Is_Frame_Due());

	playback.Toggle_Pause();
	CHECK_FALSE(playback.Is_Paused());
	CHECK(playback.Is_Frame_Due());

	// While the replay is running, the first step only pauses it.
	playback.Step_Frame();
	CHECK_FALSE(playback.Is_Frame_Due());
}


TEST_CASE("the speed changes how fast a recording is played, but not its recorded frame rate or time")
{
	ReplayPlaybackClass playback = Opened(Record(Sample_Script(), 20));
	for (int frame = 0; frame <= 5; frame++) {
		REQUIRE(playback.Begin_Frame(frame));
	}
	std::uint64_t const time = playback.Get_Time();

	std::pair<SpeedType, int> const rates[] = { { SpeedType::HALF, 15 }, { SpeedType::NORMAL, 30 }, { SpeedType::DOUBLE, 60 }, { SpeedType::QUADRUPLE, 120 }, { SpeedType::OCTUPLE, 240 }, { SpeedType::UNLIMITED, 0 } };
	CHECK(playback.Get_Speed() == SpeedType::NORMAL);
	for (auto const & [speed, rate] : rates) {
		playback.Set_Speed(speed);
		CHECK(playback.Get_Play_Rate() == rate);
		CHECK(playback.Get_Frame_Rate() == 30);
		CHECK(playback.Get_Time() == time);
		CHECK(playback.Is_Sound_Off() == (rate == 0 || rate > 60));
	}
}


TEST_CASE("a playback runs at the recorded frame rate, or at 60 frames per second if there was no limit")
{
	auto const file = New_File();
	ReplayRecorderClass recorder;
	REQUIRE(recorder.Start(file, Sample_Info(), Sample_Launch(), Encoded(Sample_State()), std::nullopt, {}) == WriteResult::OK);
	int const frame_rates[] = { 0, 60, 60, 30, 15 };
	for (int frame = 0; frame < 5; frame++) {
		recorder.Begin_Frame(frame, frame_rates[frame]);
		recorder.Record_Hash(unsigned(frame));
	}
	REQUIRE(recorder.Finish(false, 0, std::nullopt) == WriteResult::OK);

	ReplayPlaybackClass playback = Opened(file->Written());
	int const expected[] = { 60, 60, 60, 30, 15 };
	std::uint64_t const times[] = { 0, 16666, 33332, 49998, 83331 };
	for (int frame = 0; frame < 5; frame++) {
		REQUIRE(playback.Begin_Frame(frame));
		CHECK(playback.Get_Frame_Rate() == frame_rates[frame]);
		CHECK(playback.Get_Play_Rate() == expected[frame]);
		CHECK(playback.Get_Time() == times[frame]);
	}
	CHECK(playback.Get_Length() == 83331 + 66666);
}
