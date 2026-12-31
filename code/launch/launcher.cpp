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

#include "ccfile.h"
#include "ccini.h"
#include "crc.h"
#include "dbgprint.h"
#include "except.h"
#include "gamedirs.h"
#include "globals.h"
#include "house.h"
#include "ini.h"
#include "init.h"
#include "language/language.h"
#include "launch/gamelaunch.h"
#include "launch/headless.h"
#include "launch/launchini.h"
#include "launch/launchmessages.h"
#include "launch/launchstatistics.h"
#include "mappicture.h"
#include "msgbox.h"
#include "rawfile.h"
#include "replay/replayplayback.h"
#include "scenario.h"
#include "session.h"

#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <iterator>
#include <optional>
#include <string>
#include <system_error>
#include <variant>
#include <windows.h>


namespace {

struct SwitchInfo {
	// Names that end with '=' take a value.
	char const * Name;
	bool StartsLaunch;
	bool IsHeadless;
};

// In the order of LaunchSwitch, so those that start a launch come first. The tools of the manual
// read this table.
constexpr SwitchInfo SWITCHES[] = {
	{ "-LAUNCH=", true, false },
	{ "-SPAWN", true, false },
	{ "-PICTURE=", true, true },
	{ "-PICTUREMAP=", true, true },
	{ "-PICTUREOUT=", true, true },
	{ "-REPLAY=", true, false },
	{ "-VERIFYREPLAY=", true, true },
	{ "-TIME=", false, false },
	{ "-SEED", false, false },
};

static_assert(std::size(SWITCHES) == std::size_t(LaunchSwitch::COUNT), "every launch switch has a row");


std::string Absolute_Path(std::string const & path)
{
	std::error_code error;
	std::filesystem::path const absolute = std::filesystem::absolute(path, error);
	return(error ? path : absolute.string());
}


// Does the request read or write this file? A relative path can start at the game's folder or at the
// user folder.
bool Uses_File(Launch::Message::Request const & request, std::string const & path)
{
	auto same = [&](std::string const & file) {
		return(!file.empty() && (Is_Same_File(file, path) || Is_Same_File(Launcher_File_Name(file.c_str()), path)));
	};

	if (auto play = std::get_if<Launch::Message::Play>(&request.Verb)) {
		return(same(play->MapPath) || same(play->Recording.FileOut));
	}
	if (auto load = std::get_if<Launch::Message::Load>(&request.Verb)) {
		return(same(Saved_Game_Name(load->Save.c_str())));
	}
	if (auto picture = std::get_if<Launch::Message::Picture>(&request.Verb)) {
		return(same(picture->MapPath) || same(picture->OutPath));
	}
	if (auto replay = std::get_if<Launch::Message::Replay>(&request.Verb)) {
		return(same(replay->File) || same(replay->MapPath));
	}
	if (auto verify = std::get_if<Launch::Message::Verify>(&request.Verb)) {
		return(same(verify->File) || same(verify->OutPath) || same(verify->MapPath));
	}
	return(false);
}

}


/// <summary>
/// Call this when the search folders are set up. If it returns false, there is no SPAWN.INI, so close
/// the game. Start checks the settings.
/// </summary>
bool LauncherClass::Read_Spawn_INI(void)
{
	CCFileClass file("SPAWN.INI");
	if (!file.Is_Available()) {
		return(End_Launch(Launch::ResultCode::REJECTED, "The game was started with -SPAWN, but there is no SPAWN.INI."));
	}

	CCINIClass ini;
	ini.Load(file, false);
	Launch::Read_Spawn_INI(ini, Request, FileConfig.emplace());
	DebugString("[Launch] Read SPAWN.INI.\n");
	return(true);
}


