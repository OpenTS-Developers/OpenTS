/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

// Tests the payload of each event type in a replay.

#include "always.h"

#include "event.h"
#include "replay/replayevent.h"
#include "replay/replay.hh"

#include "doctest/doctest.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <utility>


namespace {

using FrameInfoType = decltype(std::declval<EventClass>().Data.FrameInfo);
using VariableType = decltype(std::declval<EventClass>().Data.Variable);

std::uint8_t const * Data_Bytes(EventClass const & event)
{
	return(reinterpret_cast<std::uint8_t const *>(&event.Data));
}


// Every byte is different, so that a wrong offset is noticed.
EventClass Patterned_Event(unsigned char type)
{
	EventClass event;
	event.Type = type;
	event.ID = 2;
	event.Frame = 300;
	std::uint8_t * data = reinterpret_cast<std::uint8_t *>(&event.Data);
	for (std::size_t index = 0; index < sizeof(event.Data); index++) {
		data[index] = static_cast<std::uint8_t>(index + 1);
	}
	return(event);
}


// If one of these changes, increase REPLAY_DATA_VERSION.
struct PinnedType {
	char const * Name;
	unsigned Length;
};

constexpr std::array<PinnedType, 42> PINNED_V1 = {{
	{ "EMPTY", 0 }, { "POWERON", 8 }, { "POWEROFF", 8 }, { "ALLY", 4 },
	{ "MEGAMISSION", 28 }, { "MEGAMISSION_F", 36 }, { "IDLE", 8 }, { "SCATTER", 8 },
	{ "DESTRUCT", 0 }, { "DEPLOY", 8 }, { "PLACE", 9 }, { "OPTIONS", 0 },
	{ "GAMESPEED", 4 }, { "PRODUCE", 9 }, { "SUSPEND", 9 }, { "ABANDON", 9 },
	{ "PRIMARY", 8 }, { "SPECIAL_PLACE", 8 }, { "EXIT", 0 }, { "ANIMATION", 16 },
	{ "REPAIR", 8 }, { "SELL", 8 }, { "SELLCELL", 4 }, { "SPECIAL", 4 },
	{ "FRAMESYNC", 0 }, { "MESSAGE", 0 }, { "RESPONSE_TIME", 1 }, { "FRAMEINFO", 7 },
	{ "SAVEGAME", 0 }, { "ARCHIVE", 16 }, { "ADDPLAYER", 4 }, { "TIMING", 5 },
	{ "PROCESS_TIME", 2 }, { "PAGEUSER", 0 }, { "REMOVEPLAYER", 4 }, { "LATENCYFUDGE", 4 },
	{ "NETWORK_REPORT", 6 }, { "ABANDON_COUNT", 13 }, { "GRANT_CONTROL", 4 }, { "CHAT_PROOF", 16 },
	{ "SELECTED", 8 }, { "UNDEPLOY", 8 },
}};

}


TEST_CASE("the event table is the one of the current REPLAY_DATA_VERSION")
{
	INFO("an event type or payload length changed: raise REPLAY_DATA_VERSION and update the table");
	CHECK(Replay::REPLAY_DATA_VERSION == 1);
	REQUIRE(EventClass::LAST_EVENT == PINNED_V1.size());
	for (std::size_t type = 0; type < PINNED_V1.size(); type++) {
		CAPTURE(type);
		CHECK(std::strcmp(EventClass::EventNames[type], PINNED_V1[type].Name) == 0);
		CHECK(EventClass::EventLength[type] == PINNED_V1[type].Length);
	}
}


