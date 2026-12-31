/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "replay/replayrecorder.h"

#include "_rules.h"
#include "cdfile.h"
#include "dbgprint.h"
#include "event.h"
#include "gamedirs.h"
#include "globals.h"
#include "house.h"
#include "houstype.h"
#include "launch/gamelaunch.h"
#include "replay/replayevent.h"
#include "rules.h"
#include "saveload.h"
#include "scenario.h"
#include "sha256.h"
#include "statehash.h"
#include "utf8.h"
#include "version.h"
#include "wwfile.h"

#include <algorithm>
#include <cerrno>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <ctime>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

// The functions that need the running game.


namespace {

// ElapsedTimer counts in steps of 16 milliseconds.
constexpr std::uint64_t MICROS_PER_ELAPSED_TICK = 16000;

// In bytes.
constexpr std::size_t FILE_MAP_NAME_MAX = 64;


bool Build_Launch(Launch::Game const & game, Launch::Machine const & machine, Launch::Message::Game & launch, std::uint32_t & recorder)
{
	// The same order as in Assign_Houses. Players who left while the game was loading are missing in
	// Session.Players.
	int human = 0;
	int computer = game.Human_Count();

	std::vector<Launch::SeatType> seats;
	for (Launch::Game::PlayerType const & player : game.Players) {
		int const index = player.Human ? human++ : computer++;
		if (index >= Houses.Count() || Houses[index] == NULL) {
			return(false);
		}

		HouseClass const * house = Houses[index];
		Launch::SeatType seat;
		seat.House = std::uint32_t(index);
		seat.CountryName = house->Class->Name();
		seat.Country = house->Class->HeapID;
		// The reverse of Color_Index_To_Scheme.
		seat.Color = (house->Scheme - 1) / 2;
		if (house->SpawnWaypoint >= 0) {
			seat.Start = house->SpawnWaypoint;
		}
		seats.push_back(std::move(seat));
	}

	launch = Launch::To_Recording(game.To_Message(), seats, machine.LocalPlayer, recorder);
	launch.Seed = std::uint32_t(Seed);
	return(true);
}


Replay::Message::RecordingInfo Build_Info(Launch::Machine const & machine, Launch::Message::Game const & launch, std::uint32_t recorder)
{
	std::size_t const limit = Replay::LimitsType().String;
	Launch::Message::Recording const & recording = machine.Recording;

	Replay::Message::RecordingInfo info;
	info.Engine = Replay::ENGINE_NAME;
	info.EngineVersion = UTF8::Clean(Version_Name(), limit);
	info.DataVersion = Replay::REPLAY_DATA_VERSION;
	info.Package = UTF8::Clean(recording.Package, limit);
	info.PackageVersion = UTF8::Clean(recording.PackageVersion, limit);
	info.Files = recording.Files;
	info.RecordedAt = std::uint64_t(std::time(nullptr));
	info.Recorder = recorder;
	info.MapName = UTF8::Clean(machine.MapName, limit);
	// Leave it out if the map isn't in the game folder.
	if (Replay::Is_Map_Path(machine.MapPath)) {
		info.MapPath = UTF8::Clean(machine.MapPath, limit);
		std::replace(info.MapPath.begin(), info.MapPath.end(), '\\', '/');
	}
	info.GameMode = UTF8::Clean(machine.GameMode, limit);

	if (Scen->SourceFile.Is_Present()) {
		SHA256Class::DigestType const digest = SHA256Class::Digest(Scen->SourceFile.Data(), std::size_t(Scen->SourceFile.Size()));
		info.MapSha256.assign(digest.begin(), digest.end());
	}

	std::map<std::uint32_t, std::uint32_t> colors;
	for (Launch::Message::Player const & player : launch.Players) {
		if (!player.ResolvedColor || *player.ResolvedColor < 0) {
			continue;
		}
		RGBClass const & rgb = Houses[player.House]->RemapColorRGB;
		colors[std::uint32_t(*player.ResolvedColor)] = (std::uint32_t(rgb.Get_Red()) << 16) | (std::uint32_t(rgb.Get_Green()) << 8) | std::uint32_t(rgb.Get_Blue());
	}
	for (auto const & [number, rgb] : colors) {
		info.Colors.push_back(Replay::Message::PlayerColor{ number, rgb, {} });
	}

	info.Build = ReplayRecorderClass::Get_Build_Identity();
	return(info);
}


// Without a setting, only maps that aren't in a MIX file are stored.
bool Should_Embed_Map(Launch::Machine const & machine)
{
	if (!Scen->SourceFile.Is_Present()) {
		return(false);
	}
	if (machine.Recording.EmbedMap) {
		return(*machine.Recording.EmbedMap);
	}
	return(CDFileClass(Scen->SourceFile.Name()).Is_Available());
}


std::vector<bool> Defeated_Houses(void)
{
	std::vector<bool> defeated;
	for (int index = 0; index < Houses.Count(); index++) {
		defeated.push_back(Houses[index] != NULL && Houses[index]->IsDefeated);
	}
	return(defeated);
}

}


