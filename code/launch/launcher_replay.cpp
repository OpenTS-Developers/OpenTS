/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "launch/launcher.h"

#include "cdfile.h"
#include "dbgprint.h"
#include "gamedirs.h"
#include "globals.h"
#include "init.h"
#include "launch/gamelaunch.h"
#include "launch/headless.h"
#include "mainloop.h"
#include "ramfile.h"
#include "rawfile.h"
#include "replay/replay.hh"
#include "replay/replayplayback.h"
#include "replay/replayreader.h"
#include "replay/replayrecorder.h"
#include "scenario.h"
#include "session.h"
#include "statehash.h"
#include "wwfile.h"

#include <algorithm>
#include <cstdint>
#include <format>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <variant>

// Recording, playing and verifying replays.


namespace {

std::string Damage_Message(std::string const & file, std::optional<std::uint32_t> last_record)
{
	return("The replay " + file + " is damaged after frame " + std::to_string(last_record.value_or(0)) + ".");
}


std::string Seal_Fault(std::string const & file, Replay::SealReport const & report)
{
	if (report.FirstMismatch) {
		return("The replay " + file + " is damaged or was changed. The checksum of the frames up to " + std::to_string(*report.FirstMismatch) + " is wrong.");
	}
	if (report.FirstMisplaced) {
		return("The replay " + file + " is damaged. The checksum of the frames up to " + std::to_string(*report.FirstMisplaced) + " is missing or in the wrong place.");
	}
	return(Damage_Message(file, report.LastRecord));
}


// True if a new file with this path would overwrite the map. The map can be in a search folder.
bool Is_Map_File(std::string const & map, std::string const & path)
{
	return(!map.empty() && Is_Same_File(CDFileClass(map.c_str()).File_Name(), path));
}

}


Launch::NotRecorded LauncherClass::Why_Not_Recorded(void) const
{
	if (!Has_Started()) {
		return(Launch::NotRecorded::DISABLED);
	}
	// Saved games have no GameSetup.
	if (!GameSetup) {
		return(Launch::NotRecorded::RESUMED);
	}
	// The player can load a campaign save during a launched skirmish, whose GameSetup is still set.
	if (Session.Type == GAME_NORMAL) {
		return(Launch::NotRecorded::DISABLED);
	}
	if (!GameSetup->Machine.Recording.Enabled.value_or(true)) {
		return(Launch::NotRecorded::DISABLED);
	}
	if (Just4Fun) {
		return(Launch::NotRecorded::CHEATS);
	}
	if (TournamentTime > 0) {
		return(Launch::NotRecorded::TIME_LIMIT);
	}
	return(Launch::NotRecorded::NONE);
}


/// <summary>
/// Call this after StateHash::Take_Start and before the logic of the first frame.
/// </summary>
void LauncherClass::Start_Recording(void)
{
	std::string path;
	Launch::NotRecorded reason = Why_Not_Recorded();
	if (reason == Launch::NotRecorded::NONE) {
		if (GameSetup->Machine.MapName.empty()) {
			GameSetup->Machine.MapName = Scen->Description;
		}
		std::string const & file_out = GameSetup->Machine.Recording.FileOut;
		path = file_out.empty() ? ReplayRecorderClass::Create_New_File(GameSetup->Machine.MapName) : Launcher_File_Name(file_out.c_str());
		if (path.empty() || Is_Map_File(Scen->SourceFile.Name(), path) || !ReplayRecorder.Start(GameSetup->Game, GameSetup->Machine, std::make_shared<RawFileClass>(path.c_str()))) {
			// Create_New_File has already created an empty file.
			if (file_out.empty() && !path.empty()) {
				RawFileClass(path.c_str()).Delete();
			}
			path.clear();
			reason = Launch::NotRecorded::WRITE_FAILED;
		}
	}

	if (reason != Launch::NotRecorded::NONE) {
		DebugString("[Replay] Not recording this match (reason %d).\n", int(reason));
	}
	Set_Recording_Result(path, reason);
}


/// <summary>
/// Does nothing if the match isn't being recorded. Call this before the objects of the match are
/// deleted.
/// </summary>
void LauncherClass::Finish_Recording(Launch::ScenarioEnd end)
{
	Replay::WriteResult const result = ReplayRecorder.Finish(end);
	// STATE means that nothing was being recorded.
	if (result != Replay::WriteResult::OK && result != Replay::WriteResult::STATE) {
		Set_Recording_Result(std::string(), Launch::NotRecorded::WRITE_FAILED);
	}
}