// Prepares the result file that is written if the game crashes from now on.
void LauncherClass::Register_Crash_Result(void)
{
	if (ResultPath.empty() || Result.Code != Launch::ResultCode::UNKNOWN) {
		Exception_Register_Result(nullptr, nullptr, 0, 0);
		return;
	}

	Launch::Message::Result crashed = Launch::Crash_Result(Result);
	if (Register_Crash_Result(crashed)) {
		return;
	}

	// The statistics of a long campaign can be too long. The rest is more important.
	for (Launch::Message::ScenarioResult & scenario : crashed.Scenarios) {
		scenario.Statistics = Launch::Message::Statistics();
	}
	if (!Register_Crash_Result(crashed)) {
		DebugString("[Launch] If the game crashes, there will be no result file, because the result or its path is too long.\n");
	}
}


bool LauncherClass::Register_Crash_Result(Launch::Message::Result const & crashed)
{
	Launch::Bytes bytes;
	Launch::Encode(crashed, bytes);
	return(Exception_Register_Result(ResultPath.c_str(), bytes.data(), unsigned(bytes.size()), Launch::RESULT_CRASH_PATH_FIELD));
}


// Always returns false.
bool LauncherClass::End_Launch(Launch::ResultCode code, std::string const & text)
{
	char const * const what = code == Launch::ResultCode::REJECTED ? "The launch request was rejected" : "The launch failed";
	if (Headless::Is_Active()) {
		Headless::Report("[Launch] %s: %s", what, text.c_str());
	} else {
		DebugString("[Launch] %s: %s\n", what, text.c_str());
		if (ResultPath.empty()) {
			ErrorText = text;
		}
	}

	Result.Code = code;
	Result.Message = text;
	Register_Crash_Result();
	return(false);
}


// Only call this when there is a window. Always returns false.
bool LauncherClass::End_Launch_In_Game(Launch::ResultCode code, std::string const & text)
{
	End_Launch(code, text);
	if (ResultPath.empty()) {
		WWMessageBox().Process(text.c_str(), TXT_OK);
	}
	return(false);
}


// Adds the section and the key if the setting is from SPAWN.INI. Always returns false.
bool LauncherClass::Reject_Setting(Launch::FaultSite const & site, std::string const & fault)
{
	return(End_Launch_In_Game(Launch::ResultCode::REJECTED, FileConfig ? FileConfig->Describe_Fault(site, fault) : fault));
}


bool LauncherClass::Is_Set(LaunchSwitch which) const
{
	return(SwitchValues[std::size_t(which)].has_value());
}


std::string LauncherClass::Switch_Value(LaunchSwitch which) const
{
	return(SwitchValues[std::size_t(which)].value_or(std::string()));
}


// other is the first option that can't be used together with the returned one.
std::optional<LaunchSwitch> LauncherClass::Find_Launch_Switch(std::optional<LaunchSwitch> & other) const
{
	std::optional<LaunchSwitch> launch_switch;
	other.reset();
	for (std::size_t index = 0; index < std::size(SWITCHES) && !other; index++) {
		LaunchSwitch const which = LaunchSwitch(index);
		if (!Is_Set(which)) {
			continue;
		}

		if (!SWITCHES[index].StartsLaunch) {
			if (launch_switch == LaunchSwitch::LAUNCH) {
				other = which;
			}
		} else if (!launch_switch) {
			launch_switch = which;
		} else if (launch_switch != LaunchSwitch::PICTURE_MAP || which != LaunchSwitch::PICTURE_OUT) {
			other = which;
		}
	}
	return(launch_switch);
}


bool LauncherClass::Read_Picture_INI(std::string const & path, Launch::Message::Picture & picture, std::string & fault)
{
	RawFileClass file(path.c_str());
	if (!file.Is_Available()) {
		return(Launch::Fault(fault, "The map picture settings file %s was not found.", path.c_str()));
	}

	INIClass ini;
	ini.Load(file);
	return(Launch::Read_Picture_INI(ini, path, picture, FileConfig, fault));
}