/// <summary>
/// Call this after StateHash::Take_Start and before the logic of the first frame.
/// </summary>
Replay::Message::StartState ReplayRecorderClass::Get_Start_State(void)
{
	Random2Class const & random = Scen->RandomNumber;

	Replay::Message::StartState state;
	state.Hash = StateHash::Start_Hash();
	state.RandomIndex1 = std::uint32_t(random.Index_1());
	state.RandomIndex2 = std::uint32_t(random.Index_2());
	state.RandomTable.assign(random.Get_Table(), random.Get_Table() + Random2Class::TABLE_SIZE);
	state.UniqueId = std::uint32_t(Scen->UniqueID);
	state.HouseCount = std::uint32_t(Houses.Count());
	return(state);
}


/// <summary>
/// Call this after the scenario has started, because that can load a different art file.
/// </summary>
Replay::Message::BuildIdentity ReplayRecorderClass::Get_Build_Identity(void)
{
	Replay::Message::BuildIdentity build;
	build.Version = ExpectedGameVersion;
	build.Rules = std::uint32_t(Rule->Get_Rule_Unique_ID());
	build.Art = std::uint32_t(Rule->Get_Art_Unique_ID());
	build.AI = std::uint32_t(Rule->Get_AI_Unique_ID());
	return(build);
}


/// <summary>
/// Call this after StateHash::Take_Start and before the logic of the first frame.
/// </summary>
/// <param name="file">Not open yet.</param>
bool ReplayRecorderClass::Start(Launch::Game const & game, Launch::Machine const & machine, std::shared_ptr<FileClass> file)
{
	Finish(false);

	if (!StateHash::Start_Hash()) {
		DebugString("[Replay] Not recording: the state of the game at the start is missing.\n");
		return(false);
	}

	Launch::Message::Game launch;
	std::uint32_t local = 0;
	if (!Build_Launch(game, machine, launch, local)) {
		DebugString("[Replay] Not recording: a player has no house.\n");
		return(false);
	}

	std::optional<Replay::ByteSpan> map;
	if (Should_Embed_Map(machine)) {
		map = Replay::ByteSpan(reinterpret_cast<std::uint8_t const *>(Scen->SourceFile.Data()), std::size_t(Scen->SourceFile.Size()));
	}

	Replay::Bytes const init = Replay::Encoded(Get_Start_State());
	Replay::WriteResult const result = Start(file, Build_Info(machine, launch, local), launch, init, map, Defeated_Houses());
	if (result != Replay::WriteResult::OK) {
		DebugString("[Replay] Not recording: %s %s (error %d).\n", file->File_Name(), result == Replay::WriteResult::REJECTED ? "can't store the settings of this match" : "can't be created", int(result));
		return(false);
	}

	DebugString("[Replay] Recording to %s.\n", File->File_Name());
	return(true);
}


void ReplayRecorderClass::Record_Defeats(void)
{
	if (Is_Recording()) {
		Record_Defeats(Defeated_Houses());
	}
}


/// <summary>
/// Call this before the event is executed, because ADDPLAYER frees its data then.
/// </summary>
void ReplayRecorderClass::Record_Event(EventClass const & event)
{
	if (!Is_Recording()) {
		return;
	}

	Replay::Message::Event record;
	record.Type = event.Type;
	record.House = std::uint32_t(event.ID);
	record.Due = event.Frame - Frame;
	record.Payload = Replay::Event_Payload(event);
	Record_Event(std::move(record));
}


Replay::WriteResult ReplayRecorderClass::Finish(bool completed)
{
	if (Writer == nullptr) {
		return(Replay::WriteResult::STATE);
	}

	std::string const name = File->File_Name();
	std::optional<std::uint64_t> elapsed;
	if (Scen != NULL) {
		elapsed = std::uint64_t(std::max(0, Scen->ElapsedTimer.Value())) * MICROS_PER_ELAPSED_TICK;
	}

	Replay::WriteResult const result = Finish(completed, std::uint64_t(std::time(nullptr)), elapsed);
	if (result == Replay::WriteResult::OK) {
		DebugString("[Replay] Finished the recording %s.\n", name.c_str());
	} else {
		DebugString("[Replay] The recording %s couldn't be finished (error %d).\n", name.c_str(), int(result));
	}
	return(result);
}


/// <summary>
/// Creates an empty file in the Replays folder and returns its path, or an empty string if that
/// fails. The name has the local time and the map.
/// </summary>
std::string ReplayRecorderClass::Create_New_File(std::string const & map_name)
{
	std::time_t const now = std::time(nullptr);
	char stamp[32] = "";
	std::strftime(stamp, sizeof(stamp), "%Y-%m-%d %H-%M-%S ", std::localtime(&now));
	std::string const name = Replay_Name(Valid_File_Name(stamp + UTF8::Clean(map_name, FILE_MAP_NAME_MAX)).c_str());

	// Another copy of the game can create the same file at this moment. With "x", only one of them
	// succeeds. RawFileClass can't do this.
	std::string path = name + ".cncr";
	std::FILE * file = nullptr;
	for (int copy = 2; (file = std::fopen(path.c_str(), "wbx")) == nullptr && errno == EEXIST; copy++) {
		path = name + " (" + std::to_string(copy) + ").cncr";
	}
	if (file == nullptr) {
		return(std::string());
	}
	std::fclose(file);
	return(path);
}
