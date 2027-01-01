/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "launch/launchmessages.h"
#include "proto/wire.h"

#include "replay/replay.hh"

#include <cstdint>
#include <optional>
#include <set>
#include <string>
#include <variant>
#include <vector>

// The messages of docs/replay/replay.proto, which has a description of all fields.

namespace Replay
{
	using ProtoWire::Bytes;
	using ProtoWire::ByteSpan;
	using ProtoWire::WireType;
	using ProtoWire::MAX_FIELD_NUMBER;
	using ProtoWire::MAX_VARINT_SIZE;
	using ProtoWire::Zigzag32;
	using ProtoWire::Zigzag64;
	using ProtoWire::Unzigzag32;
	using ProtoWire::Unzigzag64;
	using ProtoWire::Varint_Size;
	using ProtoWire::Put_Varint;
	using ProtoWire::Put_Fixed32;
	using ProtoWire::Put_Fixed64;
	using ProtoWire::WireWriter;
	using ProtoWire::WireError;
	using ProtoWire::WireField;
	using ProtoWire::WireReader;
	using ProtoWire::Read_Varint;
	using ProtoWire::Read_Repeated_Uint32;

	using ProtoMessage::UnknownField;
	using ProtoMessage::UnknownFields;
	using ProtoMessage::RuleError;
	using ProtoMessage::RuleBreak;
	using ProtoMessage::Encoded;
}

// The functions have to be in the namespace of the messages, or templates can't find them.
namespace Replay::Message
{
	struct PlayerColor {
		std::uint32_t Number = 0;
		std::uint32_t Rgb = 0;
		UnknownFields Unknown;
	};

	struct IncomeKind {
		std::uint32_t Number = 0;
		std::string Id;
		UnknownFields Unknown;
	};

	// The build of the game, and the rules, art and AI files.
	struct BuildIdentity {
		std::optional<std::uint32_t> Version;	// Of the simulation and the save layout.
		std::optional<std::uint32_t> Rules;
		std::optional<std::uint32_t> Art;
		std::optional<std::uint32_t> AI;

		bool operator == (BuildIdentity const &) const = default;
	};

	struct RecordingInfo {
		std::string Engine;
		std::string EngineVersion;
		std::uint32_t DataVersion = 0;
		std::string Package;
		std::string PackageVersion;
		std::vector<Launch::Message::FileHash> Files;
		std::uint64_t RecordedAt = 0;
		std::optional<std::uint32_t> Recorder;
		std::string MapName;
		std::string MapPath;
		Bytes MapSha256;
		std::string GameMode;
		std::uint32_t SealVersion = 0;
		std::vector<PlayerColor> Colors;
		std::vector<IncomeKind> IncomeKinds;
		BuildIdentity Build;	// Only valid if Engine is ENGINE_NAME.
		UnknownFields Unknown;
	};

	struct Event {
		std::uint32_t Type = 0;
		std::uint32_t House = 0;
		std::int32_t Due = 0;
		Bytes Payload;
		bool Local = false;
		EventRole Role = EventRole::NONE;
		std::optional<Bytes> SealedPayload;
		bool Rejected = false;	// Only valid in a replay of OpenTS.
		UnknownFields Unknown;
	};

	// The INIT section of OpenTS: the state of the game before the logic of the first frame.
	struct StartState {
		std::optional<std::uint32_t> Hash;	// From StateHash::Take_Start.
		std::uint32_t RandomIndex1 = 0;
		std::uint32_t RandomIndex2 = 0;
		std::vector<std::uint32_t> RandomTable;
		std::uint32_t UniqueId = 0;	// The ID of the next object.
		std::uint32_t HouseCount = 0;
		UnknownFields Unknown;
	};

	struct Point {
		std::int32_t X = 0;
		std::int32_t Y = 0;
		UnknownFields Unknown;
	};

	struct Selection {
		std::vector<std::uint32_t> Ids;
		UnknownFields Unknown;
	};

	struct ViewState {
		std::optional<Replay::Message::Point> Camera;
		std::optional<Replay::Message::Selection> Selection;
		UnknownFields Unknown;
	};

	struct PlayerMessage {
		std::uint32_t House = 0;
		std::string Sender;
		std::string Text;
		std::int32_t Color = 0;
		MessageScope Scope = MessageScope::UNKNOWN;
		std::vector<std::uint32_t> Recipients;
		Bytes Salt;
		UnknownFields Unknown;
	};

