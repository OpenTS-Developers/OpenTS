/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "replay/replayplayback.h"

#include "_rules.h"
#include "data.h"
#include "dbgprint.h"
#include "event.h"
#include "globals.h"
#include "goptions.h"
#include "house.h"
#include "language/language.h"
#include "launch/gamelaunch.h"
#include "rawfile.h"
#include "replay/replayevent.h"
#include "replay/replayrecorder.h"
#include "rules.h"
#include "scenario.h"
#include "session.h"
#include "sha256.h"
#include "vox.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <format>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

// The functions that need the running game.


// For a map whose path isn't in the replay.
static char const * const EMBEDDED_MAP_NAME = "REPLAY.MAP";


// Sets the map in setup. If no map has the right checksum, this uses the first one that it finds, and
// Start detects if it is wrong.
bool ReplayPlaybackClass::Choose_Map(std::string const & map_path, SetupType & setup, std::string & tried) const
{
	auto take = [&](std::string const & name, std::vector<char> && bytes, char const * where) {
		bool same = true;
		if (!Recording.MapSha256.empty()) {
			SHA256Class::DigestType const digest = SHA256Class::Digest(bytes.data(), bytes.size());
			same = std::equal(digest.begin(), digest.end(), Recording.MapSha256.begin(), Recording.MapSha256.end());
		}
		if (!same) {
			DebugString("[Replay] The map %s isn't the one from the recorded match.\n", where);
		}
		if (same || setup.Map.empty()) {
			setup.Machine.MapPath = name;
			setup.Map = std::move(bytes);
		}
		return(same);
	};

	if (Has_Map()) {
		Replay::Bytes body;
		if (Read_Map(body)) {
			std::string const name = !Recording.MapPath.empty() && Replay::Is_Map_Path(Recording.MapPath) ? Recording.MapPath : EMBEDDED_MAP_NAME;
			if (take(name, std::vector<char>(body.begin(), body.end()), "stored in the replay")) {
				return(true);
			}
		} else {
			DebugString("[Replay] The map stored in the replay can't be read.\n");
		}
	}

	auto look = [&](std::string const & path) {
		if (!tried.empty()) {
			tried += " or ";
		}
		tried += path;

		std::vector<char> bytes;
		if (!Read_Map_File(path.c_str(), bytes)) {
			DebugString("[Replay] The map %s wasn't found.\n", path.c_str());
			return(false);
		}
		return(take(path, std::move(bytes), path.c_str()));
	};

	if (!map_path.empty() && look(map_path)) {
		return(true);
	}

	if (!Recording.MapPath.empty()) {
		if (!Replay::Is_Map_Path(Recording.MapPath)) {
			DebugString("[Replay] The replay's map path %s is outside the game folder, so it isn't used.\n", Recording.MapPath.c_str());
		} else if (look(Recording.MapPath)) {
			return(true);
		}
	}
	return(!setup.Map.empty());
}


/// <summary>
/// Only prepares the settings. Apply setup and start the scenario afterwards.
/// </summary>
/// <param name="map_path">For replays that don't contain their map. Can be empty.</param>
bool ReplayPlaybackClass::Open(std::string const & file, std::string const & map_path, Launch::Game::LimitsType const & limits, SetupType & setup, Launch::ResultCode & code, std::string & message)
{
	using Launch::ResultCode;

	auto fail = [&](ResultCode failure, std::string text) {
		Close();
		code = failure;
		message = std::move(text);
		return(false);
	};

	auto source = std::make_unique<RawFileClass>(file.c_str());
	if (!source->Is_Available() || !source->Open(FileClass::READ)) {
		return(fail(ResultCode::UNREADABLE, "The replay " + file + " is missing or can't be read."));
	}

	switch (Open(std::move(source))) {
		case Replay::OpenResult::OK:
			break;

		case Replay::OpenResult::OTHER_ENGINE:
			return(fail(ResultCode::REJECTED, "The replay " + file + " was recorded with " + Recording.Engine + ", not with OpenTS."));

		case Replay::OpenResult::OTHER_VERSION:
			return(fail(ResultCode::REJECTED, std::format("The replay {} has data version {}, but this version of the game needs data version {}.", file, Recording.DataVersion, Replay::REPLAY_DATA_VERSION)));

		case Replay::OpenResult::UNREADABLE:
			return(fail(ResultCode::UNREADABLE, file + " isn't a replay that this version can read."));
	}

	std::string fault;
	Launch::Message::Game request;
	int local = 0;
	if (!Launch::From_Recording(Launched, Recording.Recorder, request, local, fault) || !setup.Game.From_Message(request, limits, fault)) {
		return(fail(ResultCode::REJECTED, "The replay " + file + " can't be played: " + fault));
	}
	if (setup.Game.Kind == Launch::GameKind::CAMPAIGN) {
		return(fail(ResultCode::REJECTED, "The replay " + file + " is from a campaign mission. This version can only play replays of skirmish and multiplayer matches."));
	}

	std::string tried;
	if (!Choose_Map(map_path, setup, tried)) {
		char const * const stored = Has_Map() ? "contains a map that can't be read" : "doesn't contain its map";
		if (tried.empty()) {
			return(fail(ResultCode::MAP_MISSING, std::format("The replay {} {} and doesn't say where the map is.", file, stored)));
		}
		return(fail(ResultCode::MAP_MISSING, std::format("The replay {} {}, and the map wasn't found at {}.", file, stored, tried)));
	}

	setup.Machine.LocalPlayer = local;
	setup.Machine.MapName = Recording.MapName;
	setup.Machine.GameMode = Recording.GameMode;
	setup.Machine.SkipScoreScreen = true;
	setup.Machine.Playback = true;

	// For the new replay if the game is recorded again.
	setup.Machine.Recording.Package = Recording.Package;
	setup.Machine.Recording.PackageVersion = Recording.PackageVersion;
	setup.Machine.Recording.Files = Recording.Files;
	setup.Machine.Recording.EmbedMap = Has_Map();

	DebugString("[Replay] Playing %s on the map %s.\n", file.c_str(), setup.Machine.MapPath.c_str());
	return(true);
}