void LauncherClass::Run_Picture(void)
{
	Launch::Message::Picture const & picture = std::get<Launch::Message::Picture>(Request.Verb);

	std::string fault;
	bool campaign = false;
	if (!MapPicture::Read_Map_Kind(picture.MapPath, campaign, fault)) {
		End_Launch(Launch::ResultCode::FAILED, fault);
		return;
	}

	// A mission doesn't use the listed players.
	if (!campaign && FileConfig && !Launch::Check_Listed_Players(*FileConfig, fault)) {
		End_Launch(Launch::ResultCode::REJECTED, "The listed players can't be used: " + fault);
		return;
	}

	Launch::Game game;
	Launch::Machine machine;
	Launch::FaultSite site;
	if (!Launch::Set_Up_Picture(picture, campaign, Limits(), game, machine, fault, &site)) {
		End_Launch(Launch::ResultCode::REJECTED, FileConfig ? "The listed players can't be used: " + FileConfig->Describe_Fault(site, fault) : fault);
		return;
	}
	if (!Apply(game, machine, fault)) {
		End_Launch(Launch::ResultCode::REJECTED, fault);
		return;
	}
	Seed_And_Draw_Players();

	if (!MapPicture::Draw(picture, fault)) {
		End_Launch(Launch::ResultCode::FAILED, fault);
		return;
	}

	Result.Code = Launch::ResultCode::OK;
	Result.OutputPath = Absolute_Path(picture.OutPath);
	Register_Crash_Result();
}


void LauncherClass::Set_Missing_Result_Code(void)
{
	if (Result.Code != Launch::ResultCode::UNKNOWN) {
		return;
	}

	if (!IsStarted) {
		Result.Code = Launch::ResultCode::FAILED;
		Result.Message = "The game closed before anything was started.";
	} else if (ReplayPlayback.Is_Active()) {
		Finish_Playback();
	} else if (Result.Scenarios.empty()) {
		Result.Code = Launch::ResultCode::FAILED;
		Result.Message = "The game closed before the map was loaded.";
	} else if (EndCode == Launch::ResultCode::START_MISMATCH) {
		Result.Code = EndCode;
		Result.Message = "The match didn't start, because the players had loaded different games.";
	} else {
		Result.Code = Launch::ResultCode::OK;
	}
}


/// <summary>
/// True if a match, a saved game or a replay starts instead of the menu. Call Read_Request
/// and Read_Spawn_INI first.
/// </summary>
bool LauncherClass::Is_Game_Requested(void) const
{
	return(std::holds_alternative<Launch::Message::Play>(Request.Verb) || std::holds_alternative<Launch::Message::Load>(Request.Verb) || std::holds_alternative<Launch::Message::Replay>(Request.Verb));
}


/// <summary>
/// Unlike Is_Game_Requested, this is also true for map pictures and -VERIFYREPLAY=.
/// </summary>
bool LauncherClass::Replaces_Menu(void) const
{
	return(!std::holds_alternative<std::monostate>(Request.Verb));
}


/// <summary>
/// True as soon as Start has been called, even if nothing could be started.
/// </summary>
bool LauncherClass::Has_Started(void) const
{
	return(IsStarted);
}


bool LauncherClass::Is_From_Spawn_INI(void) const
{
	return(Is_Set(LaunchSwitch::SPAWN));
}


/// <summary>
/// Calculated from the settings of the game, so it is the same for all players. 0 for saved games
/// and replays.
/// </summary>
int LauncherClass::Session_Identity(void) const
{
	return(SessionIdentity);
}


/// <summary>
/// Stores an option for Read_Request. If this returns false, the caller still has to read it.
/// </summary>
bool LauncherClass::Parse_Switch(char const * argument)
{
	for (std::size_t index = 0; index < std::size(SWITCHES); index++) {
		SwitchInfo const & info = SWITCHES[index];
		LaunchSwitch const which = LaunchSwitch(index);
		std::size_t const length = std::strlen(info.Name);
		// The number follows -SEED without a '='.
		bool const takes_value = info.Name[length - 1] == '=' || which == LaunchSwitch::SEED;
		if ((takes_value ? strnicmp(argument, info.Name, length) : stricmp(argument, info.Name)) != 0) {
			continue;
		}

		SwitchValues[index] = takes_value ? argument + length : "";
		if (which == LaunchSwitch::LAUNCH && SwitchValues[index]->empty()) {
			SwitchValues[index].reset();
		}
		if (info.IsHeadless) {
			Headless::Enter();
		}
		return(info.StartsLaunch);
	}
	return(false);
}


