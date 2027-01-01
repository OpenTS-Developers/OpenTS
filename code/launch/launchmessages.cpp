/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "launch/launchmessages.h"

#include "proto/messagecodec.h"
#include "utf8.h"

#include "launch/launchfields.hh"

#include <string_view>
#include <utility>


namespace Launch::Message
{
using ProtoMessage::DecodeContext;
using ProtoMessage::Emitter;
using ProtoMessage::Fields;
using ProtoMessage::Limit;
using ProtoMessage::Widen;
using ProtoMessage::Fits;
using ProtoMessage::Allies_In_Order;
using ProtoMessage::Ascending;
using ProtoWire::WireType;
using ProtoWire::WireError;
using ProtoWire::WireField;
using ProtoWire::WireReader;

namespace L = Field;

bool Read_Message(ByteSpan data, LoadScreen & message, DecodeContext * context);
bool Read_Message(ByteSpan data, Session & message, DecodeContext * context);
bool Read_Message(ByteSpan data, Peer & message, DecodeContext * context);
bool Read_Message(ByteSpan data, Tunnel & message, DecodeContext * context);
bool Read_Message(ByteSpan data, Network & message, DecodeContext * context);
bool Read_Message(ByteSpan data, Recording & message, DecodeContext * context);
bool Read_Message(ByteSpan data, CheckpointCheck & message, DecodeContext * context);
bool Read_Message(ByteSpan data, Fixture & message, DecodeContext * context);
bool Read_Message(ByteSpan data, Play & message, DecodeContext * context);
bool Read_Message(ByteSpan data, Load & message, DecodeContext * context);
bool Read_Message(ByteSpan data, Replay & message, DecodeContext * context);
bool Read_Message(ByteSpan data, Verify & message, DecodeContext * context);
bool Read_Message(ByteSpan data, Picture & message, DecodeContext * context);
bool Read_Message(ByteSpan data, Request & message, DecodeContext * context);
bool Read_Message(ByteSpan data, ObjectType & message, DecodeContext * context);
bool Read_Message(ByteSpan data, TypeCount & message, DecodeContext * context);
bool Read_Message(ByteSpan data, CrateCount & message, DecodeContext * context);
bool Read_Message(ByteSpan data, HouseKills & message, DecodeContext * context);
bool Read_Message(ByteSpan data, ScoreLine & message, DecodeContext * context);
bool Read_Message(ByteSpan data, HouseStatistics & message, DecodeContext * context);
bool Read_Message(ByteSpan data, Statistics & message, DecodeContext * context);
bool Read_Message(ByteSpan data, ScenarioResult & message, DecodeContext * context);
bool Read_Message(ByteSpan data, Result & message, DecodeContext * context);


namespace
{
// If all values of the child are 0 or empty, nothing is written.
template<typename T>
void Optional_Plain_Message(Emitter & emit, std::uint32_t field, std::optional<T> const & child)
{
	if (child) {
		emit.Message(field, *child);
	}
}


void Optional_Bool(Emitter & emit, std::uint32_t field, std::optional<bool> value)
{
	if (value) {
		emit.Present_Bool(field, *value);
	}
}


template<typename T>
void Verb_Message(Fields & fields, Verb & verb)
{
	T child;
	if (fields.Message(child)) {
		verb = std::move(child);
	}
}


void Salvage_Text(WireField const & field, std::string & text)
{
	if (field.Type != WireType::LENGTH) {
		return;
	}
	std::string_view const value(reinterpret_cast<char const *>(field.Body.data()), field.Body.size());
	if (UTF8::Is_Valid(value)) {
		text.assign(value);
	}
}

}


void Encode(LoadScreen const & message, Bytes & out)
{
	Emitter emit(out, message.Unknown);
	emit.String(L::LoadScreen::IMAGE, message.Image);
	emit.Optional_Sint32(L::LoadScreen::X, message.X);
	emit.Optional_Sint32(L::LoadScreen::Y, message.Y);
}


void Encode(Session const & message, Bytes & out)
{
	namespace S = L::Session;
	Emitter emit(out, message.Unknown);
	emit.Optional_Uint(S::LOCAL_PLAYER, Widen(message.LocalPlayer));
	emit.Bool(S::HOST, message.Host);
	emit.Uint(S::AUTOSAVE_INTERVAL, message.AutosaveInterval);
	emit.Uint(S::NEXT_CAMPAIGN_AUTOSAVE, message.NextCampaignAutosave);
	emit.Uint(S::NEXT_SKIRMISH_AUTOSAVE, message.NextSkirmishAutosave);
	emit.Bool(S::SKIP_SCORE_SCREEN, message.SkipScoreScreen);
	emit.Bool(S::WRITE_STATISTICS, message.WriteStatistics);
	emit.Uint(S::GAME_ID, message.GameId);
	emit.String(S::MAP_HASH, message.MapHash);
	emit.String(S::MAP_NAME, message.MapName);
	emit.String(S::GAME_MODE, message.GameMode);
	emit.Message(S::LOAD_SCREEN, message.LoadScreen);
	emit.String(S::DIFFICULTY_NAME, message.DifficultyName);
}


void Encode(Peer const & message, Bytes & out)
{
	Emitter emit(out, message.Unknown);
	emit.Uint(L::Peer::PLAYER, message.Player);
	emit.String(L::Peer::ADDRESS, message.Address);
	emit.Sint32(L::Peer::PORT, message.Port);
}


void Encode(Tunnel const & message, Bytes & out)
{
	Emitter emit(out, message.Unknown);
	emit.String(L::Tunnel::ADDRESS, message.Address);
	emit.Uint(L::Tunnel::PORT, message.Port);
}


void Encode(Network const & message, Bytes & out)
{
	namespace N = L::Network;
	Emitter emit(out, message.Unknown);
	emit.Sint32(N::PORT, message.Port);
	emit.Repeated(N::PEERS, message.Peers);
	Optional_Plain_Message(emit, N::TUNNEL, message.Tunnel);
	emit.Uint(N::PROTOCOL, message.Protocol);
	emit.Uint(N::FRAME_SEND_RATE, message.FrameSendRate);
	emit.Uint(N::MAX_AHEAD, message.MaxAhead);
	emit.Uint(N::CONNECT_TIMEOUT, message.ConnectTimeout);
	emit.Uint(N::RECONNECT_TIMEOUT, message.ReconnectTimeout);
}


void Encode(Recording const & message, Bytes & out)
{
	namespace R = L::Recording;
	Emitter emit(out, message.Unknown);
	Optional_Bool(emit, R::ENABLED, message.Enabled);
	emit.String(R::FILE_OUT, message.FileOut);
	emit.String(R::PACKAGE, message.Package);
	emit.String(R::PACKAGE_VERSION, message.PackageVersion);
	emit.Repeated(R::FILES, message.Files);
	Optional_Bool(emit, R::EMBED_MAP, message.EmbedMap);
}


void Encode(CheckpointCheck const & message, Bytes & out)
{
	Emitter emit(out, message.Unknown);
	emit.Uint(L::CheckpointCheck::SAVE_FRAME, message.SaveFrame);
	emit.Uint(L::CheckpointCheck::RUN_FRAMES, message.RunFrames);
}


void Encode(Fixture const & message, Bytes & out)
{
	Emitter emit(out, message.Unknown);
	emit.Bool(L::Fixture::HEADLESS, message.Headless);
	emit.Optional_Uint(L::Fixture::STOP_FRAME, Widen(message.StopFrame));
	emit.String(L::Fixture::SCRIPT_PATH, message.ScriptPath);
	Optional_Plain_Message(emit, L::Fixture::CHECKPOINT_CHECK, message.CheckpointCheck);
}


void Encode(Play const & message, Bytes & out)
{
	namespace P = L::Play;
	Emitter emit(out, message.Unknown);
	emit.Message(P::GAME, message.Game);
	emit.String(P::MAP_PATH, message.MapPath);
	emit.Message(P::SESSION, message.Session);
	Optional_Plain_Message(emit, P::NETWORK, message.Network);
	emit.Message(P::RECORDING, message.Recording);
	Optional_Plain_Message(emit, P::FIXTURE, message.Fixture);
}


void Encode(Load const & message, Bytes & out)
{
	namespace O = L::Load;
	Emitter emit(out, message.Unknown);
	emit.String(O::SAVE, message.Save);
	emit.Message(O::SESSION, message.Session);
	Optional_Plain_Message(emit, O::NETWORK, message.Network);
	emit.Repeated(O::PLAYERS, message.Players);
	emit.Optional_Sint32(O::GAME_SPEED, message.GameSpeed);
	emit.Bool(O::ANONYMOUS, message.Anonymous);
}


void Encode(Replay const & message, Bytes & out)
{
	namespace R = L::Replay;
	Emitter emit(out, message.Unknown);
	emit.String(R::FILE, message.File);
	emit.Optional_Uint(R::WATCH_PLAYER, Widen(message.WatchPlayer));
	emit.Bool(R::FREE_VIEW, message.FreeView);
	emit.Uint(R::START_FRAME, message.StartFrame);
	emit.String(R::MAP_PATH, message.MapPath);
	emit.Message(R::LOAD_SCREEN, message.LoadScreen);
}


void Encode(Verify const & message, Bytes & out)
{
	Emitter emit(out, message.Unknown);
	emit.String(L::Verify::FILE, message.File);
	emit.String(L::Verify::OUT_PATH, message.OutPath);
	emit.String(L::Verify::MAP_PATH, message.MapPath);
}


void Encode(Picture const & message, Bytes & out)
{
	namespace C = L::Picture;
	Emitter emit(out, message.Unknown);
	emit.String(C::MAP_PATH, message.MapPath);
	emit.String(C::OUT_PATH, message.OutPath);
	emit.Present_Message(C::GAME, message.Game);
	emit.Optional_Uint(C::VIEW_PLAYER, Widen(message.ViewPlayer));
	emit.Int32(C::SHROUD, std::int32_t(message.Shroud));
	emit.Int32(C::AREA, std::int32_t(message.Area));
	emit.Uint(C::FRAMES, message.Frames);
}


void Encode(Request const & message, Bytes & out)
{
	namespace Q = L::Request;
	Emitter emit(out, message.Unknown);
	emit.Uint(Q::VERSION, message.Version);
	if (auto play = std::get_if<Play>(&message.Verb)) {
		emit.Present_Message(Q::PLAY, Encoded(*play));
	} else if (auto load = std::get_if<Load>(&message.Verb)) {
		emit.Present_Message(Q::LOAD, Encoded(*load));
	} else if (auto replay = std::get_if<Replay>(&message.Verb)) {
		emit.Present_Message(Q::REPLAY, Encoded(*replay));
	} else if (auto verify = std::get_if<Verify>(&message.Verb)) {
		emit.Present_Message(Q::VERIFY, Encoded(*verify));
	} else if (auto picture = std::get_if<Picture>(&message.Verb)) {
		emit.Present_Message(Q::PICTURE, Encoded(*picture));
	}
	emit.String(Q::RESULT_PATH, message.ResultPath);
	emit.String(Q::CHANNEL, message.Channel);
	emit.String(Q::REQUEST_ID, message.RequestId);
}


void Encode(HouseSample const & message, Bytes & out)
{
	namespace S = L::HouseSample;
	Emitter emit(out, message.Unknown);
	emit.Uint(S::HOUSE, message.House);
	emit.Optional_Sint64(S::CREDITS, message.Credits);
	emit.Optional_Sint64(S::STORED_VALUE, message.StoredValue);
	emit.Optional_Sint64(S::SPENT, message.Spent);
	emit.Optional_Sint64(S::EARNED, message.Earned);
	emit.Optional_Sint32(S::POWER_OUTPUT, message.PowerOutput);
	emit.Optional_Sint32(S::POWER_DRAIN, message.PowerDrain);
	emit.Optional_Uint(S::VEHICLES, Widen(message.Vehicles));
	emit.Optional_Uint(S::INFANTRY, Widen(message.Infantry));
	emit.Optional_Uint(S::AIRCRAFT, Widen(message.Aircraft));
	emit.Optional_Uint(S::BUILDINGS, Widen(message.Buildings));
	emit.Optional_Sint64(S::ARMY_VALUE, message.ArmyValue);
	emit.Optional_Sint64(S::BUILDING_VALUE, message.BuildingValue);
	emit.Optional_Uint(S::UNITS_KILLED, Widen(message.UnitsKilled));
	emit.Optional_Uint(S::BUILDINGS_KILLED, Widen(message.BuildingsKilled));
	emit.Optional_Uint(S::UNITS_LOST, Widen(message.UnitsLost));
	emit.Optional_Uint(S::BUILDINGS_LOST, Widen(message.BuildingsLost));
	emit.Optional_Uint(S::UNITS_BUILT, Widen(message.UnitsBuilt));
	emit.Optional_Uint(S::BUILDINGS_BUILT, Widen(message.BuildingsBuilt));
	emit.Optional_Sint64(S::SCORE, message.Score);
	emit.Bool(S::DEFEATED, message.Defeated);
}


void Encode(ObjectType const & message, Bytes & out)
{
	Emitter emit(out, message.Unknown);
	emit.Int32(L::ObjectType::CATEGORY, std::int32_t(message.Category));
	emit.Uint(L::ObjectType::INDEX, message.Index);
	emit.String(L::ObjectType::ID, message.Id);
	emit.String(L::ObjectType::NAME, message.Name);
	emit.Sint32(L::ObjectType::COST, message.Cost);
	emit.String(L::ObjectType::ICON, message.Icon);
	emit.Bool(L::ObjectType::NAVAL, message.Naval);
	emit.Bool(L::ObjectType::UNSCORED, message.Unscored);
	emit.Bool(L::ObjectType::INSIGNIFICANT, message.Insignificant);
}


void Encode(TypeCount const & message, Bytes & out)
{
	Emitter emit(out, message.Unknown);
	emit.Int32(L::TypeCount::KIND, std::int32_t(message.Kind));
	emit.Int32(L::TypeCount::CATEGORY, std::int32_t(message.Category));
	emit.Uint(L::TypeCount::INDEX, message.Index);
	emit.Uint(L::TypeCount::COUNT, message.Count);
}


void Encode(CrateCount const & message, Bytes & out)
{
	Emitter emit(out, message.Unknown);
	emit.String(L::CrateCount::ID, message.Id);
	emit.Uint(L::CrateCount::COUNT, message.Count);
}


void Encode(HouseKills const & message, Bytes & out)
{
	Emitter emit(out, message.Unknown);
	emit.Uint(L::HouseKills::HOUSE, message.House);
	emit.Uint(L::HouseKills::UNITS, message.Units);
	emit.Uint(L::HouseKills::BUILDINGS, message.Buildings);
}


void Encode(ScoreLine const & message, Bytes & out)
{
	Emitter emit(out, message.Unknown);
	emit.Sint64(L::ScoreLine::SCORE, message.Score);
	emit.Uint(L::ScoreLine::KILLS, message.Kills);
	emit.Uint(L::ScoreLine::LOSSES, message.Losses);
	emit.Uint(L::ScoreLine::ECONOMY, message.Economy);
}


void Encode(HouseStatistics const & message, Bytes & out)
{
	namespace H = L::HouseStatistics;
	Emitter emit(out, message.Unknown);
	emit.Uint(H::HOUSE, message.House);
	emit.String(H::NAME, message.Name);
	emit.String(H::COUNTRY_NAME, message.CountryName);
	emit.Sint32(H::COLOR, message.Color);
	emit.Sint32(H::START, message.Start);
	emit.Packed_Uint32(H::ALLIES, message.Allies);
	emit.Int32(H::OUTCOME, std::int32_t(message.Outcome));
	emit.Int32(H::LEAVE, std::int32_t(message.Leave));
	emit.Message(H::FINAL, message.Final);
	emit.Repeated(H::COUNTS, message.Counts);
	emit.Repeated(H::KILLS, message.Kills);
	emit.Repeated(H::CRATES, message.Crates);
	emit.Int32(H::ROLE, std::int32_t(message.Role));
	emit.Present_Message(H::SCORE_LINE, message.ScoreLine);
}


void Encode(Statistics const & message, Bytes & out)
{
	Emitter emit(out, message.Unknown);
	emit.Repeated(L::Statistics::TYPES, message.Types);
	emit.Repeated(L::Statistics::HOUSES, message.Houses);
}


void Encode(ScenarioResult const & message, Bytes & out)
{
	namespace S = L::ScenarioResult;
	Emitter emit(out, message.Unknown);
	emit.String(S::MAP_PATH, message.MapPath);
	emit.Int32(S::OUTCOME, std::int32_t(message.Outcome));
	emit.Bool(S::COMPLETED, message.Completed);
	emit.Optional_Uint(S::LAST_FRAME, Widen(message.LastFrame));
	emit.String(S::REPLAY_PATH, message.ReplayPath);
	emit.Int32(S::NOT_RECORDED, std::int32_t(message.NotRecorded));
	emit.Optional_Uint(S::HOUSE, Widen(message.House));
	emit.Optional_Uint(S::ELAPSED_MICROS, message.ElapsedMicros);
	emit.Message(S::STATISTICS, message.Statistics);
}


void Encode(Result const & message, Bytes & out)
{
	namespace R = L::Result;
	Emitter emit(out, message.Unknown);
	emit.String(R::REQUEST_ID, message.RequestId);
	emit.Int32(R::CODE, std::int32_t(message.Code));
	emit.String(R::MESSAGE, message.Message);
	emit.Repeated(R::SCENARIOS, message.Scenarios);
	emit.String(R::STATISTICS_PATH, message.StatisticsPath);
	emit.Bool(R::DIFFERENT_BUILD, message.DifferentBuild);
	emit.Bool(R::UNVERIFIED, message.Unverified);
	emit.Optional_Uint(R::MISMATCH_FRAME, Widen(message.MismatchFrame));
	emit.String(R::OUTPUT_PATH, message.OutputPath);
	emit.String(R::CRASH_PATH, message.CrashPath);
}


bool Read_Message(ByteSpan data, LoadScreen & message, DecodeContext * context)
{
	message = LoadScreen();
	Fields fields("LoadScreen", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case L::LoadScreen::IMAGE: fields.Text(message.Image); break;
			case L::LoadScreen::X: fields.Optional(message.X, &Fields::Sint32); break;
			case L::LoadScreen::Y: fields.Optional(message.Y, &Fields::Sint32); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, Session & message, DecodeContext * context)
{
	namespace S = L::Session;
	message = Session();
	Fields fields("Session", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case S::LOCAL_PLAYER: fields.Optional(message.LocalPlayer, &Fields::Uint32); break;
			case S::HOST: fields.Bool(message.Host); break;
			case S::AUTOSAVE_INTERVAL: fields.Uint32(message.AutosaveInterval); break;
			case S::NEXT_CAMPAIGN_AUTOSAVE: fields.Uint32(message.NextCampaignAutosave); break;
			case S::NEXT_SKIRMISH_AUTOSAVE: fields.Uint32(message.NextSkirmishAutosave); break;
			case S::SKIP_SCORE_SCREEN: fields.Bool(message.SkipScoreScreen); break;
			case S::WRITE_STATISTICS: fields.Bool(message.WriteStatistics); break;
			case S::GAME_ID: fields.Uint32(message.GameId); break;
			case S::MAP_HASH: fields.Text(message.MapHash); break;
			case S::MAP_NAME: fields.Text(message.MapName); break;
			case S::GAME_MODE: fields.Text(message.GameMode); break;
			case S::LOAD_SCREEN: fields.Message(message.LoadScreen); break;
			case S::DIFFICULTY_NAME: fields.Text(message.DifficultyName); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, Peer & message, DecodeContext * context)
{
	message = Peer();
	Fields fields("Peer", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case L::Peer::PLAYER: fields.Uint32(message.Player); break;
			case L::Peer::ADDRESS: fields.Text(message.Address); break;
			case L::Peer::PORT: fields.Sint32(message.Port); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, Tunnel & message, DecodeContext * context)
{
	message = Tunnel();
	Fields fields("Tunnel", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case L::Tunnel::ADDRESS: fields.Text(message.Address); break;
			case L::Tunnel::PORT: fields.Uint32(message.Port); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, Network & message, DecodeContext * context)
{
	namespace N = L::Network;
	message = Network();
	Fields fields("Network", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case N::PORT: fields.Sint32(message.Port); break;
			case N::PEERS: fields.Repeated(message.Peers, Limit(context, &LimitsType::Players)); break;
			case N::TUNNEL: fields.Optional_Message(message.Tunnel); break;
			case N::PROTOCOL: fields.Uint32(message.Protocol); break;
			case N::FRAME_SEND_RATE: fields.Uint32(message.FrameSendRate); break;
			case N::MAX_AHEAD: fields.Uint32(message.MaxAhead); break;
			case N::CONNECT_TIMEOUT: fields.Uint32(message.ConnectTimeout); break;
			case N::RECONNECT_TIMEOUT: fields.Uint32(message.ReconnectTimeout); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, Recording & message, DecodeContext * context)
{
	namespace R = L::Recording;
	message = Recording();
	Fields fields("Recording", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case R::ENABLED: fields.Optional(message.Enabled, &Fields::Bool); break;
			case R::FILE_OUT: fields.Text(message.FileOut); break;
			case R::PACKAGE: fields.Text(message.Package); break;
			case R::PACKAGE_VERSION: fields.Text(message.PackageVersion); break;
			case R::FILES: fields.Repeated(message.Files); break;
			case R::EMBED_MAP: fields.Optional(message.EmbedMap, &Fields::Bool); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, CheckpointCheck & message, DecodeContext * context)
{
	message = CheckpointCheck();
	Fields fields("CheckpointCheck", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case L::CheckpointCheck::SAVE_FRAME: fields.Uint32(message.SaveFrame); break;
			case L::CheckpointCheck::RUN_FRAMES: fields.Uint32(message.RunFrames); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, Fixture & message, DecodeContext * context)
{
	message = Fixture();
	Fields fields("Fixture", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case L::Fixture::HEADLESS: fields.Bool(message.Headless); break;
			case L::Fixture::STOP_FRAME: fields.Optional(message.StopFrame, &Fields::Uint32); break;
			case L::Fixture::SCRIPT_PATH: fields.Text(message.ScriptPath); break;
			case L::Fixture::CHECKPOINT_CHECK: fields.Optional_Message(message.CheckpointCheck); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, Play & message, DecodeContext * context)
{
	namespace P = L::Play;
	message = Play();
	Fields fields("Play", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case P::GAME: fields.Message(message.Game); break;
			case P::MAP_PATH: fields.Text(message.MapPath); break;
			case P::SESSION: fields.Message(message.Session); break;
			case P::NETWORK: fields.Optional_Message(message.Network); break;
			case P::RECORDING: fields.Message(message.Recording); break;
			case P::FIXTURE: fields.Optional_Message(message.Fixture); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, Load & message, DecodeContext * context)
{
	namespace O = L::Load;
	message = Load();
	Fields fields("Load", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case O::SAVE: fields.Text(message.Save); break;
			case O::SESSION: fields.Message(message.Session); break;
			case O::NETWORK: fields.Optional_Message(message.Network); break;
			case O::PLAYERS: fields.Repeated(message.Players, Limit(context, &LimitsType::Players)); break;
			case O::GAME_SPEED: fields.Optional(message.GameSpeed, &Fields::Sint32); break;
			case O::ANONYMOUS: fields.Bool(message.Anonymous); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, Replay & message, DecodeContext * context)
{
	namespace R = L::Replay;
	message = Replay();
	Fields fields("Replay", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case R::FILE: fields.Text(message.File); break;
			case R::WATCH_PLAYER: fields.Optional(message.WatchPlayer, &Fields::Uint32); break;
			case R::FREE_VIEW: fields.Bool(message.FreeView); break;
			case R::START_FRAME: fields.Uint32(message.StartFrame); break;
			case R::MAP_PATH: fields.Text(message.MapPath); break;
			case R::LOAD_SCREEN: fields.Message(message.LoadScreen); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, Verify & message, DecodeContext * context)
{
	message = Verify();
	Fields fields("Verify", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case L::Verify::FILE: fields.Text(message.File); break;
			case L::Verify::OUT_PATH: fields.Text(message.OutPath); break;
			case L::Verify::MAP_PATH: fields.Text(message.MapPath); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, Picture & message, DecodeContext * context)
{
	namespace C = L::Picture;
	message = Picture();
	Fields fields("Picture", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case C::MAP_PATH: fields.Text(message.MapPath); break;
			case C::OUT_PATH: fields.Text(message.OutPath); break;
			case C::GAME: fields.Optional_Message(message.Game); break;
			case C::VIEW_PLAYER: fields.Optional(message.ViewPlayer, &Fields::Uint32); break;
			case C::SHROUD: fields.Enum(message.Shroud); break;
			case C::AREA: fields.Enum(message.Area); break;
			case C::FRAMES: fields.Uint32(message.Frames); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, Request & message, DecodeContext * context)
{
	namespace Q = L::Request;
	message = Request();
	Fields fields("Request", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case Q::VERSION: fields.Uint32(message.Version); break;
			case Q::PLAY: Verb_Message<Play>(fields, message.Verb); break;
			case Q::LOAD: Verb_Message<Load>(fields, message.Verb); break;
			case Q::REPLAY: Verb_Message<Replay>(fields, message.Verb); break;
			case Q::VERIFY: Verb_Message<Verify>(fields, message.Verb); break;
			case Q::PICTURE: Verb_Message<Picture>(fields, message.Verb); break;
			case Q::RESULT_PATH: fields.Text(message.ResultPath); break;
			case Q::CHANNEL: fields.Text(message.Channel); break;
			case Q::REQUEST_ID: fields.Text(message.RequestId); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, HouseSample & message, DecodeContext * context)
{
	namespace S = L::HouseSample;
	message = HouseSample();
	Fields fields("HouseSample", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case S::HOUSE: fields.Uint32(message.House); break;
			case S::CREDITS: fields.Optional(message.Credits, &Fields::Sint64); break;
			case S::STORED_VALUE: fields.Optional(message.StoredValue, &Fields::Sint64); break;
			case S::SPENT: fields.Optional(message.Spent, &Fields::Sint64); break;
			case S::EARNED: fields.Optional(message.Earned, &Fields::Sint64); break;
			case S::POWER_OUTPUT: fields.Optional(message.PowerOutput, &Fields::Sint32); break;
			case S::POWER_DRAIN: fields.Optional(message.PowerDrain, &Fields::Sint32); break;
			case S::VEHICLES: fields.Optional(message.Vehicles, &Fields::Uint32); break;
			case S::INFANTRY: fields.Optional(message.Infantry, &Fields::Uint32); break;
			case S::AIRCRAFT: fields.Optional(message.Aircraft, &Fields::Uint32); break;
			case S::BUILDINGS: fields.Optional(message.Buildings, &Fields::Uint32); break;
			case S::ARMY_VALUE: fields.Optional(message.ArmyValue, &Fields::Sint64); break;
			case S::BUILDING_VALUE: fields.Optional(message.BuildingValue, &Fields::Sint64); break;
			case S::UNITS_KILLED: fields.Optional(message.UnitsKilled, &Fields::Uint32); break;
			case S::BUILDINGS_KILLED: fields.Optional(message.BuildingsKilled, &Fields::Uint32); break;
			case S::UNITS_LOST: fields.Optional(message.UnitsLost, &Fields::Uint32); break;
			case S::BUILDINGS_LOST: fields.Optional(message.BuildingsLost, &Fields::Uint32); break;
			case S::UNITS_BUILT: fields.Optional(message.UnitsBuilt, &Fields::Uint32); break;
			case S::BUILDINGS_BUILT: fields.Optional(message.BuildingsBuilt, &Fields::Uint32); break;
			case S::SCORE: fields.Optional(message.Score, &Fields::Sint64); break;
			case S::DEFEATED: fields.Bool(message.Defeated); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, ObjectType & message, DecodeContext * context)
{
	namespace O = L::ObjectType;
	message = ObjectType();
	Fields fields("ObjectType", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case O::CATEGORY: fields.Enum(message.Category); break;
			case O::INDEX: fields.Uint32(message.Index); break;
			case O::ID: fields.Text(message.Id); break;
			case O::NAME: fields.Text(message.Name); break;
			case O::COST: fields.Sint32(message.Cost); break;
			case O::ICON: fields.Text(message.Icon); break;
			case O::NAVAL: fields.Bool(message.Naval); break;
			case O::UNSCORED: fields.Bool(message.Unscored); break;
			case O::INSIGNIFICANT: fields.Bool(message.Insignificant); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, TypeCount & message, DecodeContext * context)
{
	message = TypeCount();
	Fields fields("TypeCount", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case L::TypeCount::KIND: fields.Enum(message.Kind); break;
			case L::TypeCount::CATEGORY: fields.Enum(message.Category); break;
			case L::TypeCount::INDEX: fields.Uint32(message.Index); break;
			case L::TypeCount::COUNT: fields.Uint32(message.Count); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, CrateCount & message, DecodeContext * context)
{
	message = CrateCount();
	Fields fields("CrateCount", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case L::CrateCount::ID: fields.Text(message.Id); break;
			case L::CrateCount::COUNT: fields.Uint32(message.Count); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, HouseKills & message, DecodeContext * context)
{
	message = HouseKills();
	Fields fields("HouseKills", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case L::HouseKills::HOUSE: fields.Uint32(message.House); break;
			case L::HouseKills::UNITS: fields.Uint32(message.Units); break;
			case L::HouseKills::BUILDINGS: fields.Uint32(message.Buildings); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, ScoreLine & message, DecodeContext * context)
{
	message = ScoreLine();
	Fields fields("ScoreLine", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case L::ScoreLine::SCORE: fields.Sint64(message.Score); break;
			case L::ScoreLine::KILLS: fields.Uint32(message.Kills); break;
			case L::ScoreLine::LOSSES: fields.Uint32(message.Losses); break;
			case L::ScoreLine::ECONOMY: fields.Uint32(message.Economy); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, HouseStatistics & message, DecodeContext * context)
{
	namespace H = L::HouseStatistics;
	message = HouseStatistics();
	Fields fields("HouseStatistics", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case H::HOUSE: fields.Uint32(message.House); break;
			case H::NAME: fields.Text(message.Name); break;
			case H::COUNTRY_NAME: fields.Text(message.CountryName); break;
			case H::COLOR: fields.Sint32(message.Color); break;
			case H::START: fields.Sint32(message.Start); break;
			case H::ALLIES: fields.Packed(message.Allies); break;
			case H::OUTCOME: fields.Enum(message.Outcome); break;
			case H::LEAVE: fields.Enum(message.Leave); break;
			case H::FINAL: fields.Message(message.Final); break;
			case H::COUNTS: fields.Repeated(message.Counts); break;
			case H::KILLS: fields.Repeated(message.Kills); break;
			case H::CRATES: fields.Repeated(message.Crates); break;
			case H::ROLE: fields.Enum(message.Role); break;
			case H::SCORE_LINE: fields.Optional_Message(message.ScoreLine); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, Statistics & message, DecodeContext * context)
{
	message = Statistics();
	Fields fields("Statistics", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case L::Statistics::TYPES: fields.Repeated(message.Types); break;
			case L::Statistics::HOUSES: fields.Repeated(message.Houses, Limit(context, &LimitsType::Players)); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, ScenarioResult & message, DecodeContext * context)
{
	namespace S = L::ScenarioResult;
	message = ScenarioResult();
	Fields fields("ScenarioResult", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case S::MAP_PATH: fields.Text(message.MapPath); break;
			case S::OUTCOME: fields.Enum(message.Outcome); break;
			case S::COMPLETED: fields.Bool(message.Completed); break;
			case S::LAST_FRAME: fields.Optional(message.LastFrame, &Fields::Uint32); break;
			case S::REPLAY_PATH: fields.Text(message.ReplayPath); break;
			case S::NOT_RECORDED: fields.Enum(message.NotRecorded); break;
			case S::HOUSE: fields.Optional(message.House, &Fields::Uint32); break;
			case S::ELAPSED_MICROS: fields.Optional(message.ElapsedMicros, &Fields::Uint64); break;
			case S::STATISTICS: fields.Message(message.Statistics); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, Result & message, DecodeContext * context)
{
	namespace R = L::Result;
	message = Result();
	Fields fields("Result", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case R::REQUEST_ID: fields.Text(message.RequestId); break;
			case R::CODE: fields.Enum(message.Code); break;
			case R::MESSAGE: fields.Text(message.Message); break;
			case R::SCENARIOS: fields.Repeated(message.Scenarios); break;
			case R::STATISTICS_PATH: fields.Text(message.StatisticsPath); break;
			case R::DIFFERENT_BUILD: fields.Bool(message.DifferentBuild); break;
			case R::UNVERIFIED: fields.Bool(message.Unverified); break;
			case R::MISMATCH_FRAME: fields.Optional(message.MismatchFrame, &Fields::Uint32); break;
			case R::OUTPUT_PATH: fields.Text(message.OutputPath); break;
			case R::CRASH_PATH: fields.Text(message.CrashPath); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


/// <summary>
/// If this fails, request still has the version, the result path and the request ID, if they could
/// be read.
/// </summary>
RequestFault Decode_Request(ByteSpan data, Request & request)
{
	namespace Q = L::Request;
	request = Request();

	// Read these three first, so that we can write a result for a request that we can't run.
	WireReader reader(data);
	WireField field;
	while (reader.Next(field)) {
		if (field.Number == Q::VERSION && field.Type == WireType::VARINT) {
			request.Version = field.As_Uint32();
		} else if (field.Number == Q::RESULT_PATH) {
			Salvage_Text(field, request.ResultPath);
		} else if (field.Number == Q::REQUEST_ID) {
			Salvage_Text(field, request.RequestId);
		}
	}
	if (reader.Error() != WireError::NONE || data.size() > REQUEST_MAX_SIZE) {
		return(RequestFault::MALFORMED);
	}
	if (request.Version != REQUEST_VERSION) {
		return(RequestFault::VERSION);
	}

	LimitsType limits;
	limits.String = REQUEST_MAX_SIZE;
	DecodeContext context{ limits };
	Request decoded;
	if (!Read_Message(data, decoded, &context)) {
		return(context.BadText ? RequestFault::TEXT : RequestFault::MALFORMED);
	}
	request = std::move(decoded);
	if (std::holds_alternative<std::monostate>(request.Verb)) {
		return(RequestFault::NO_VERB);
	}
	return(RequestFault::NONE);
}


bool Decode(ByteSpan data, Result & message)
{
	return(Read_Message(data, message, nullptr));
}


bool Decode(ByteSpan data, HouseSample & message)
{
	return(Read_Message(data, message, nullptr));
}


bool Decode(ByteSpan data, ObjectType & message)
{
	return(Read_Message(data, message, nullptr));
}


bool Decode(ByteSpan data, TypeCount & message)
{
	return(Read_Message(data, message, nullptr));
}


bool Decode(ByteSpan data, CrateCount & message)
{
	return(Read_Message(data, message, nullptr));
}


bool Decode(ByteSpan data, HouseKills & message)
{
	return(Read_Message(data, message, nullptr));
}


bool Decode(ByteSpan data, ScoreLine & message)
{
	return(Read_Message(data, message, nullptr));
}


bool Decode(ByteSpan data, HouseStatistics & message)
{
	return(Read_Message(data, message, nullptr));
}


bool Decode(ByteSpan data, Statistics & message)
{
	return(Read_Message(data, message, nullptr));
}


void Encode(FileHash const & message, Bytes & out)
{
	Emitter emit(out, message.Unknown);
	emit.String(L::FileHash::PATH, message.Path);
	emit.String(L::FileHash::HASH, message.Hash);
}


void Encode(Player const & message, Bytes & out)
{
	Emitter emit(out, message.Unknown);
	emit.Uint(L::Player::HOUSE, message.House);
	emit.String(L::Player::NAME, message.Name);
	emit.Bool(L::Player::HUMAN, message.Human);
	emit.Bool(L::Player::OBSERVER, message.Observer);
	emit.Sint32(L::Player::COUNTRY, message.Country);
	emit.String(L::Player::COUNTRY_NAME, message.CountryName);
	emit.Sint32(L::Player::COLOR, message.Color);
	emit.Sint32(L::Player::START, message.Start);
	emit.Optional_Sint32(L::Player::AI_LEVEL, message.AILevel);
	emit.Packed_Uint32(L::Player::ALLIES, message.Allies);
	emit.Optional_Sint32(L::Player::RESOLVED_COUNTRY, message.ResolvedCountry);
	emit.Optional_Sint32(L::Player::RESOLVED_COLOR, message.ResolvedColor);
	emit.Optional_Sint32(L::Player::RESOLVED_START, message.ResolvedStart);
}


void Encode(Option const & message, Bytes & out)
{
	Emitter emit(out, message.Unknown);
	emit.String(L::Option::KEY, message.Key);
	if (auto number = std::get_if<std::int64_t>(&message.Value)) {
		emit.Present_Sint64(L::Option::NUMBER, *number);
	} else if (auto flag = std::get_if<bool>(&message.Value)) {
		emit.Present_Bool(L::Option::FLAG, *flag);
	} else if (auto text = std::get_if<std::string>(&message.Value)) {
		emit.Present_String(L::Option::TEXT, *text);
	}
}


void Encode(Game const & message, Bytes & out)
{
	Emitter emit(out, message.Unknown);
	emit.Int32(L::Game::KIND, std::int32_t(message.Kind));
	emit.Optional_Fixed32(L::Game::SEED, message.Seed);
	emit.Repeated(L::Game::PLAYERS, message.Players);
	emit.Repeated(L::Game::OPTIONS, message.Options);
	emit.Bool(L::Game::ANONYMOUS, message.Anonymous);
	emit.Packed_Uint32(L::Game::GLOBAL_FLAGS, message.GlobalFlags);
}


bool Read_Message(ByteSpan data, FileHash & message, DecodeContext * context)
{
	message = FileHash();
	Fields fields("FileHash", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case L::FileHash::PATH: fields.Text(message.Path); break;
			case L::FileHash::HASH: fields.Text(message.Hash); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, Player & message, DecodeContext * context)
{
	namespace P = L::Player;
	message = Player();
	Fields fields("Player", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case P::HOUSE: fields.Uint32(message.House); break;
			case P::NAME: fields.Text(message.Name); break;
			case P::HUMAN: fields.Bool(message.Human); break;
			case P::OBSERVER: fields.Bool(message.Observer); break;
			case P::COUNTRY: fields.Sint32(message.Country); break;
			case P::COUNTRY_NAME: fields.Text(message.CountryName); break;
			case P::COLOR: fields.Sint32(message.Color); break;
			case P::START: fields.Sint32(message.Start); break;
			case P::AI_LEVEL: fields.Optional(message.AILevel, &Fields::Sint32); break;
			case P::ALLIES: fields.Packed(message.Allies); break;
			case P::RESOLVED_COUNTRY: fields.Optional(message.ResolvedCountry, &Fields::Sint32); break;
			case P::RESOLVED_COLOR: fields.Optional(message.ResolvedColor, &Fields::Sint32); break;
			case P::RESOLVED_START: fields.Optional(message.ResolvedStart, &Fields::Sint32); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, Option & message, DecodeContext * context)
{
	message = Option();
	Fields fields("Option", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case L::Option::KEY:
				fields.Text(message.Key);
				break;

			case L::Option::NUMBER:
			{
				std::int64_t number = 0;
				if (fields.Sint64(number)) {
					message.Value = number;
				}
				break;
			}

			case L::Option::FLAG:
			{
				bool flag = false;
				if (fields.Bool(flag)) {
					message.Value = flag;
				}
				break;
			}

			case L::Option::TEXT:
			{
				std::string text;
				if (fields.Text(text)) {
					message.Value = std::move(text);
				}
				break;
			}

			default:
				fields.Keep();
				break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, Game & message, DecodeContext * context)
{
	message = Game();
	Fields fields("Game", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case L::Game::KIND: fields.Enum(message.Kind); break;
			case L::Game::SEED: fields.Optional(message.Seed, &Fields::Fixed32); break;
			case L::Game::PLAYERS: fields.Repeated(message.Players, Limit(context, &LimitsType::Players)); break;
			case L::Game::OPTIONS: fields.Repeated(message.Options); break;
			case L::Game::ANONYMOUS: fields.Bool(message.Anonymous); break;
			case L::Game::GLOBAL_FLAGS: fields.Packed(message.GlobalFlags); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Decode(ByteSpan data, FileHash & message)
{
	return(Read_Message(data, message, nullptr));
}


bool Decode(ByteSpan data, Player & message)
{
	return(Read_Message(data, message, nullptr));
}


bool Decode(ByteSpan data, Option & message)
{
	return(Read_Message(data, message, nullptr));
}


bool Decode(ByteSpan data, Game & message)
{
	return(Read_Message(data, message, nullptr));
}


template<typename T>
static bool Decode_With_Limits(ByteSpan data, T & message, LimitsType const & limits, RuleBreak & broken)
{
	DecodeContext context{ limits };
	bool const good = Read_Message(data, message, &context);
	broken = context.Broken;
	return(good);
}


bool Decode(ByteSpan data, Game & message, LimitsType const & limits, RuleBreak & broken)
{
	return(Decode_With_Limits(data, message, limits, broken));
}


bool Decode(ByteSpan data, Statistics & message, LimitsType const & limits, RuleBreak & broken)
{
	return(Decode_With_Limits(data, message, limits, broken));
}


RuleBreak Check_Limits(Game const & message, LimitsType const & limits)
{
	if (message.Players.size() > limits.Players) {
		return(RuleBreak{ RuleError::TOO_MANY, "Game", L::Game::PLAYERS });
	}
	for (Player const & player : message.Players) {
		if (!Fits(player.Name, limits)) {
			return(RuleBreak{ RuleError::TOO_LONG, "Player", L::Player::NAME });
		}
		if (!Fits(player.CountryName, limits)) {
			return(RuleBreak{ RuleError::TOO_LONG, "Player", L::Player::COUNTRY_NAME });
		}
	}
	for (Option const & option : message.Options) {
		if (!Fits(option.Key, limits)) {
			return(RuleBreak{ RuleError::TOO_LONG, "Option", L::Option::KEY });
		}
		auto text = std::get_if<std::string>(&option.Value);
		if (text != nullptr && !Fits(*text, limits)) {
			return(RuleBreak{ RuleError::TOO_LONG, "Option", L::Option::TEXT });
		}
	}
	return(RuleBreak());
}


RuleBreak Check_Limits(Statistics const & message, LimitsType const & limits)
{
	if (message.Houses.size() > limits.Players) {
		return(RuleBreak{ RuleError::TOO_MANY, "Statistics", L::Statistics::HOUSES });
	}
	for (ObjectType const & type : message.Types) {
		std::pair<std::string const *, std::uint32_t> const texts[] = {
			{ &type.Id, L::ObjectType::ID }, { &type.Name, L::ObjectType::NAME }, { &type.Icon, L::ObjectType::ICON } };
		for (auto const & [text, field] : texts) {
			if (!Fits(*text, limits)) {
				return(RuleBreak{ RuleError::TOO_LONG, "ObjectType", field });
			}
		}
	}
	for (HouseStatistics const & house : message.Houses) {
		if (!Fits(house.Name, limits)) {
			return(RuleBreak{ RuleError::TOO_LONG, "HouseStatistics", L::HouseStatistics::NAME });
		}
		if (!Fits(house.CountryName, limits)) {
			return(RuleBreak{ RuleError::TOO_LONG, "HouseStatistics", L::HouseStatistics::COUNTRY_NAME });
		}
		for (CrateCount const & crate : house.Crates) {
			if (!Fits(crate.Id, limits)) {
				return(RuleBreak{ RuleError::TOO_LONG, "CrateCount", L::CrateCount::ID });
			}
		}
	}
	return(RuleBreak());
}


/// <summary>
/// Only for recordings. A launch request can have its options in any order.
/// </summary>
RuleBreak Check_Order(Game const & message)
{
	for (std::size_t i = 0; i < message.Players.size(); i++) {
		if (i > 0 && message.Players[i].House <= message.Players[i - 1].House) {
			return(RuleBreak{ RuleError::NOT_ASCENDING, "Game", L::Game::PLAYERS });
		}
		if (!Allies_In_Order(message.Players[i].Allies, message.Players[i].House)) {
			return(RuleBreak{ RuleError::NOT_ASCENDING, "Player", L::Player::ALLIES });
		}
	}
	for (std::size_t i = 1; i < message.Options.size(); i++) {
		if (!(message.Options[i - 1].Key < message.Options[i].Key)) {
			return(RuleBreak{ RuleError::NOT_ASCENDING, "Game", L::Game::OPTIONS });
		}
	}
	if (!Ascending(message.GlobalFlags)) {
		return(RuleBreak{ RuleError::NOT_ASCENDING, "Game", L::Game::GLOBAL_FLAGS });
	}
	return(RuleBreak());
}


RuleBreak Check_Order(Statistics const & message)
{
	for (HouseStatistics const & house : message.Houses) {
		if (!Allies_In_Order(house.Allies, house.House)) {
			return(RuleBreak{ RuleError::NOT_ASCENDING, "HouseStatistics", L::HouseStatistics::ALLIES });
		}
	}
	return(RuleBreak());
}

}
