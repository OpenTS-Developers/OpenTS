/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "replay/replayreader.h"
#include "replay/replayrecorder.h"

#include "fixtures.h"

#include "doctest/doctest.h"

#include <cstdint>
#include <memory>
#include <optional>
#include <utility>
#include <vector>

using namespace Replay;


namespace {

struct Recording {
	FileStatus Status = FileStatus::MALFORMED;
	std::vector<std::pair<std::uint32_t, Message::Frame>> Records;
	std::optional<Message::RecordingSummary> Summary;
};


Recording Read_Recording(ByteVector const & file)
{
	Recording recording;
	{
		InputFile source(file);
		FileReader reader(source);
		if (reader.Open() != ReadResult::OK) {
			return(recording);
		}
		recording.Status = Verify_File(reader).Status;
	}

	InputFile source(file);
	FileReader reader(source);
	REQUIRE(reader.Open() == ReadResult::OK);
	std::uint32_t frame = 0;
	Message::Frame record;
	while (reader.Get_Frame(frame, record) == FrameStep::RECORD) {
		recording.Records.emplace_back(frame, record);
	}
	if (reader.Complete()) {
		Message::RecordingSummary summary;
		REQUIRE(reader.Get_Summary(summary) == ReadResult::OK);
		recording.Summary = summary;
	}
	return(recording);
}


Message::Event Sample_Event(std::uint32_t type, std::uint32_t house)
{
	Message::Event event;
	event.Type = type;
	event.House = house;
	event.Due = 0;
	event.Payload = { std::uint8_t(type), 1, 2 };
	return(event);
}


// Start opens the file itself.
template<typename T, typename... Args>
std::shared_ptr<T> Closed_File(Args... args)
{
	auto file = std::make_shared<T>(args...);
	file->Close();
	return(file);
}


WriteResult Start(ReplayRecorderClass & recorder, std::shared_ptr<FileClass> file, std::vector<bool> defeated = {})
{
	ByteVector const init = Sample_Init();
	return(recorder.Start(std::move(file), Sample_Info(), Sample_Launch(), init, std::nullopt, std::move(defeated)));
}

}


TEST_CASE("a recorded game reads back with every frame, event, and summary value")
{
	auto const file = Closed_File<MemoryFile>();
	ReplayRecorderClass recorder;
	REQUIRE(Start(recorder, file) == WriteResult::OK);
	CHECK(recorder.Is_Recording());

	for (int frame = 0; frame < 1000; frame++) {
		recorder.Begin_Frame(frame, 30);
		recorder.Record_Hash(unsigned(frame) * 3);
		if (frame == 10) {
			recorder.Record_Event(Sample_Event(4, 1));
			recorder.Record_Event(Sample_Event(7, 0));
			recorder.Record_Event_Result(false);
		}
		if (frame == 20) {
			recorder.Record_Defeats({ false, false, false, true });
			recorder.Record_Defeats({ false, true, false, true });
		}
	}
	recorder.Record_Desync(500);
	recorder.Record_Desync(400);
	recorder.Record_Desync(600);

	REQUIRE(recorder.Finish(true, 1794800100, 16000000) == WriteResult::OK);
	CHECK_FALSE(recorder.Is_Recording());

	Recording const recording = Read_Recording(file->Written());
	CHECK(recording.Status == FileStatus::COMPLETE);
	REQUIRE(recording.Records.size() == 1000);
	for (std::uint32_t frame = 0; frame < 1000; frame++) {
		CAPTURE(frame);
		Message::Frame const & record = recording.Records[frame].second;
		CHECK(recording.Records[frame].first == frame);
		CHECK(record.Hash == frame * 3);
		CHECK(record.FrameMicros == (frame == 0 ? std::optional<std::uint32_t>(33333) : std::nullopt));
	}

	std::vector<Message::Event> const & events = recording.Records[10].second.Events;
	REQUIRE(events.size() == 2);
	CHECK(events[0].Type == 4);
	CHECK_FALSE(events[0].Rejected);
	CHECK(events[1].Type == 7);
	CHECK(events[1].Rejected);

	CHECK(recording.Records[20].second.Defeated == std::vector<std::uint32_t>{ 1, 3 });

	REQUIRE(recording.Summary);
	CHECK(recording.Summary->LastFrame == 999u);
	CHECK(recording.Summary->DesyncFrame == 400u);
	CHECK(recording.Summary->Completed);
	CHECK(recording.Summary->EndedAt == 1794800100u);
	CHECK(recording.Summary->ElapsedMicros == 16000000u);
	CHECK(recording.Summary->GameMicros == 1000u * 33333u);
}