TEST_CASE("an event's payload is the data the network sends, and reads back")
{
	for (unsigned type = EventClass::EMPTY + 1; type < EventClass::LAST_EVENT; type++) {
		if (type == EventClass::ADDPLAYER) {
			continue;
		}
		CAPTURE(EventClass::EventNames[type]);
		EventClass const event = Patterned_Event(static_cast<unsigned char>(type));
		ProtoWire::Bytes const payload = Replay::Event_Payload(event);

		std::size_t const offset = type == EventClass::RESPONSE_TIME ? offsetof(FrameInfoType, Delay) : 0;
		REQUIRE(payload.size() == EventClass::EventLength[type]);
		CHECK(std::equal(payload.begin(), payload.end(), Data_Bytes(event) + offset));

		EventClass decoded;
		decoded.ID = 5;
		decoded.Frame = 7;
		ProtoWire::Bytes variable = { 1 };
		REQUIRE(Replay::Event_From_Payload(type, payload, decoded, variable));
		CHECK(decoded.Type == type);
		CHECK(decoded.ID == 5);
		CHECK(decoded.Frame == 7);
		CHECK(variable.empty());
		CHECK(Replay::Event_Payload(decoded) == payload);

		// All other bytes have to be 0.
		for (std::size_t index = 0; index < sizeof(decoded.Data); index++) {
			if (index < offset || index >= offset + payload.size()) {
				CAPTURE(index);
				CHECK(Data_Bytes(decoded)[index] == 0);
			}
		}
	}
}


TEST_CASE("a RESPONSE_TIME payload is the delay byte alone")
{
	EventClass event;
	event.Type = EventClass::RESPONSE_TIME;
	event.Data.FrameInfo.CRC = 0x12345678;
	event.Data.FrameInfo.CommandCount = 9;
	event.Data.FrameInfo.Delay = 42;
	CHECK(Replay::Event_Payload(event) == ProtoWire::Bytes{ 42 });
}


TEST_CASE("an ADDPLAYER payload is the data size and the data")
{
	std::array<std::uint8_t, 5> data = { 9, 8, 7, 6, 5 };
	EventClass event;
	event.Type = EventClass::ADDPLAYER;
	event.Data.Variable.Pointer = data.data();
	event.Data.Variable.Size = unsigned(data.size());
	ProtoWire::Bytes const payload = Replay::Event_Payload(event);
	CHECK(payload == ProtoWire::Bytes{ 5, 0, 0, 0, 9, 8, 7, 6, 5 });

	EventClass decoded;
	ProtoWire::Bytes variable;
	REQUIRE(Replay::Event_From_Payload(EventClass::ADDPLAYER, payload, decoded, variable));
	CHECK(decoded.Data.Variable.Size == 5);
	CHECK(decoded.Data.Variable.Pointer == nullptr);
	CHECK(variable == ProtoWire::Bytes(data.begin(), data.end()));

	event.Data.Variable.Pointer = nullptr;
	CHECK(Replay::Event_Payload(event) == ProtoWire::Bytes{ 0, 0, 0, 0 });
}


TEST_CASE("a payload of the wrong length for its type is rejected")
{
	EventClass event;
	ProtoWire::Bytes variable;
	ProtoWire::Bytes const general(EventClass::EventLength[EventClass::GAMESPEED], 1);

	CHECK_FALSE(Replay::Event_From_Payload(EventClass::EMPTY, {}, event, variable));
	CHECK_FALSE(Replay::Event_From_Payload(EventClass::LAST_EVENT, {}, event, variable));
	CHECK_FALSE(Replay::Event_From_Payload(EventClass::GAMESPEED, ProtoWire::ByteSpan(general).first(general.size() - 1), event, variable));

	ProtoWire::Bytes longer = general;
	longer.push_back(0);
	CHECK_FALSE(Replay::Event_From_Payload(EventClass::GAMESPEED, longer, event, variable));

	CHECK_FALSE(Replay::Event_From_Payload(EventClass::ADDPLAYER, ProtoWire::Bytes{ 2, 0, 0 }, event, variable));
	CHECK_FALSE(Replay::Event_From_Payload(EventClass::ADDPLAYER, ProtoWire::Bytes{ 2, 0, 0, 0, 1 }, event, variable));
	CHECK_FALSE(Replay::Event_From_Payload(EventClass::ADDPLAYER, ProtoWire::Bytes{ 0, 0, 0, 0, 1 }, event, variable));
	CHECK(Replay::Event_From_Payload(EventClass::ADDPLAYER, ProtoWire::Bytes{ 0, 0, 0, 0 }, event, variable));
}