	struct HouseSample {
		std::uint32_t House = 0;
		std::optional<std::int64_t> Credits;
		std::optional<std::int64_t> StoredValue;
		std::optional<std::int64_t> Spent;
		std::optional<std::int64_t> Earned;
		std::optional<std::int32_t> PowerOutput;
		std::optional<std::int32_t> PowerDrain;
		std::optional<std::uint32_t> Vehicles;
		std::optional<std::uint32_t> Infantry;
		std::optional<std::uint32_t> Aircraft;
		std::optional<std::uint32_t> Buildings;
		std::optional<std::int64_t> ArmyValue;
		std::optional<std::int64_t> BuildingValue;
		std::optional<std::uint32_t> UnitsKilled;
		std::optional<std::uint32_t> BuildingsKilled;
		std::optional<std::uint32_t> UnitsLost;
		std::optional<std::uint32_t> BuildingsLost;
		std::optional<std::uint32_t> UnitsBuilt;
		std::optional<std::uint32_t> BuildingsBuilt;
		std::optional<std::int64_t> Score;
		bool Defeated = false;
		UnknownFields Unknown;
	};

	struct Income {
		std::uint32_t House = 0;
		std::uint32_t Kind = 0;
		std::int64_t Amount = 0;
		UnknownFields Unknown;
	};

	struct Seal {
		std::uint32_t Through = 0;
		Bytes Hash;
		UnknownFields Unknown;
	};

	struct Frame {
		std::uint32_t Skipped = 0;
		std::optional<std::uint32_t> Hash;
		std::vector<Event> Events;
		ViewState View;
		std::vector<PlayerMessage> Messages;
		std::optional<std::uint32_t> FrameMicros;
		std::vector<HouseSample> Samples;
		std::vector<Replay::Message::Income> Income;
		std::vector<Seal> Seals;
		std::vector<std::uint32_t> Defeated;
		UnknownFields Unknown;
	};

	struct Checkpoint {
		std::uint32_t Frame = 0;
		std::uint32_t Crc32 = 0;
		Bytes State;
		UnknownFields Unknown;
	};

	struct ObjectType {
		ObjectCategory Category = ObjectCategory::UNKNOWN;
		std::uint32_t Index = 0;
		std::string Id;
		std::string Name;
		std::int32_t Cost = 0;
		std::string Icon;
		bool Naval = false;
		bool Unscored = false;
		bool Insignificant = false;
		UnknownFields Unknown;
	};

	struct TypeCount {
		CountKind Kind = CountKind::UNKNOWN;
		ObjectCategory Category = ObjectCategory::UNKNOWN;
		std::uint32_t Index = 0;
		std::uint32_t Count = 0;
		UnknownFields Unknown;
	};

	struct CrateCount {
		std::string Id;
		std::uint32_t Count = 0;
		UnknownFields Unknown;
	};

	struct HouseKills {
		std::uint32_t House = 0;
		std::uint32_t Units = 0;
		std::uint32_t Buildings = 0;
		UnknownFields Unknown;
	};

	struct HouseStatistics {
		std::uint32_t House = 0;
		std::string Name;
		std::string CountryName;
		std::int32_t Color = 0;
		std::int32_t Start = 0;
		std::vector<std::uint32_t> Allies;
		Replay::Outcome Outcome = Replay::Outcome::UNKNOWN;
		LeaveReason Leave = LeaveReason::NONE;
		HouseSample Final;
		std::vector<TypeCount> Counts;
		std::vector<HouseKills> Kills;
		std::vector<CrateCount> Crates;
		UnknownFields Unknown;
	};

	struct Statistics {
		std::vector<ObjectType> Types;
		std::vector<HouseStatistics> Houses;
		UnknownFields Unknown;
	};

	struct RecordingSummary {
		std::optional<std::uint32_t> LastFrame;
		std::uint64_t EndedAt = 0;
		std::optional<std::uint32_t> DesyncFrame;
		bool Completed = false;
		std::vector<Seal> Seals;
		std::optional<std::uint64_t> ElapsedMicros;
		std::optional<std::uint64_t> GameMicros;
		UnknownFields Unknown;
	};