TEST_CASE("frame_micros is written again only when it changes")
{
	auto const file = Closed_File<MemoryFile>();
	ReplayRecorderClass recorder;
	REQUIRE(Start(recorder, file) == WriteResult::OK);

	int const frame_rates[] = { 60, 60, 30, 30, 0, 60 };
	for (int frame = 0; frame < 6; frame++) {
		recorder.Begin_Frame(frame, frame_rates[frame]);
		recorder.Record_Hash(unsigned(frame));
	}
	REQUIRE(recorder.Finish(false, 0, std::nullopt) == WriteResult::OK);

	Recording const recording = Read_Recording(file->Written());
	REQUIRE(recording.Records.size() == 6);
	CHECK(recording.Records[0].second.FrameMicros == 16666u);
	CHECK_FALSE(recording.Records[1].second.FrameMicros);
	CHECK(recording.Records[2].second.FrameMicros == 33333u);
	CHECK_FALSE(recording.Records[3].second.FrameMicros);
	CHECK(recording.Records[4].second.FrameMicros == 0u);
	CHECK(recording.Records[5].second.FrameMicros == 16666u);
	REQUIRE(recording.Summary);
	CHECK(recording.Summary->GameMicros == 16666u * 3 + 33333u * 2);
	CHECK_FALSE(recording.Summary->ElapsedMicros);
}


TEST_CASE("a frame begun twice, or out of order, stays one record")
{
	auto const file = Closed_File<MemoryFile>();
	ReplayRecorderClass recorder;
	REQUIRE(Start(recorder, file) == WriteResult::OK);

	recorder.Begin_Frame(0, 10000);
	recorder.Begin_Frame(5, 10000);
	recorder.Record_Hash(1);
	recorder.Begin_Frame(5, 10000);
	recorder.Begin_Frame(3, 10000);
	recorder.Begin_Frame(-1, 10000);
	recorder.Record_Event(Sample_Event(2, 0));
	REQUIRE(recorder.Finish(false, 0, std::nullopt) == WriteResult::OK);

	Recording const recording = Read_Recording(file->Written());
	CHECK(recording.Status == FileStatus::COMPLETE);
	REQUIRE(recording.Records.size() == 2);
	CHECK(recording.Records[0].first == 0);
	CHECK(recording.Records[1].first == 5);
	CHECK(recording.Records[1].second.Hash == 1u);
	CHECK(recording.Records[1].second.Events.size() == 1);
	REQUIRE(recording.Summary);
	CHECK(recording.Summary->GameMicros == 200u);
}


TEST_CASE("only the houses defeated after the start are recorded as defeated")
{
	auto const file = Closed_File<MemoryFile>();
	ReplayRecorderClass recorder;
	REQUIRE(Start(recorder, file, { true, false }) == WriteResult::OK);

	std::vector<bool> const defeated[] = { { true, false }, { true, true, false }, { true, true, true } };
	for (int frame = 0; frame < 3; frame++) {
		recorder.Begin_Frame(frame, 30);
		recorder.Record_Hash(unsigned(frame));
		recorder.Record_Defeats(defeated[frame]);
	}
	REQUIRE(recorder.Finish(true, 0, std::nullopt) == WriteResult::OK);

	Recording const recording = Read_Recording(file->Written());
	REQUIRE(recording.Records.size() == 3);
	CHECK(recording.Records[0].second.Defeated.empty());
	CHECK(recording.Records[1].second.Defeated == std::vector<std::uint32_t>{ 1 });
	CHECK(recording.Records[2].second.Defeated == std::vector<std::uint32_t>{ 2 });
}