/// <summary>
/// Call this after StateHash::Take_Start and before the logic of the first frame.
/// </summary>
bool ReplayPlaybackClass::Start(void)
{
	bool const same = Start(ReplayRecorderClass::Get_Start_State(), ReplayRecorderClass::Get_Build_Identity());
	if (Found.Build) {
		DebugString("[Replay] The replay was recorded with another build of the game or with other rules.\n");
	}
	if (!same) {
		DebugString("[Replay] The game starts differently than in the replay: %s is different.\n", Found.Start);
	}
	return(same);
}


/// <summary>
/// Shows a message the first time that the game differs from the recording. Call it after each frame.
/// </summary>
void ReplayPlaybackClass::Report_Difference(void)
{
	if (Found.Any() && !Reported) {
		Reported = true;
		Session.Messages.Add_Message(NULL, 0, Fetch_String(TXT_REPLAY_DIFFERS), PlayerPtr->Scheme, TextPrintType(TPF_6PT_GRAD|TPF_USE_GRAD_PAL|TPF_FULLSHADOW), int(Rule->MessageDelay * TICKS_PER_MINUTE));
	}
}


/// <summary>
/// Each step doubles the speed, or halves it if steps is negative. The last step has no limit.
/// </summary>
void ReplayPlaybackClass::Change_Speed(int steps)
{
	Set_Speed(Replay::SpeedType(std::clamp(int(Speed) + steps, int(Replay::SpeedType::HALF), int(Replay::SpeedType::UNLIMITED))));
	Options.Set_Sound_Volume(Options.SoundVolume, false);
	if (Is_Sound_Off()) {
		Stop_Speaking();
	}
}


void ReplayPlaybackClass::Reset_Speed(void)
{
	Change_Speed(int(Replay::SpeedType::NORMAL) - int(Speed));
}


/// <summary>
/// Execute the event before the next call, which can free its data. If outcome is set, don't
/// execute it, because that is already the result.
/// </summary>
bool ReplayPlaybackClass::Get_Next_Event(EventClass & event, std::optional<bool> & outcome)
{
	EventData.reset();
	outcome.reset();

	while (Replay::Message::Event const * const recorded = Get_Next_Event()) {
		event = EventClass();
		Replay::Bytes variable;
		std::int64_t const due = std::int64_t(Frame) + recorded->Due;
		if (due != int(due) || !Replay::Event_From_Payload(recorded->Type, recorded->Payload, event, variable) || recorded->House >= std::uint32_t(Houses.Count()) || Houses[int(recorded->House)] == NULL) {
			DebugString("[Replay] Frame %d: a recorded event of type %u from house %u can't be executed.\n", Frame, recorded->Type, recorded->House);
			if (!Found.UnplayableFrame) {
				Found.UnplayableFrame = CurrentFrame;
			}
			continue;
		}

		event.ID = int(recorded->House);
		event.Frame = int(due);
		event.IsExecuted = false;

		if (!variable.empty()) {
			auto data = std::make_unique<char[]>(variable.size());
			std::memcpy(data.get(), variable.data(), variable.size());
			event.Data.Variable.Pointer = data.get();
			// ADDPLAYER doesn't free the data for the local player.
			if (event.ID == PlayerPtr->HeapID) {
				EventData = std::move(data);
			} else {
				data.release();
			}
		}

		// These results depended on the connections of the recorded match, which a replay doesn't have.
		if (event.Type == EventClass::TIMING || event.Type == EventClass::RESPONSE_TIME || event.Type == EventClass::NETWORK_REPORT || (event.Type == EventClass::REMOVEPLAYER && recorded->Rejected)) {
			outcome = !recorded->Rejected;
		}
		return(true);
	}
	return(false);
}
