/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "proto/message.h"

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <variant>
#include <vector>


namespace Launch
{
	using ProtoWire::Bytes;
	using ProtoWire::ByteSpan;
	using ProtoMessage::UnknownField;
	using ProtoMessage::UnknownFields;
	using ProtoMessage::LimitsType;
	using ProtoMessage::RuleError;
	using ProtoMessage::RuleBreak;
	using ProtoMessage::Encoded;

	constexpr std::uint32_t REQUEST_VERSION = 1;

	constexpr std::size_t REQUEST_MAX_SIZE = 1u << 20;

	// A test compares these enums with docs/launch/launch.proto.
	// A newer version can have more values. They are kept when a file is read, so expect them.
	enum class GameKind : std::int32_t {
		UNKNOWN = 0,
		CAMPAIGN = 1,
		SKIRMISH = 2,
		MULTIPLAYER = 3,
	};

	enum class ResultCode : std::int32_t {
		UNKNOWN = 0,
		OK = 1,
		REJECTED = 2,
		FAILED = 3,
		CRASHED = 4,
		UNREADABLE = 5,
		MAP_MISSING = 6,
		START_MISMATCH = 7,
		HASH_MISMATCH = 8,
		SEAL_MISMATCH = 9,
		ORDER_MISMATCH = 10,
	};

	enum class GameOutcome : std::int32_t {
		UNKNOWN = 0,
		WON = 1,
		LOST = 2,
		DRAW = 3,
		ABORTED = 4,
		DESYNC = 5,
		CONNECTION_LOST = 6,
		NOT_STARTED = 7,
	};

	enum class PictureShroud : std::int32_t {
		NONE = 0,
		PLAYER = 1,
	};

	enum class PictureArea : std::int32_t {
		LOCAL = 0,
		FULL = 1,
	};

	enum class NotRecorded : std::int32_t {
		NONE = 0,
		DISABLED = 1,
		RESUMED = 2,
		CHEATS = 3,
		TIME_LIMIT = 4,
		WRITE_FAILED = 5,
	};

	enum class ObjectCategory : std::int32_t {
		UNKNOWN = 0,
		BUILDING = 1,
		INFANTRY = 2,
		VEHICLE = 3,
		AIRCRAFT = 4,
	};

	enum class LeaveReason : std::int32_t {
		NONE = 0,
		RESIGNED = 1,
		DISCONNECTED = 2,
	};

	enum class CountKind : std::int32_t {
		UNKNOWN = 0,
		BUILT = 1,
		KILLED = 2,
		LOST = 3,
		CAPTURED = 4,
		REMAINING = 5,
	};

	enum class HouseRole : std::int32_t {
		UNKNOWN = 0,
		HUMAN = 1,
		COMPUTER = 2,
		OBSERVER = 3,
		NEUTRAL = 4,
	};

	enum class RequestFault : std::uint8_t {
		NONE,
		MALFORMED,
		VERSION,
		NO_VERB,	// Nothing to do, or something that this version doesn't know.
		TEXT,		// Not valid UTF-8.
	};

	namespace Message
	{
		struct Play;
		struct Load;
		struct Replay;
		struct Verify;
		struct Picture;
	}

	using Verb = std::variant<std::monostate, Message::Play, Message::Load, Message::Replay, Message::Verify, Message::Picture>;
}

namespace Launch::Message
{
	// The messages of docs/launch/launch.proto, which has a description of all fields.
	struct Player {
		std::uint32_t House = 0;
		std::string Name;
		bool Human = false;
		bool Observer = false;
		std::int32_t Country = 0;
		std::string CountryName;
		std::int32_t Color = 0;
		std::int32_t Start = 0;
		std::optional<std::int32_t> AILevel;
		std::vector<std::uint32_t> Allies;
		std::optional<std::int32_t> ResolvedCountry;
		std::optional<std::int32_t> ResolvedColor;
		std::optional<std::int32_t> ResolvedStart;
		UnknownFields Unknown;
	};

	struct Option {
		std::string Key;
		std::variant<std::monostate, std::int64_t, bool, std::string> Value;
		UnknownFields Unknown;
	};

	struct Game {
		GameKind Kind = GameKind::UNKNOWN;
		std::optional<std::uint32_t> Seed;
		std::vector<Player> Players;
		std::vector<Option> Options;
		bool Anonymous = false;
		std::vector<std::uint32_t> GlobalFlags;
		UnknownFields Unknown;
	};

	struct FileHash {
		std::string Path;
		std::string Hash;
		UnknownFields Unknown;
	};