TEST_CASE("the statistics are written when the recording ends")
{
	Launch::Message::Statistics statistics;
	Launch::Message::ObjectType type;
	type.Category = Launch::ObjectCategory::VEHICLE;
	type.Index = 3;
	type.Id = "HARV";
	statistics.Types = { type };
	Launch::Message::HouseStatistics house;
	house.House = 1;
	house.Outcome = Launch::GameOutcome::WON;
	house.Counts = { Launch::Message::TypeCount{ Launch::CountKind::LOST, Launch::ObjectCategory::VEHICLE, 3, 2, {} } };
	statistics.Houses = { house };

	auto const file = Closed_File<MemoryFile>();
	ReplayRecorderClass recorder;
	REQUIRE(Start(recorder, file) == WriteResult::OK);
	recorder.Begin_Frame(0, 10000);
	recorder.Record_Hash(7);
	REQUIRE(recorder.Finish(true, 5, std::nullopt, &statistics) == WriteResult::OK);

	Recording const recording = Read_Recording(file->Written());
	CHECK(recording.Status == FileStatus::COMPLETE);
	CHECK(recording.Summary);

	InputFile source(file->Written());
	FileReader reader(source);
	REQUIRE(reader.Open() == ReadResult::OK);
	Launch::Message::Statistics written;
	REQUIRE(reader.Get_Statistics(written) == ReadResult::OK);
	REQUIRE(written.Types.size() == 1);
	CHECK(written.Types[0].Id == "HARV");
	REQUIRE(written.Houses.size() == 1);
	CHECK(written.Houses[0].House == 1);
	CHECK(written.Houses[0].Outcome == Launch::GameOutcome::WON);
	REQUIRE(written.Houses[0].Counts.size() == 1);
	CHECK(written.Houses[0].Counts[0].Count == 2);
}


TEST_CASE("nothing is recorded after Finish until the next Start")
{
	auto const file = Closed_File<MemoryFile>();
	ReplayRecorderClass recorder;
	CHECK(recorder.Finish(true, 0, std::nullopt) == WriteResult::STATE);
	REQUIRE(Start(recorder, file) == WriteResult::OK);

	recorder.Begin_Frame(0, 10000);
	recorder.Record_Hash(7);
	REQUIRE(recorder.Finish(true, 5, std::nullopt) == WriteResult::OK);
	CHECK_FALSE(file->Is_Open());
	ByteVector const written = file->Written();

	recorder.Begin_Frame(1, 10000);
	recorder.Record_Hash(8);
	recorder.Record_Event(Sample_Event(2, 0));
	recorder.Record_Event_Result(false);
	recorder.Record_Defeats({ true });
	recorder.Record_Desync(0);
	CHECK(recorder.Finish(false, 9, std::nullopt) == WriteResult::STATE);
	CHECK(file->Written() == written);

	Recording const recording = Read_Recording(written);
	CHECK(recording.Status == FileStatus::COMPLETE);
	REQUIRE(recording.Summary);
	CHECK(recording.Summary->Completed);
	CHECK_FALSE(recording.Summary->DesyncFrame);
}


