/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "replay/replaymessages.h"

#include "proto/messagecodec.h"

#include "launch/launchfields.hh"
#include "replay/replayfields.hh"

#include <algorithm>
#include <filesystem>
#include <string_view>
#include <utility>


namespace Replay::Message
{

using ProtoMessage::DecodeContext;
using ProtoMessage::Emitter;
using ProtoMessage::Fields;
using ProtoMessage::Widen;
using ProtoMessage::Fits;
using ProtoMessage::Ascending;
using ProtoMessage::Allies_In_Order;

bool Read_Message(ByteSpan data, PlayerColor & message, DecodeContext * context);
bool Read_Message(ByteSpan data, RecordingInfo & message, DecodeContext * context);
bool Read_Message(ByteSpan data, Event & message, DecodeContext * context);
bool Read_Message(ByteSpan data, StartState & message, DecodeContext * context);
bool Read_Message(ByteSpan data, Point & message, DecodeContext * context);
bool Read_Message(ByteSpan data, Selection & message, DecodeContext * context);
bool Read_Message(ByteSpan data, ViewState & message, DecodeContext * context);
bool Read_Message(ByteSpan data, PlayerMessage & message, DecodeContext * context);
bool Read_Message(ByteSpan data, Income & message, DecodeContext * context);
bool Read_Message(ByteSpan data, IncomeKind & message, DecodeContext * context);
bool Read_Message(ByteSpan data, Seal & message, DecodeContext * context);
bool Read_Message(ByteSpan data, Frame & message, DecodeContext * context);
bool Read_Message(ByteSpan data, Checkpoint & message, DecodeContext * context);
bool Read_Message(ByteSpan data, RecordingSummary & message, DecodeContext * context);

namespace F = Field;


// Only the Decode functions in this file create a context, and always with a Replay::LimitsType.
std::size_t Limit(DecodeContext const * context, std::size_t LimitsType::* limit)
{
	return((context != nullptr) ? static_cast<LimitsType const &>(context->Limits).*limit : SIZE_MAX);
}


void Encode(PlayerColor const & message, Bytes & out)
{
	Emitter emit(out, message.Unknown);
	emit.Uint(F::PlayerColor::NUMBER, message.Number);
	emit.Fixed32(F::PlayerColor::RGB, message.Rgb);
}


void Encode(RecordingInfo const & message, Bytes & out)
{
	Emitter emit(out, message.Unknown);
	emit.String(F::RecordingInfo::ENGINE, message.Engine);
	emit.String(F::RecordingInfo::ENGINE_VERSION, message.EngineVersion);
	emit.Uint(F::RecordingInfo::DATA_VERSION, message.DataVersion);
	emit.String(F::RecordingInfo::PACKAGE, message.Package);
	emit.String(F::RecordingInfo::PACKAGE_VERSION, message.PackageVersion);
	emit.Repeated(F::RecordingInfo::FILES, message.Files);
	emit.Uint(F::RecordingInfo::RECORDED_AT, message.RecordedAt);
	emit.Optional_Uint(F::RecordingInfo::RECORDER, Widen(message.Recorder));
	emit.String(F::RecordingInfo::MAP_NAME, message.MapName);
	emit.String(F::RecordingInfo::MAP_PATH, message.MapPath);
	emit.Blob(F::RecordingInfo::MAP_SHA256, message.MapSha256);
	emit.String(F::RecordingInfo::GAME_MODE, message.GameMode);
	emit.Uint(F::RecordingInfo::SEAL_VERSION, message.SealVersion);
	emit.Repeated(F::RecordingInfo::COLORS, message.Colors);
	emit.Repeated(F::RecordingInfo::INCOME_KINDS, message.IncomeKinds);
	emit.Optional_Fixed32(F::RecordingInfo::BUILD_VERSION, message.Build.Version);
	emit.Optional_Fixed32(F::RecordingInfo::BUILD_RULES, message.Build.Rules);
	emit.Optional_Fixed32(F::RecordingInfo::BUILD_ART, message.Build.Art);
	emit.Optional_Fixed32(F::RecordingInfo::BUILD_AI, message.Build.AI);
}


void Encode(Event const & message, Bytes & out)
{
	Emitter emit(out, message.Unknown);
	emit.Uint(F::Event::TYPE, message.Type);
	emit.Uint(F::Event::HOUSE, message.House);
	emit.Sint32(F::Event::DUE, message.Due);
	emit.Blob(F::Event::PAYLOAD, message.Payload);
	emit.Bool(F::Event::LOCAL, message.Local);
	emit.Int32(F::Event::ROLE, std::int32_t(message.Role));
	if (message.SealedPayload) {
		emit.Present_Blob(F::Event::SEALED_PAYLOAD, *message.SealedPayload);
	}
	emit.Bool(F::Event::REJECTED, message.Rejected);
}


void Encode(StartState const & message, Bytes & out)
{
	Emitter emit(out, message.Unknown);
	emit.Optional_Fixed32(F::StartState::HASH, message.Hash);
	emit.Uint(F::StartState::RANDOM_INDEX_1, message.RandomIndex1);
	emit.Uint(F::StartState::RANDOM_INDEX_2, message.RandomIndex2);
	emit.Packed_Fixed32(F::StartState::RANDOM_TABLE, message.RandomTable);
	emit.Uint(F::StartState::UNIQUE_ID, message.UniqueId);
	emit.Uint(F::StartState::HOUSE_COUNT, message.HouseCount);
}


void Encode(Point const & message, Bytes & out)
{
	Emitter emit(out, message.Unknown);
	emit.Sint32(F::Point::X, message.X);
	emit.Sint32(F::Point::Y, message.Y);
}


void Encode(Selection const & message, Bytes & out)
{
	Emitter emit(out, message.Unknown);
	emit.Packed_Uint32(F::Selection::IDS, message.Ids);
}


void Encode(ViewState const & message, Bytes & out)
{
	Emitter emit(out, message.Unknown);
	emit.Present_Message(F::ViewState::CAMERA, message.Camera);
	emit.Present_Message(F::ViewState::SELECTION, message.Selection);
}


void Encode(PlayerMessage const & message, Bytes & out)
{
	Emitter emit(out, message.Unknown);
	emit.Uint(F::PlayerMessage::HOUSE, message.House);
	emit.String(F::PlayerMessage::SENDER, message.Sender);
	emit.String(F::PlayerMessage::TEXT, message.Text);
	emit.Sint32(F::PlayerMessage::COLOR, message.Color);
	emit.Int32(F::PlayerMessage::SCOPE, std::int32_t(message.Scope));
	emit.Packed_Uint32(F::PlayerMessage::RECIPIENTS, message.Recipients);
	emit.Blob(F::PlayerMessage::SALT, message.Salt);
}


void Encode(Income const & message, Bytes & out)
{
	Emitter emit(out, message.Unknown);
	emit.Uint(F::Income::HOUSE, message.House);
	emit.Uint(F::Income::KIND, message.Kind);
	emit.Sint64(F::Income::AMOUNT, message.Amount);
}


void Encode(IncomeKind const & message, Bytes & out)
{
	Emitter emit(out, message.Unknown);
	emit.Uint(F::IncomeKind::NUMBER, message.Number);
	emit.String(F::IncomeKind::ID, message.Id);
}


void Encode(Seal const & message, Bytes & out)
{
	Emitter emit(out, message.Unknown);
	emit.Uint(F::Seal::THROUGH, message.Through);
	emit.Blob(F::Seal::HASH, message.Hash);
}


void Encode(Frame const & message, Bytes & out)
{
	Emitter emit(out, message.Unknown);
	emit.Uint(F::Frame::SKIPPED, message.Skipped);
	emit.Optional_Fixed32(F::Frame::HASH, message.Hash);
	emit.Repeated(F::Frame::EVENTS, message.Events);
	emit.Message(F::Frame::VIEW, message.View);
	emit.Repeated(F::Frame::MESSAGES, message.Messages);
	emit.Optional_Uint(F::Frame::FRAME_MICROS, Widen(message.FrameMicros));
	emit.Repeated(F::Frame::SAMPLES, message.Samples);
	emit.Repeated(F::Frame::INCOME, message.Income);
	emit.Repeated(F::Frame::SEALS, message.Seals);
	emit.Packed_Uint32(F::Frame::DEFEATED, message.Defeated);
}


void Encode(Checkpoint const & message, Bytes & out)
{
	Emitter emit(out, message.Unknown);
	emit.Uint(F::Checkpoint::FRAME, message.Frame);
	emit.Fixed32(F::Checkpoint::CRC32, message.Crc32);
	emit.Blob(F::Checkpoint::STATE, message.State);
}


void Encode(RecordingSummary const & message, Bytes & out)
{
	namespace R = F::RecordingSummary;
	Emitter emit(out, message.Unknown);
	emit.Optional_Uint(R::LAST_FRAME, Widen(message.LastFrame));
	emit.Uint(R::ENDED_AT, message.EndedAt);
	emit.Optional_Uint(R::DESYNC_FRAME, Widen(message.DesyncFrame));
	emit.Bool(R::COMPLETED, message.Completed);
	emit.Repeated(R::SEALS, message.Seals);
	emit.Optional_Uint(R::ELAPSED_MICROS, message.ElapsedMicros);
	emit.Optional_Uint(R::GAME_MICROS, message.GameMicros);
}


bool Read_Message(ByteSpan data, PlayerColor & message, DecodeContext * context)
{
	message = PlayerColor();
	Fields fields("PlayerColor", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case F::PlayerColor::NUMBER: fields.Uint32(message.Number); break;
			case F::PlayerColor::RGB: fields.Fixed32(message.Rgb); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, RecordingInfo & message, DecodeContext * context)
{
	namespace I = F::RecordingInfo;
	message = RecordingInfo();
	Fields fields("RecordingInfo", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case I::ENGINE: fields.Text(message.Engine); break;
			case I::ENGINE_VERSION: fields.Text(message.EngineVersion); break;
			case I::DATA_VERSION: fields.Uint32(message.DataVersion); break;
			case I::PACKAGE: fields.Text(message.Package); break;
			case I::PACKAGE_VERSION: fields.Text(message.PackageVersion); break;
			case I::FILES: fields.Repeated(message.Files); break;
			case I::RECORDED_AT: fields.Uint64(message.RecordedAt); break;
			case I::RECORDER: fields.Optional(message.Recorder, &Fields::Uint32); break;
			case I::MAP_NAME: fields.Text(message.MapName); break;
			case I::MAP_PATH: fields.Text(message.MapPath); break;
			case I::MAP_SHA256: fields.Blob(message.MapSha256); break;
			case I::GAME_MODE: fields.Text(message.GameMode); break;
			case I::SEAL_VERSION: fields.Uint32(message.SealVersion); break;
			case I::COLORS: fields.Repeated(message.Colors); break;
			case I::INCOME_KINDS: fields.Repeated(message.IncomeKinds, Limit(context, &LimitsType::IncomeKinds)); break;
			case I::BUILD_VERSION: fields.Optional(message.Build.Version, &Fields::Fixed32); break;
			case I::BUILD_RULES: fields.Optional(message.Build.Rules, &Fields::Fixed32); break;
			case I::BUILD_ART: fields.Optional(message.Build.Art, &Fields::Fixed32); break;
			case I::BUILD_AI: fields.Optional(message.Build.AI, &Fields::Fixed32); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, Event & message, DecodeContext * context)
{
	message = Event();
	Fields fields("Event", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case F::Event::TYPE: fields.Uint32(message.Type); break;
			case F::Event::HOUSE: fields.Uint32(message.House); break;
			case F::Event::DUE: fields.Sint32(message.Due); break;
			case F::Event::PAYLOAD: fields.Limited_Blob(message.Payload, Limit(context, &LimitsType::EventPayload)); break;
			case F::Event::LOCAL: fields.Bool(message.Local); break;
			case F::Event::ROLE: fields.Enum(message.Role); break;
			case F::Event::SEALED_PAYLOAD: fields.Optional(message.SealedPayload, &Fields::Limited_Blob, Limit(context, &LimitsType::EventPayload)); break;
			case F::Event::REJECTED: fields.Bool(message.Rejected); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, StartState & message, DecodeContext * context)
{
	message = StartState();
	Fields fields("StartState", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case F::StartState::HASH: fields.Optional(message.Hash, &Fields::Fixed32); break;
			case F::StartState::RANDOM_INDEX_1: fields.Uint32(message.RandomIndex1); break;
			case F::StartState::RANDOM_INDEX_2: fields.Uint32(message.RandomIndex2); break;
			case F::StartState::RANDOM_TABLE: fields.Packed_Fixed32(message.RandomTable); break;
			case F::StartState::UNIQUE_ID: fields.Uint32(message.UniqueId); break;
			case F::StartState::HOUSE_COUNT: fields.Uint32(message.HouseCount); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, Point & message, DecodeContext * context)
{
	message = Point();
	Fields fields("Point", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case F::Point::X: fields.Sint32(message.X); break;
			case F::Point::Y: fields.Sint32(message.Y); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, Selection & message, DecodeContext * context)
{
	message = Selection();
	Fields fields("Selection", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case F::Selection::IDS: fields.Packed(message.Ids); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, ViewState & message, DecodeContext * context)
{
	message = ViewState();
	Fields fields("ViewState", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case F::ViewState::CAMERA: fields.Optional_Message(message.Camera); break;
			case F::ViewState::SELECTION: fields.Optional_Message(message.Selection); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, PlayerMessage & message, DecodeContext * context)
{
	namespace M = F::PlayerMessage;
	message = PlayerMessage();
	Fields fields("PlayerMessage", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case M::HOUSE: fields.Uint32(message.House); break;
			case M::SENDER: fields.Text(message.Sender); break;
			case M::TEXT: fields.Text(message.Text); break;
			case M::COLOR: fields.Sint32(message.Color); break;
			case M::SCOPE: fields.Enum(message.Scope); break;
			case M::RECIPIENTS: fields.Packed(message.Recipients); break;
			case M::SALT: fields.Blob(message.Salt); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, Income & message, DecodeContext * context)
{
	message = Income();
	Fields fields("Income", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case F::Income::HOUSE: fields.Uint32(message.House); break;
			case F::Income::KIND: fields.Uint32(message.Kind); break;
			case F::Income::AMOUNT: fields.Sint64(message.Amount); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, IncomeKind & message, DecodeContext * context)
{
	message = IncomeKind();
	Fields fields("IncomeKind", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case F::IncomeKind::NUMBER: fields.Uint32(message.Number); break;
			case F::IncomeKind::ID: fields.Text(message.Id); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, Seal & message, DecodeContext * context)
{
	message = Seal();
	Fields fields("Seal", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case F::Seal::THROUGH: fields.Uint32(message.Through); break;
			case F::Seal::HASH: fields.Blob(message.Hash); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, Frame & message, DecodeContext * context)
{
	message = Frame();
	Fields fields("Frame", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case F::Frame::SKIPPED: fields.Uint32(message.Skipped); break;
			case F::Frame::HASH: fields.Optional(message.Hash, &Fields::Fixed32); break;
			case F::Frame::EVENTS: fields.Repeated(message.Events, Limit(context, &LimitsType::EventsPerFrame)); break;
			case F::Frame::VIEW: fields.Message(message.View); break;
			case F::Frame::MESSAGES: fields.Repeated(message.Messages); break;
			case F::Frame::FRAME_MICROS: fields.Optional(message.FrameMicros, &Fields::Uint32); break;
			case F::Frame::SAMPLES: fields.Repeated(message.Samples); break;
			case F::Frame::INCOME: fields.Repeated(message.Income); break;
			case F::Frame::SEALS: fields.Repeated(message.Seals); break;
			case F::Frame::DEFEATED: fields.Packed(message.Defeated); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, Checkpoint & message, DecodeContext * context)
{
	message = Checkpoint();
	Fields fields("Checkpoint", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case F::Checkpoint::FRAME: fields.Uint32(message.Frame); break;
			case F::Checkpoint::CRC32: fields.Fixed32(message.Crc32); break;
			case F::Checkpoint::STATE: fields.Blob(message.State); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Read_Message(ByteSpan data, RecordingSummary & message, DecodeContext * context)
{
	namespace R = F::RecordingSummary;
	message = RecordingSummary();
	Fields fields("RecordingSummary", data, message.Unknown, context);
	while (fields.Next()) {
		switch (fields.Number()) {
			case R::LAST_FRAME: fields.Optional(message.LastFrame, &Fields::Uint32); break;
			case R::ENDED_AT: fields.Uint64(message.EndedAt); break;
			case R::DESYNC_FRAME: fields.Optional(message.DesyncFrame, &Fields::Uint32); break;
			case R::COMPLETED: fields.Bool(message.Completed); break;
			case R::SEALS: fields.Repeated(message.Seals); break;
			case R::ELAPSED_MICROS: fields.Optional(message.ElapsedMicros, &Fields::Uint64); break;
			case R::GAME_MICROS: fields.Optional(message.GameMicros, &Fields::Uint64); break;
			default: fields.Keep(); break;
		}
	}
	return(fields.Good());
}


bool Decode(ByteSpan data, PlayerColor & message)
{
	return(Read_Message(data, message, nullptr));
}


bool Decode(ByteSpan data, RecordingInfo & message)
{
	return(Read_Message(data, message, nullptr));
}


bool Decode(ByteSpan data, Event & message)
{
	return(Read_Message(data, message, nullptr));
}


bool Decode(ByteSpan data, StartState & message)
{
	return(Read_Message(data, message, nullptr));
}


bool Decode(ByteSpan data, Point & message)
{
	return(Read_Message(data, message, nullptr));
}


bool Decode(ByteSpan data, Selection & message)
{
	return(Read_Message(data, message, nullptr));
}


bool Decode(ByteSpan data, ViewState & message)
{
	return(Read_Message(data, message, nullptr));
}


bool Decode(ByteSpan data, PlayerMessage & message)
{
	return(Read_Message(data, message, nullptr));
}


bool Decode(ByteSpan data, Income & message)
{
	return(Read_Message(data, message, nullptr));
}


bool Decode(ByteSpan data, IncomeKind & message)
{
	return(Read_Message(data, message, nullptr));
}


bool Decode(ByteSpan data, Seal & message)
{
	return(Read_Message(data, message, nullptr));
}


bool Decode(ByteSpan data, Frame & message)
{
	return(Read_Message(data, message, nullptr));
}


bool Decode(ByteSpan data, Checkpoint & message)
{
	return(Read_Message(data, message, nullptr));
}


bool Decode(ByteSpan data, RecordingSummary & message)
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


bool Decode(ByteSpan data, RecordingInfo & message, LimitsType const & limits, RuleBreak & broken)
{
	return(Decode_With_Limits(data, message, limits, broken));
}


bool Decode(ByteSpan data, Frame & message, LimitsType const & limits, RuleBreak & broken)
{
	return(Decode_With_Limits(data, message, limits, broken));
}


bool Decode(ByteSpan data, RecordingSummary & message, LimitsType const & limits, RuleBreak & broken)
{
	return(Decode_With_Limits(data, message, limits, broken));
}


RuleBreak Check_Limits(RecordingInfo const & message, LimitsType const & limits)
{
	namespace I = F::RecordingInfo;
	std::pair<std::string const *, std::uint32_t> const texts[] = {
		{ &message.Engine, I::ENGINE }, { &message.EngineVersion, I::ENGINE_VERSION },
		{ &message.Package, I::PACKAGE }, { &message.PackageVersion, I::PACKAGE_VERSION },
		{ &message.MapName, I::MAP_NAME }, { &message.GameMode, I::GAME_MODE }, { &message.MapPath, I::MAP_PATH } };
	for (auto const & [text, field] : texts) {
		if (!Fits(*text, limits)) {
			return(RuleBreak{ RuleError::TOO_LONG, "RecordingInfo", field });
		}
	}
	for (Launch::Message::FileHash const & file : message.Files) {
		if (!Fits(file.Path, limits)) {
			return(RuleBreak{ RuleError::TOO_LONG, "FileHash", Launch::Field::FileHash::PATH });
		}
		if (!Fits(file.Hash, limits)) {
			return(RuleBreak{ RuleError::TOO_LONG, "FileHash", Launch::Field::FileHash::HASH });
		}
	}
	if (message.IncomeKinds.size() > limits.IncomeKinds) {
		return(RuleBreak{ RuleError::TOO_MANY, "RecordingInfo", I::INCOME_KINDS });
	}
	for (IncomeKind const & kind : message.IncomeKinds) {
		if (!Fits(kind.Id, limits)) {
			return(RuleBreak{ RuleError::TOO_LONG, "IncomeKind", F::IncomeKind::ID });
		}
	}
	return(RuleBreak());
}


RuleBreak Check_Limits(Frame const & message, LimitsType const & limits)
{
	if (message.Events.size() > limits.EventsPerFrame) {
		return(RuleBreak{ RuleError::TOO_MANY, "Frame", F::Frame::EVENTS });
	}
	for (Event const & event : message.Events) {
		if (event.Payload.size() > limits.EventPayload) {
			return(RuleBreak{ RuleError::TOO_LONG, "Event", F::Event::PAYLOAD });
		}
		if (event.SealedPayload && event.SealedPayload->size() > limits.EventPayload) {
			return(RuleBreak{ RuleError::TOO_LONG, "Event", F::Event::SEALED_PAYLOAD });
		}
	}
	for (PlayerMessage const & chat : message.Messages) {
		if (!Fits(chat.Sender, limits)) {
			return(RuleBreak{ RuleError::TOO_LONG, "PlayerMessage", F::PlayerMessage::SENDER });
		}
		if (!Fits(chat.Text, limits)) {
			return(RuleBreak{ RuleError::TOO_LONG, "PlayerMessage", F::PlayerMessage::TEXT });
		}
	}
	return(RuleBreak());
}


RuleBreak Check_Order(RecordingInfo const & message)
{
	for (std::size_t i = 1; i < message.Colors.size(); i++) {
		if (message.Colors[i].Number <= message.Colors[i - 1].Number) {
			return(RuleBreak{ RuleError::NOT_ASCENDING, "RecordingInfo", F::RecordingInfo::COLORS });
		}
	}
	return(RuleBreak());
}


RuleBreak Check_Order(Frame const & message)
{
	if (!Ascending(message.Defeated)) {
		return(RuleBreak{ RuleError::NOT_ASCENDING, "Frame", F::Frame::DEFEATED });
	}
	for (std::size_t i = 1; i < message.Seals.size(); i++) {
		if (message.Seals[i].Through <= message.Seals[i - 1].Through) {
			return(RuleBreak{ RuleError::NOT_ASCENDING, "Frame", F::Frame::SEALS });
		}
	}
	return(RuleBreak());
}


RuleBreak Check_Income_Kinds(RecordingInfo const & message)
{
	std::set<std::uint32_t> numbers;
	std::set<std::string_view> ids;
	for (IncomeKind const & kind : message.IncomeKinds) {
		if (kind.Id.empty() || !numbers.insert(kind.Number).second || !ids.insert(kind.Id).second) {
			return(RuleBreak{ RuleError::INVALID, "RecordingInfo", F::RecordingInfo::INCOME_KINDS });
		}
	}
	return(RuleBreak());
}

}


namespace Replay
{

IncomeKindSet::IncomeKindSet(Message::RecordingInfo const & info)
{
	for (Message::IncomeKind const & kind : info.IncomeKinds) {
		Numbers.insert(kind.Number);
	}
}


RuleBreak IncomeKindSet::Check(Message::Frame const & frame) const
{
	for (Message::Income const & income : frame.Income) {
		if (Numbers.count(income.Kind) == 0) {
			return(RuleBreak{ RuleError::INVALID, "Income", Field::Income::KIND });
		}
	}
	return(RuleBreak());
}


bool Is_Map_Path(std::string const & path)
{
	std::filesystem::path const parsed(path);
	if (parsed.has_root_path()) {
		return(false);
	}
	return(std::find(parsed.begin(), parsed.end(), "..") == parsed.end());
}

}