	struct LoadScreen {
		std::string Image;
		std::optional<std::int32_t> X;
		std::optional<std::int32_t> Y;
		UnknownFields Unknown;
	};

	struct Session {
		std::optional<std::uint32_t> LocalPlayer;
		bool Host = false;
		std::uint32_t AutosaveInterval = 0;
		std::uint32_t NextCampaignAutosave = 0;
		std::uint32_t NextSkirmishAutosave = 0;
		bool SkipScoreScreen = false;
		bool WriteStatistics = false;
		std::uint32_t GameId = 0;
		std::string MapHash;
		std::string MapName;
		std::string GameMode;
		Launch::Message::LoadScreen LoadScreen;
		std::string DifficultyName;
		UnknownFields Unknown;
	};

	struct Peer {
		std::uint32_t Player = 0;
		std::string Address;
		std::int32_t Port = 0;
		UnknownFields Unknown;
	};

	struct Tunnel {
		std::string Address;
		std::uint32_t Port = 0;
		UnknownFields Unknown;
	};

	struct Network {
		std::int32_t Port = 0;
		std::vector<Peer> Peers;
		std::optional<Launch::Message::Tunnel> Tunnel;
		std::uint32_t Protocol = 0;
		std::uint32_t FrameSendRate = 0;
		std::uint32_t MaxAhead = 0;
		std::uint32_t ConnectTimeout = 0;
		std::uint32_t ReconnectTimeout = 0;
		UnknownFields Unknown;
	};

	struct Recording {
		std::optional<bool> Enabled;
		std::string FileOut;
		std::string Package;
		std::string PackageVersion;
		std::vector<FileHash> Files;
		std::optional<bool> EmbedMap;
		UnknownFields Unknown;
	};

	struct CheckpointCheck {
		std::uint32_t SaveFrame = 0;
		std::uint32_t RunFrames = 0;
		UnknownFields Unknown;
	};

	struct Fixture {
		bool Headless = false;
		std::optional<std::uint32_t> StopFrame;
		std::string ScriptPath;
		std::optional<Launch::Message::CheckpointCheck> CheckpointCheck;
		UnknownFields Unknown;
	};

	struct Play {
		Launch::Message::Game Game;
		std::string MapPath;
		Launch::Message::Session Session;
		std::optional<Launch::Message::Network> Network;
		Launch::Message::Recording Recording;
		std::optional<Launch::Message::Fixture> Fixture;
		UnknownFields Unknown;
	};

	struct Load {
		std::string Save;
		Launch::Message::Session Session;
		std::optional<Launch::Message::Network> Network;
		std::vector<Player> Players;
		std::optional<std::int32_t> GameSpeed;
		bool Anonymous = false;
		UnknownFields Unknown;
	};

	struct Replay {
		std::string File;
		std::optional<std::uint32_t> WatchPlayer;
		bool FreeView = false;
		std::uint32_t StartFrame = 0;
		std::string MapPath;
		Launch::Message::LoadScreen LoadScreen;
		UnknownFields Unknown;
	};

	struct Verify {
		std::string File;
		std::string OutPath;
		std::string MapPath;
		UnknownFields Unknown;
	};

	struct Picture {
		std::string MapPath;
		std::string OutPath;
		std::optional<Launch::Message::Game> Game;
		std::optional<std::uint32_t> ViewPlayer;
		PictureShroud Shroud = PictureShroud::NONE;
		PictureArea Area = PictureArea::LOCAL;
		std::uint32_t Frames = 0;
		UnknownFields Unknown;
	};

	struct Request {
		std::uint32_t Version = 0;
		Launch::Verb Verb;
		std::string ResultPath;
		std::string Channel;
		std::string RequestId;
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

	struct ScoreLine {
		std::int64_t Score = 0;
		std::uint32_t Kills = 0;
		std::uint32_t Losses = 0;
		std::uint32_t Economy = 0;
		UnknownFields Unknown;
	};

	struct HouseStatistics {
		std::uint32_t House = 0;
		std::string Name;
		std::string CountryName;
		std::int32_t Color = 0;
		std::int32_t Start = 0;
		std::vector<std::uint32_t> Allies;
		GameOutcome Outcome = GameOutcome::UNKNOWN;
		LeaveReason Leave = LeaveReason::NONE;
		HouseSample Final;
		std::vector<TypeCount> Counts;
		std::vector<HouseKills> Kills;
		std::vector<CrateCount> Crates;
		HouseRole Role = HouseRole::UNKNOWN;
		std::optional<Launch::Message::ScoreLine> ScoreLine;
		UnknownFields Unknown;
	};