/// <summary>
/// Call Prepare_Side_Roster first and start the scenario afterwards. If this returns false, no
/// replay is open.
/// </summary>
bool LauncherClass::Open_Replay(std::string const & file, std::string const & map_path, Launch::ResultCode & code, std::string & message)
{
	ReplayPlaybackClass::SetupType setup;
	if (!ReplayPlayback.Open(file, map_path, Limits(), setup, code, message)) {
		return(false);
	}

	std::string fault;
	if (!Apply(setup.Game, setup.Machine, fault)) {
		ReplayPlayback.Close();
		code = Launch::ResultCode::REJECTED;
		message = "The replay " + file + " can't be played: " + fault;
		return(false);
	}

	// Use exactly this map, even if there is another file with the same name.
	Scen->SourceFile.Assign(setup.Machine.MapPath.c_str(), std::move(setup.Map));
	return(true);
}


/// <summary>
/// Call this after StateHash::Take_Start and before the logic of the first frame.
/// </summary>
void LauncherClass::Start_Playback(void)
{
	ReplayPlayback.Start();
}


/// <summary>
/// Does nothing without a replay. The result code is OK even if the game differed from the
/// recording.
/// </summary>
void LauncherClass::Finish_Playback(void)
{
	if (!ReplayPlayback.Is_Active()) {
		return;
	}

	if (!ReplayPlayback.Is_Started()) {
		Set_Result(Launch::ResultCode::FAILED, "The game closed before the replay started.");
	} else {
		Result.Code = Launch::ResultCode::OK;
		if (ReplayPlayback.Is_Damaged()) {
			Result.Code = Launch::ResultCode::UNREADABLE;
			Result.Message = Damage_Message(std::get<Launch::Message::Replay>(Request.Verb).File, ReplayPlayback.Last_Record());
			DebugString("[Replay] %s\n", Result.Message.c_str());
		}

		Replay::DifferenceType const & differences = ReplayPlayback.Differences();
		Result.DifferentBuild = differences.Build;
		Result.MismatchFrame = differences.HashFrame;
		Result.Unverified = differences.Any();
	}
	// Turns the sound on again.
	ReplayPlayback.Reset_Speed();
	ReplayPlayback.Close();
}


bool LauncherClass::Load_Replay(void)
{
	Launch::Message::Replay const & replay = std::get<Launch::Message::Replay>(Request.Verb);
	Launch::ResultCode code = Launch::ResultCode::UNKNOWN;
	std::string fault;
	if (!Open_Replay(replay.File, replay.MapPath, code, fault)) {
		return(End_Launch_In_Game(code, fault));
	}
	return(true);
}


void LauncherClass::Run_Verify(void)
{
	Verify_Replay(std::get<Launch::Message::Verify>(Request.Verb));
	ReplayPlayback.Close();

	if (Result.Code != Launch::ResultCode::OK) {
		End_Launch(Result.Code, std::string(Result.Message));
		return;
	}
	Headless::Report("[Launch] %s", Result.Message.c_str());
	Register_Crash_Result();
}


void LauncherClass::Set_Result(Launch::ResultCode code, std::string message)
{
	Result.Code = code;
	Result.Message = std::move(message);
}