// Even if this returns false, the request ID and the result path are set if the file has them and
// the path can be used.
bool LauncherClass::Read_Launch_File(std::string & fault)
{
	std::string const path = Switch_Value(LaunchSwitch::LAUNCH);
	RawFileClass file(path.c_str());
	if (!file.Open(FileClass::READ)) {
		fault = "The launch request " + path + " is missing or can't be read.";
		return(false);
	}

	// One byte more, so that Decode_Request can see that the file is too large.
	Launch::Bytes bytes(Launch::REQUEST_MAX_SIZE + 1);
	bytes.resize(file.Read(bytes.data(), int(bytes.size())));
	file.Close();

	Launch::RequestFault const request_fault = Launch::Decode_Request(bytes, Request);
	Result.RequestId = Request.RequestId;

	// Do this first, so that errors don't open a dialog.
	if (Launch::Is_Headless(Request)) {
		Headless::Enter();
	}

	if (!Request.ResultPath.empty()) {
		std::string const result_path = Launcher_File_Name(Request.ResultPath.c_str());
		if (Uses_File(Request, result_path)) {
			fault = "result_path is the same file as another file in the request.";
			return(false);
		}
		ResultPath = result_path;
		DeleteFileA(ResultPath.c_str());
	}

	return(Launch::Can_Run_Request(request_fault, Request, fault));
}


// For the options that start something without a launch file. SPAWN.INI is read by Read_Spawn_INI.
bool LauncherClass::Make_Request(LaunchSwitch launch_switch, std::string & fault)
{
	Request.Version = Launch::REQUEST_VERSION;
	if (launch_switch == LaunchSwitch::REPLAY) {
		Request.Verb.emplace<Launch::Message::Replay>().File = Switch_Value(LaunchSwitch::REPLAY);
	} else if (launch_switch == LaunchSwitch::VERIFY_REPLAY) {
		Request.Verb.emplace<Launch::Message::Verify>().File = Switch_Value(LaunchSwitch::VERIFY_REPLAY);
	} else {
		Launch::Message::Picture & picture = Request.Verb.emplace<Launch::Message::Picture>();
		if (launch_switch == LaunchSwitch::PICTURE) {
			if (!Read_Picture_INI(Switch_Value(LaunchSwitch::PICTURE), picture, fault)) {
				return(false);
			}
		} else {
			picture.MapPath = Switch_Value(LaunchSwitch::PICTURE_MAP);
			// A relative path starts in the game folder, not in the folder from -USERDIR=.
			picture.OutPath = Absolute_Path(Switch_Value(LaunchSwitch::PICTURE_OUT));
		}
	}

	return(Launch::Can_Run_Request(Launch::RequestFault::NONE, Request, fault));
}


/// <summary>
/// Call this after the command line has been read. If it returns false, close the game. True if
/// there is no request.
/// </summary>
bool LauncherClass::Read_Request(void)
{
	std::optional<LaunchSwitch> other;
	std::optional<LaunchSwitch> const launch_switch = Find_Launch_Switch(other);
	if (!launch_switch) {
		return(true);
	}

	char const * const name = SWITCHES[std::size_t(*launch_switch)].Name;
	char const * const other_name = other ? SWITCHES[std::size_t(*other)].Name : nullptr;
	std::string fault;

	// Read the launch file before anything is rejected, because it says where to write the result.
	if (*launch_switch == LaunchSwitch::LAUNCH && !Read_Launch_File(fault)) {
		return(End_Launch(Launch::ResultCode::REJECTED, fault));
	}
	if (!Launch::Can_Combine_Switches(name, other_name, fault)) {
		return(End_Launch(Launch::ResultCode::REJECTED, fault));
	}

	// SPAWN.INI can be in one of the search folders, which are set up later. See Read_Spawn_INI.
	if (*launch_switch == LaunchSwitch::SPAWN) {
		return(true);
	}

	if (*launch_switch != LaunchSwitch::LAUNCH && !Make_Request(*launch_switch, fault)) {
		return(End_Launch(Launch::ResultCode::REJECTED, fault));
	}

	if (Launch::Message::Picture * picture = std::get_if<Launch::Message::Picture>(&Request.Verb)) {
		picture->OutPath = Launcher_File_Name(picture->OutPath.c_str());
	}

	Register_Crash_Result();

	DebugString("[Launch] Read the launch request from %s.\n", *launch_switch == LaunchSwitch::LAUNCH ? Switch_Value(LaunchSwitch::LAUNCH).c_str() : name);
	return(true);
}