	struct Statistics {
		std::vector<ObjectType> Types;
		std::vector<HouseStatistics> Houses;
		UnknownFields Unknown;
	};

	struct ScenarioResult {
		std::string MapPath;
		GameOutcome Outcome = GameOutcome::UNKNOWN;
		bool Completed = false;
		std::optional<std::uint32_t> LastFrame;
		std::string ReplayPath;
		Launch::NotRecorded NotRecorded = Launch::NotRecorded::NONE;
		std::optional<std::uint32_t> House;
		std::optional<std::uint64_t> ElapsedMicros;
		Launch::Message::Statistics Statistics;
		UnknownFields Unknown;
	};

	struct Result {
		std::string RequestId;
		ResultCode Code = ResultCode::UNKNOWN;
		std::string Message;
		std::vector<ScenarioResult> Scenarios;
		std::string StatisticsPath;
		bool DifferentBuild = false;
		bool Unverified = false;
		std::optional<std::uint32_t> MismatchFrame;
		std::string OutputPath;
		std::string CrashPath;
		UnknownFields Unknown;
	};

	void Encode(Game const & message, Bytes & out);
	void Encode(Player const & message, Bytes & out);
	void Encode(Option const & message, Bytes & out);
	void Encode(FileHash const & message, Bytes & out);
	void Encode(Request const & message, Bytes & out);
	void Encode(Result const & message, Bytes & out);
	void Encode(Play const & message, Bytes & out);
	void Encode(Load const & message, Bytes & out);
	void Encode(Replay const & message, Bytes & out);
	void Encode(Verify const & message, Bytes & out);
	void Encode(Picture const & message, Bytes & out);
	void Encode(Session const & message, Bytes & out);
	void Encode(LoadScreen const & message, Bytes & out);
	void Encode(Network const & message, Bytes & out);
	void Encode(Peer const & message, Bytes & out);
	void Encode(Tunnel const & message, Bytes & out);
	void Encode(Recording const & message, Bytes & out);
	void Encode(Fixture const & message, Bytes & out);
	void Encode(CheckpointCheck const & message, Bytes & out);
	void Encode(ScenarioResult const & message, Bytes & out);
	void Encode(HouseSample const & message, Bytes & out);
	void Encode(ObjectType const & message, Bytes & out);
	void Encode(TypeCount const & message, Bytes & out);
	void Encode(CrateCount const & message, Bytes & out);
	void Encode(HouseKills const & message, Bytes & out);
	void Encode(ScoreLine const & message, Bytes & out);
	void Encode(HouseStatistics const & message, Bytes & out);
	void Encode(Statistics const & message, Bytes & out);

	RequestFault Decode_Request(ByteSpan data, Request & request);
	bool Decode(ByteSpan data, Game & message);
	bool Decode(ByteSpan data, Player & message);
	bool Decode(ByteSpan data, Option & message);
	bool Decode(ByteSpan data, FileHash & message);
	bool Decode(ByteSpan data, Result & message);
	bool Decode(ByteSpan data, HouseSample & message);
	bool Decode(ByteSpan data, ObjectType & message);
	bool Decode(ByteSpan data, TypeCount & message);
	bool Decode(ByteSpan data, CrateCount & message);
	bool Decode(ByteSpan data, HouseKills & message);
	bool Decode(ByteSpan data, ScoreLine & message);
	bool Decode(ByteSpan data, HouseStatistics & message);
	bool Decode(ByteSpan data, Statistics & message);
	bool Decode(ByteSpan data, Game & message, LimitsType const & limits, RuleBreak & broken);
	bool Decode(ByteSpan data, Statistics & message, LimitsType const & limits, RuleBreak & broken);

	RuleBreak Check_Limits(Game const & message, LimitsType const & limits);
	RuleBreak Check_Limits(Statistics const & message, LimitsType const & limits);
	RuleBreak Check_Order(Game const & message);
	RuleBreak Check_Order(Statistics const & message);

	bool Read_Message(ByteSpan data, Game & message, ProtoMessage::DecodeContext * context);
	bool Read_Message(ByteSpan data, Player & message, ProtoMessage::DecodeContext * context);
	bool Read_Message(ByteSpan data, Option & message, ProtoMessage::DecodeContext * context);
	bool Read_Message(ByteSpan data, FileHash & message, ProtoMessage::DecodeContext * context);
	bool Read_Message(ByteSpan data, HouseSample & message, ProtoMessage::DecodeContext * context);
}

namespace Launch
{
	using Message::Encode;
	using Message::Decode;
	using Message::Decode_Request;
	using Message::Check_Limits;
	using Message::Check_Order;
}