// Call Prepare_Side_Roster first and close the replay afterwards.
void LauncherClass::Verify_Replay(Launch::Message::Verify const & request)
{
	using Launch::ResultCode;

	std::string const out_path = request.OutPath.empty() ? std::string() : Launcher_File_Name(request.OutPath.c_str());
	if (Is_Same_File(request.File, out_path)) {
		Set_Result(ResultCode::REJECTED, "out_path is the same file as the replay.");
		return;
	}

	// Open the replay and check the file.
	if (!Open_Replay(request.File, request.MapPath, Result.Code, Result.Message)) {
		return;
	}
	// The game doesn't use map_path if the replay contains the map.
	if (Is_Map_File(request.MapPath, out_path) || Is_Map_File(Scen->SourceFile.Name(), out_path)) {
		Set_Result(ResultCode::REJECTED, "out_path is the same file as the map.");
		return;
	}
	Replay::DifferenceType const & differences = ReplayPlayback.Differences();

	// A damaged frame can often be decoded, and it would look as if the game had gone differently.
	Replay::SealReport const own = ReplayPlayback.Verify_Seals();
	if (own.Status == Replay::SealStatus::MALFORMED || own.Status == Replay::SealStatus::MISMATCH) {
		Set_Result(ResultCode::UNREADABLE, Seal_Fault(request.File, own));
		return;
	}
	Replay::SealsType const recorded = ReplayPlayback.Read_Seals();
	if (recorded.Result != Replay::ReadResult::OK) {
		Set_Result(ResultCode::UNREADABLE, Damage_Message(request.File, recorded.LastRecord));
		return;
	}

	// Load the map and compare the start state.
	Reset_Match_State();
	Seed_And_Draw_Players();

	if (!Start_Scenario(Scen->ScenarioName, false, CAMPAIGN_NONE)) {
		Set_Result(ResultCode::FAILED, std::format("The map {} couldn't be loaded.", GameSetup->Machine.MapPath));
		return;
	}

	StateHash::Take_Start();
	if (!StateHash::Start_Hash()) {
		Set_Result(ResultCode::FAILED, "The state of the game at the start couldn't be read.");
		return;
	}
	bool const same = ReplayPlayback.Start();
	Result.DifferentBuild = differences.Build;
	char const * const build_note = differences.Build ? " The replay was recorded with another build of the game or with other rules." : "";
	if (!same) {
		StateHash::Log_Start();
		Set_Result(ResultCode::START_MISMATCH, std::format("The game starts differently than in the replay: {} is different. The map or the game files have probably changed since the recording.{}", differences.Start, build_note));
		return;
	}

	// Play the replay and record the game again.
	std::shared_ptr<FileClass> again;
	if (!out_path.empty()) {
		again = std::make_shared<RawFileClass>(out_path.c_str());
	} else {
		again = std::make_shared<RAMFileClass>();
	}
	if (!ReplayRecorder.Start(GameSetup->Game, GameSetup->Machine, again)) {
		Set_Result(ResultCode::FAILED, "The new recording couldn't be started.");
		return;
	}

	while (GameActive && !differences.HashFrame && !differences.UnplayableFrame && ReplayPlayback.Begin_Frame(Frame)) {
		ReplayRecorder.Begin_Frame(Frame, ReplayPlayback.Get_Frame_Rate());
		Run_Logic_Frame();
	}
	Launch::ScenarioEnd const end = PlayerWins ? Launch::ScenarioEnd::WON : PlayerLoses ? Launch::ScenarioEnd::LOST : Launch::ScenarioEnd::LEFT;
	Replay::WriteResult const written = ReplayRecorder.Finish(end);

	// Report what went differently.
	if (ReplayPlayback.Is_Damaged()) {
		Set_Result(ResultCode::UNREADABLE, Damage_Message(request.File, ReplayPlayback.Last_Record()));
		return;
	}
	if (differences.UnplayableFrame) {
		Set_Result(ResultCode::UNREADABLE, std::format("Frame {} of the replay {} has an order that this version can't carry out.", *differences.UnplayableFrame, request.File));
		return;
	}
	if (differences.HashFrame) {
		Result.MismatchFrame = differences.HashFrame;
		Set_Result(ResultCode::HASH_MISMATCH, std::format("The game is different from the replay on frame {}. The checksum is {:08x}, but it is {:08x} in the replay.{}", *differences.HashFrame, differences.CurrentHash, differences.RecordedHash, build_note));
		return;
	}
	if (ReplayPlayback.Checked_Hashes() == 0) {
		Set_Result(ResultCode::UNREADABLE, std::format("The replay {} has no checksums to compare.", request.File));
		return;
	}

	if (differences.OutcomeFrame) {
		Result.MismatchFrame = differences.OutcomeFrame;
		Set_Result(ResultCode::ORDER_MISMATCH, std::format("The checksums of all frames are the same, but an order on frame {} was rejected in only one of the two games.{}", *differences.OutcomeFrame, build_note));
		return;
	}

	if (written != Replay::WriteResult::OK) {
		Set_Result(ResultCode::FAILED, "The new recording couldn't be written.");
		return;
	}

	// Compare the seals of both recordings.
	unsigned const checked = unsigned(std::max(Frame - 1, 0));
	std::uint32_t const seal_version = ReplayPlayback.Info().SealVersion;
	if (seal_version != Replay::SEAL_VERSION) {
		Set_Result(ResultCode::OK, std::format("The replay {} plays back as recorded up to frame {}. Its seals weren't compared, because this version doesn't know their version, {}.", request.File, checked, seal_version));
		return;
	}

	Replay::SealsType repeated;
	repeated.Result = Replay::ReadResult::IO;
	if (again->Open(FileClass::READ)) {
		Replay::FileReader reader(*again);
		repeated.Result = reader.Open();
		if (repeated.Result == Replay::ReadResult::OK) {
			repeated = Replay::Read_Seals(reader);
		}
		again->Close();
	}
	if (repeated.Result != Replay::ReadResult::OK) {
		Set_Result(ResultCode::FAILED, "The new recording couldn't be read.");
		return;
	}

	if (std::optional<std::uint32_t> const through = Replay::First_Seal_Difference(recorded, repeated)) {
		Result.MismatchFrame = through;
		Set_Result(ResultCode::SEAL_MISMATCH, std::format("The checksums of all frames are the same, but the seal of the frames up to {} is different.{}", *through, build_note));
		return;
	}

	if (!ReplayPlayback.Has_End()) {
		Set_Result(ResultCode::OK, std::format("The replay {} plays back as recorded up to frame {}. The end of the recording is missing.", request.File, checked));
		return;
	}
	Set_Result(ResultCode::OK, std::format("The replay {} plays back as recorded up to frame {}.", request.File, checked));
}