	// Adds the encoded message to out.
	void Encode(RecordingInfo const & message, Bytes & out);
	void Encode(Frame const & message, Bytes & out);
	void Encode(Checkpoint const & message, Bytes & out);
	void Encode(Statistics const & message, Bytes & out);
	void Encode(RecordingSummary const & message, Bytes & out);
	void Encode(PlayerColor const & message, Bytes & out);
	void Encode(IncomeKind const & message, Bytes & out);
	void Encode(Event const & message, Bytes & out);
	void Encode(StartState const & message, Bytes & out);
	void Encode(ViewState const & message, Bytes & out);
	void Encode(Point const & message, Bytes & out);
	void Encode(Selection const & message, Bytes & out);
	void Encode(PlayerMessage const & message, Bytes & out);
	void Encode(HouseSample const & message, Bytes & out);
	void Encode(Income const & message, Bytes & out);
	void Encode(Seal const & message, Bytes & out);
	void Encode(ObjectType const & message, Bytes & out);
	void Encode(HouseStatistics const & message, Bytes & out);
	void Encode(TypeCount const & message, Bytes & out);
	void Encode(CrateCount const & message, Bytes & out);
	void Encode(HouseKills const & message, Bytes & out);

	// If these return false, message can be incomplete.
	bool Decode(ByteSpan data, RecordingInfo & message);
	bool Decode(ByteSpan data, Frame & message);
	bool Decode(ByteSpan data, Checkpoint & message);
	bool Decode(ByteSpan data, Statistics & message);
	bool Decode(ByteSpan data, RecordingSummary & message);
	bool Decode(ByteSpan data, PlayerColor & message);
	bool Decode(ByteSpan data, IncomeKind & message);
	bool Decode(ByteSpan data, Event & message);
	bool Decode(ByteSpan data, StartState & message);
	bool Decode(ByteSpan data, ViewState & message);
	bool Decode(ByteSpan data, Point & message);
	bool Decode(ByteSpan data, Selection & message);
	bool Decode(ByteSpan data, PlayerMessage & message);
	bool Decode(ByteSpan data, HouseSample & message);
	bool Decode(ByteSpan data, Income & message);
	bool Decode(ByteSpan data, Seal & message);
	bool Decode(ByteSpan data, ObjectType & message);
	bool Decode(ByteSpan data, HouseStatistics & message);
	bool Decode(ByteSpan data, TypeCount & message);
	bool Decode(ByteSpan data, CrateCount & message);
	bool Decode(ByteSpan data, HouseKills & message);

	// These check the limits too. If one is exceeded, broken has its name.
	bool Decode(ByteSpan data, RecordingInfo & message, LimitsType const & limits, RuleBreak & broken);
	bool Decode(ByteSpan data, Frame & message, LimitsType const & limits, RuleBreak & broken);
	bool Decode(ByteSpan data, Statistics & message, LimitsType const & limits, RuleBreak & broken);
	bool Decode(ByteSpan data, RecordingSummary & message, LimitsType const & limits, RuleBreak & broken);

	// Returns the first limit that the message exceeds, or NONE.
	RuleBreak Check_Limits(RecordingInfo const & message, LimitsType const & limits);
	RuleBreak Check_Limits(Frame const & message, LimitsType const & limits);
	RuleBreak Check_Limits(Statistics const & message, LimitsType const & limits);

	// Returns NOT_ASCENDING if a list isn't in the order that the format requires, or NONE.
	RuleBreak Check_Order(RecordingInfo const & message);
	RuleBreak Check_Order(Frame const & message);
	RuleBreak Check_Order(Statistics const & message);

	// Returns INVALID if two income kinds have the same number or ID or if an ID is empty, or NONE.
	RuleBreak Check_Income_Kinds(RecordingInfo const & message);
}

namespace Replay
{
	using Message::Encode;
	using Message::Decode;
	using Message::Check_Limits;
	using Message::Check_Order;
	using Message::Check_Income_Kinds;

	// The income kinds from the INFO section of a file.
	class IncomeKindSet
	{
		public:
			IncomeKindSet(void) = default;
			explicit IncomeKindSet(Message::RecordingInfo const & info);

			// Returns INVALID if the frame uses an income kind that isn't in the set, or NONE.
			RuleBreak Check(Message::Frame const & frame) const;

		private:
			std::set<std::uint32_t> Numbers;
	};

	// Only relative paths without ".." are allowed, so that a replay can't read files outside the
	// game folder.
	bool Is_Map_Path(std::string const & path);
}