TEST_CASE("a second Start finishes the open recording and begins an empty one")
{
	auto const first = Closed_File<MemoryFile>();
	auto const second = Closed_File<MemoryFile>();
	ReplayRecorderClass recorder;
	REQUIRE(Start(recorder, first) == WriteResult::OK);
	recorder.Begin_Frame(4, 30);
	recorder.Record_Hash(1);
	recorder.Record_Desync(4);

	REQUIRE(Start(recorder, second) == WriteResult::OK);
	recorder.Begin_Frame(0, 60);
	recorder.Record_Hash(2);
	REQUIRE(recorder.Finish(true, 0, std::nullopt) == WriteResult::OK);

	Recording const old = Read_Recording(first->Written());
	CHECK(old.Status == FileStatus::COMPLETE);
	REQUIRE(old.Summary);
	CHECK_FALSE(old.Summary->Completed);
	CHECK(old.Summary->LastFrame == 4u);

	Recording const recording = Read_Recording(second->Written());
	CHECK(recording.Status == FileStatus::COMPLETE);
	REQUIRE(recording.Records.size() == 1);
	CHECK(recording.Records[0].first == 0);
	REQUIRE(recording.Summary);
	CHECK(recording.Summary->GameMicros == 16666u);
	CHECK_FALSE(recording.Summary->DesyncFrame);
}


TEST_CASE("a setup the format rejects starts no recording and opens no file")
{
	auto const file = Closed_File<MemoryFile>();
	ReplayRecorderClass recorder;
	Message::RecordingInfo info = Sample_Info();
	info.MapName.assign(LimitsType().String + 1, 'x');
	ByteVector const init = Sample_Init();
	CHECK(recorder.Start(file, info, Sample_Launch(), init, std::nullopt, {}) == WriteResult::REJECTED);
	CHECK_FALSE(recorder.Is_Recording());
	CHECK_FALSE(file->Is_Open());
	CHECK(recorder.Finish(true, 0, std::nullopt) == WriteResult::STATE);
}


TEST_CASE("a recording that ends before its first frame has no last frame")
{
	auto const file = Closed_File<MemoryFile>();
	ReplayRecorderClass recorder;
	REQUIRE(Start(recorder, file) == WriteResult::OK);
	recorder.Record_Hash(1);
	recorder.Record_Event(Sample_Event(2, 0));
	REQUIRE(recorder.Finish(false, 0, std::nullopt) == WriteResult::OK);

	Recording const recording = Read_Recording(file->Written());
	CHECK(recording.Status == FileStatus::COMPLETE);
	CHECK(recording.Records.empty());
	REQUIRE(recording.Summary);
	CHECK_FALSE(recording.Summary->LastFrame);
	CHECK_FALSE(recording.Summary->GameMicros);
}


TEST_CASE("a frame record the writer rejects ends the recording")
{
	auto const file = Closed_File<MemoryFile>();
	ReplayRecorderClass recorder;
	REQUIRE(Start(recorder, file) == WriteResult::OK);

	recorder.Begin_Frame(0, 10000);
	recorder.Record_Hash(1);
	recorder.Begin_Frame(1, 10000);
	Message::Event oversized = Sample_Event(2, 0);
	oversized.Payload.assign(LimitsType().EventPayload + 1, 0);
	recorder.Record_Event(oversized);
	recorder.Begin_Frame(2, 10000);
	CHECK_FALSE(recorder.Is_Recording());

	CHECK(recorder.Finish(true, 0, std::nullopt) == WriteResult::REJECTED);
	Recording const recording = Read_Recording(file->Written());
	CHECK(recording.Status == FileStatus::INCOMPLETE);
	CHECK_FALSE(recording.Summary);
}


TEST_CASE("a write that fails ends the recording")
{
	auto const file = Closed_File<FailingFile>(1, 0);
	ReplayRecorderClass recorder;
	REQUIRE(Start(recorder, file) == WriteResult::OK);
	recorder.Begin_Frame(0, 10000);
	recorder.Record_Hash(1);
	recorder.Begin_Frame(1, 10000);
	CHECK_FALSE(recorder.Is_Recording());
	CHECK(recorder.Finish(true, 0, std::nullopt) == WriteResult::FAILED);
}