bool LauncherClass::Start_Saved_Game(void)
{
	Launch::Message::Load const & load = std::get<Launch::Message::Load>(Request.Verb);
	Launch::Machine machine;
	Launch::FaultSite site;
	std::string fault;
	if (!Check_Saved_Game(load, machine, fault, site)) {
		return(Reject_Setting(site, fault));
	}
	if (!Apply_Load(load, machine, fault)) {
		return(End_Launch_In_Game(Launch::ResultCode::FAILED, fault));
	}
	IsHost = load.Session.Host;

	DebugString("[Launch] Loaded the saved game %s.\n", load.Save.c_str());
	On_Scenario_Started();
	Set_Recording_Result(std::string(), Launch::NotRecorded::RESUMED);
	return(true);
}


bool LauncherClass::Start_New_Game(void)
{
	Launch::Message::Play const & play = std::get<Launch::Message::Play>(Request.Verb);
	Launch::Game game;
	Launch::Machine machine;
	Launch::FaultSite site;
	std::string fault;
	if (!game.From_Message(play.Game, Limits(), fault, &site) || !machine.From_Request(play, game, fault, &site)) {
		return(Reject_Setting(site, fault));
	}
	if (!Apply(game, machine, fault)) {
		return(End_Launch_In_Game(Launch::ResultCode::REJECTED, fault));
	}
	IsHost = machine.Host;

	// Out-of-sync reports have this, to show whether they are from the same match.
	SessionIdentity = int(CRC::Memory(Launch::Encoded(game.To_Message())));
	DebugString("[Launch] Starting %s with session identity %08x.\n", Scen->ScenarioName, SessionIdentity);

	// Everything else has to be set up before this.
	if (Session.Type == GAME_INTERNET && !Wire_Network(machine, fault)) {
		return(End_Launch_In_Game(Launch::ResultCode::FAILED, fault));
	}

	return(true);
}


/// <summary>
/// Sets up the requested game. It only works once and returns false after that, so the game closes
/// after the match.
/// </summary>
/// <param name="gameloaded">Set to true if a saved game was loaded.</param>
bool LauncherClass::Start(bool & gameloaded)
{
	if (IsStarted || !Replaces_Menu()) {
		return(false);
	}
	IsStarted = true;

	if (std::holds_alternative<Launch::Message::Picture>(Request.Verb)) {
		Run_Picture();
		return(false);
	}

	Prepare_Side_Roster();

	if (std::holds_alternative<Launch::Message::Verify>(Request.Verb)) {
		Run_Verify();
		return(false);
	}

	// SPAWN.INI has been read, but not checked yet.
	std::string fault;
	if (FileConfig && !FileConfig->Is_Launchable(fault)) {
		return(End_Launch_In_Game(Launch::ResultCode::REJECTED, fault));
	}

	if (std::holds_alternative<Launch::Message::Replay>(Request.Verb)) {
		return(Load_Replay());
	}
	if (std::holds_alternative<Launch::Message::Load>(Request.Verb)) {
		gameloaded = Start_Saved_Game();
		return(gameloaded);
	}
	return(Start_New_Game());
}


/// <summary>
/// Does nothing unless this computer is the host.
/// </summary>
void LauncherClass::Announce_Master(void)
{
	if (IsStarted && IsHost && Session.Type == GAME_INTERNET) {
		Session.Announce_Master();
	}
}


/// <summary>
/// Adds the scenario to the result file. Call On_Scenario_Ended when it is over.
/// </summary>
void LauncherClass::On_Scenario_Started(void)
{
	if (!IsStarted || std::holds_alternative<Launch::Message::Replay>(Request.Verb)) {
		return;
	}

	On_Scenario_Ended(Launch::ScenarioEnd::LEFT);
	Result.Scenarios.push_back(Launch::Scenario_Result(Scen->ScenarioName));
	IsScenarioRunning = true;
	HaveAllPlayersLoaded = false;
	LastFrame.reset();
	Register_Crash_Result();
}


void LauncherClass::On_All_Players_Loaded(void)
{
	HaveAllPlayersLoaded = true;
}


/// <summary>
/// Only the first call after On_Scenario_Started has an effect.
/// </summary>
void LauncherClass::On_Scenario_Ended(Launch::ScenarioEnd end)
{
	Finish_Recording(end == Launch::ScenarioEnd::WON || end == Launch::ScenarioEnd::LOST);

	if (!IsScenarioRunning || Result.Scenarios.empty()) {
		return;
	}

	Launch::Message::ScenarioResult & entry = Result.Scenarios.back();
	Launch::Close_Scenario(entry, end, HaveAllPlayersLoaded, PlayerPtr != NULL && PlayerPtr->IsObserver, std::uint32_t(LastFrame.value_or(Frame)));
	// If a save couldn't be loaded during the game, only a part of the objects exists.
	if (Has_Result_File() && entry.Outcome != Launch::GameOutcome::NOT_STARTED && GameActive && ScenarioActive && PlayerPtr != NULL) {
		entry.House = std::uint32_t(PlayerPtr->HeapID);
		entry.ElapsedMicros = Launch::Elapsed_Micros();
		entry.Statistics = Launch::Get_Statistics(end);
	}
	if (EndCode == Launch::ResultCode::UNKNOWN) {
		EndCode = Launch::Scenario_End_Code(end, HaveAllPlayersLoaded);
	}
	IsScenarioRunning = false;
	Register_Crash_Result();
}


/// <summary>
/// Call this before the logic of each frame.
/// </summary>
void LauncherClass::On_Frame_Begun(int frame)
{
	LastFrame = frame;
}


void LauncherClass::On_Statistics_Written(std::string const & path)
{
	Result.StatisticsPath = Absolute_Path(path);
	Register_Crash_Result();
}


// If path is empty, the scenario isn't recorded, and reason says why.
void LauncherClass::Set_Recording_Result(std::string const & path, Launch::NotRecorded reason)
{
	if (!IsScenarioRunning || Result.Scenarios.empty()) {
		return;
	}

	Launch::Message::ScenarioResult & entry = Result.Scenarios.back();
	entry.ReplayPath = path.empty() ? std::string() : Absolute_Path(path);
	entry.NotRecorded = reason;
	Register_Crash_Result();
}


/// <summary>
/// The error to show to the player. NULL if there is none or it was written to the result file or
/// the console.
/// </summary>
char const * LauncherClass::Error_Text(void) const
{
	return(ErrorText.empty() ? NULL : ErrorText.c_str());
}


bool LauncherClass::Has_Result_File(void) const
{
	return(!ResultPath.empty());
}


/// <summary>
/// Call this when the launch is over.
/// </summary>
int LauncherClass::Exit_Code(void)
{
	if (!Replaces_Menu()) {
		return(EXIT_SUCCESS);
	}

	Set_Missing_Result_Code();
	return(Launch::Exit_Code_Of(Result.Code));
}


/// <summary>
/// Call this before the game closes. Only the first call writes the file.
/// </summary>
void LauncherClass::Write_Result(void)
{
	if (ResultPath.empty()) {
		return;
	}

	Set_Missing_Result_Code();

	Launch::Bytes bytes;
	Launch::Encode(Result, bytes);
	std::error_code error;
	std::filesystem::create_directories(std::filesystem::path(ResultPath).parent_path(), error);
	// Another program never sees an incomplete result file.
	std::string const temporary = ResultPath + ".tmp";
	if (!Replace_File(ResultPath.c_str(), temporary.c_str(), bytes.data(), unsigned(bytes.size()))) {
		DebugString("[Launch] Couldn't write the result file %s.\n", ResultPath.c_str());
	}
	ResultPath.clear();
	Register_Crash_Result();
}
