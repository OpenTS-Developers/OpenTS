/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/


#include "always.h"

#include "launcher.h"

#include "ccfile.h"
#include "ccini.h"
#include "crc.h"
#include "dbgprint.h"
#include "except.h"
#include "gamedirs.h"
#include "globals.h"
#include "headless.h"
#include "house.h"
#include "init.h"
#include "language/language.h"
#include "launch/gamelaunch.h"
#include "launch/launchini.h"
#include "launch/launchmessages.h"
#include "mappicture.h"
#include "msgbox.h"
#include "scenario.h"
#include "session.h"

#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <optional>
#include <string>
#include <system_error>
#include <variant>
#include <windows.h>


namespace {

// Increase this if the same settings now lead to a different game.
constexpr int SESSION_IDENTITY_VERSION = 3;


bool Read_Request_File(std::string const & path, Launch::Bytes & bytes)
{
	std::FILE * file = std::fopen(path.c_str(), "rb");
	if (file == nullptr) {
		return(false);
	}

	// One byte more, so that Decode_Request can see that the file is too large.
	bytes.resize(Launch::REQUEST_MAX_SIZE + 1);
	std::size_t const read = std::fread(bytes.data(), 1, bytes.size(), file);
	bool const ok = std::ferror(file) == 0;
	std::fclose(file);
	bytes.resize(read);
	return(ok);
}


std::string Absolute_Path(std::string const & path)
{
	std::error_code error;
	std::filesystem::path const absolute = std::filesystem::absolute(path, error);
	return(error ? path : absolute.string());
}


int Identity_Of(Launch::Game const & game)
{
	Launch::Bytes bytes;
	Launch::Encode(game.To_Message(), bytes);

	CRCEngine crc;
	crc(SESSION_IDENTITY_VERSION);
	crc(bytes.data(), int(bytes.size()));
	return(crc());
}

}


// config is set even if the result is false.
bool LauncherClass::Read_Spawn_INI(std::optional<Launch::INIConfig> & config, std::string & fault)
{
	config.reset();

	CCFileClass file("SPAWN.INI");
	if (!file.Is_Available()) {
		return(Launch::Fault(fault, "SPAWN.INI is missing. The game was started with -SPAWN, which needs it."));
	}

	CCINIClass ini;
	ini.Load(file, false);
	if (!Launch::Read_Spawn_INI(ini, Request, config.emplace(), fault)) {
		return(false);
	}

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

	Launch::Bytes bytes;
	Launch::Encode(Launch::Crash_Result(Result), bytes);
	if (!Exception_Register_Result(ResultPath.c_str(), bytes.data(), unsigned(bytes.size()), Launch::RESULT_CRASH_PATH_FIELD)) {
		DebugString("[Launch] A crash now writes no result file; the result or its path is too long.\n");
	}
}


// Always returns false.
bool LauncherClass::Record_Refusal(Launch::ResultCode code, std::string const & text)
{
	DebugString("[Launch] Refusing the launch request: %s\n", text.c_str());
	Result.Code = code;
	Result.Message = text;
	if (ResultPath.empty()) {
		RefusalText = text;
	}
	Register_Crash_Result();
	return(false);
}


// Only call this when there is a window. Always returns false.
bool LauncherClass::Refuse_In_Game(Launch::ResultCode code, std::string const & text)
{
	Record_Refusal(code, text);
	if (ResultPath.empty()) {
		WWMessageBox().Process(text.c_str(), TXT_OK);
	}
	return(false);
}


void LauncherClass::Start_Picture(Launch::Message::Picture const & picture)
{
	IsPicture = true;
	if (!picture.DescriptionPath.empty()) {
		MapPicture::Request_Description(picture.DescriptionPath.c_str());
		return;
	}

	MapPicture::Request_Map(picture.MapPath.c_str());
	MapPicture::Request_Output(Launcher_File_Name(picture.OutPath.c_str()).c_str());
}


/// <summary>
/// True if a match or a saved game starts instead of the menu. Call Read_Request first.
/// </summary>
bool LauncherClass::Is_Game_Requested(void) const
{
	return(IsSpawnFileRequested || IsGameRequested);
}


/// <summary>
/// Unlike Is_Game_Requested, this is also true for headless runs.
/// </summary>
bool LauncherClass::Replaces_Menu(void) const
{
	return(Is_Game_Requested() || Headless::Is_Active());
}


/// <summary>
/// True as soon as Prepare has been called, even if nothing could be started.
/// </summary>
bool LauncherClass::Has_Started(void) const
{
	return(IsStarted);
}


/// <summary>
/// True as soon as SPAWN.INI has been read, even if the game can't be started with it.
/// </summary>
bool LauncherClass::Is_From_Spawn_INI(void) const
{
	return(IsFromSpawnINI);
}


/// <summary>
/// Calculated from the settings of the game, so it is the same for all players. 0 for saved games.
/// </summary>
int LauncherClass::Session_Identity(void) const
{
	return(SessionIdentity);
}


/// <summary>
/// Sets the file from -LAUNCH=. Read_Request loads it.
/// </summary>
void LauncherClass::Request_File(char const * path)
{
	RequestFile = path;
}


void LauncherClass::Request_Spawn_File(void)
{
	IsSpawnFileRequested = true;
}


/// <summary>
/// Call this for each command line option that can't be used together with -LAUNCH=.
/// </summary>
void LauncherClass::Note_Switch(char const * name)
{
	if (ConflictingSwitch == nullptr) {
		ConflictingSwitch = name;
	}
}


/// <summary>
/// Call this after the command line has been read. If it returns false, close the game. True if
/// there is no request.
/// </summary>
bool LauncherClass::Read_Request(void)
{
	if (RequestFile.empty()) {
		return(true);
	}

	if (IsSpawnFileRequested) {
		Note_Switch("-SPAWN");
	}

	Launch::Bytes bytes;
	if (!Read_Request_File(RequestFile, bytes)) {
		return(Record_Refusal(Launch::ResultCode::REFUSED,
			"The launch request " + RequestFile + " is missing or cannot be read."));
	}

	// Even a damaged request can have an ID and a result path.
	Launch::RequestFault const fault = Launch::Decode_Request(bytes, Request);
	Result.RequestId = Request.RequestId;
	if (!Request.ResultPath.empty()) {
		ResultPath = Launcher_File_Name(Request.ResultPath.c_str());
		DeleteFileA(ResultPath.c_str());
	}

	std::string refusal;
	if (!Launch::Can_Run_Request(fault, Request, ConflictingSwitch, refusal)) {
		return(Record_Refusal(Launch::ResultCode::REFUSED, refusal));
	}

	if (std::holds_alternative<Launch::Message::Play>(Request.Verb) || std::holds_alternative<Launch::Message::Load>(Request.Verb)) {
		IsGameRequested = true;
	} else if (Launch::Message::Picture const * picture = std::get_if<Launch::Message::Picture>(&Request.Verb)) {
		Start_Picture(*picture);
	}

	Register_Crash_Result();

	DebugString("[Launch] Read the launch request %s.\n", RequestFile.c_str());
	return(true);
}


/// <summary>
/// Sets up the requested game. It only works once and returns false after that, so the game closes
/// after the match.
/// </summary>
/// <param name="gameloaded">Set to true if a saved game was loaded.</param>
bool LauncherClass::Prepare(bool & gameloaded)
{
	if (!(IsSpawnFileRequested || IsGameRequested) || IsStarted) {
		return(false);
	}
	IsStarted = true;

	Prepare_Side_Roster();

	std::string fault;
	std::optional<Launch::INIConfig> spawn_file;
	if (IsSpawnFileRequested) {
		bool const read = Read_Spawn_INI(spawn_file, fault);
		IsFromSpawnINI = spawn_file.has_value();
		if (!read) {
			return(Refuse_In_Game(Launch::ResultCode::REFUSED, fault));
		}
	}

	Launch::FaultSite site;
	auto const refuse = [&](void) {
		return(Refuse_In_Game(Launch::ResultCode::REFUSED, spawn_file ? spawn_file->Describe_Fault(site, fault) : fault));
	};

	if (Launch::Message::Load const * load = std::get_if<Launch::Message::Load>(&Request.Verb)) {
		if (!Can_Resume_Save(*load, fault, &site)) {
			return(refuse());
		}
		if (!Apply_Load(*load, gameloaded, fault)) {
			return(Refuse_In_Game(Launch::ResultCode::FAILED, fault));
		}
		IsHost = load->Session.Host;

		DebugString("[Launch] Resuming %s.\n", load->Save.c_str());
		On_Scenario_Started();
		return(true);
	}

	Launch::Message::Play const & play = std::get<Launch::Message::Play>(Request.Verb);
	Launch::Game game;
	Launch::Machine machine;
	if (!game.From_Message(play.Game, Limits(), fault, &site) || !machine.From_Request(play, game, fault, &site)) {
		return(refuse());
	}
	if (!Apply(game, machine, fault)) {
		return(Refuse_In_Game(Launch::ResultCode::REFUSED, fault));
	}
	IsHost = machine.Host;
	SessionIdentity = Identity_Of(game);

	DebugString("[Launch] Launching %s with session identity %08x.\n", Scen->ScenarioName, SessionIdentity);

	// Everything else has to be set up before this.
	if (Session.Type == GAME_INTERNET && !Wire_Network(machine, fault)) {
		return(Refuse_In_Game(Launch::ResultCode::FAILED, fault));
	}

	return(true);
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
/// Adds the scenario to the result file. Call Scenario_Ended when it is over.
/// </summary>
void LauncherClass::On_Scenario_Started(void)
{
	if (ResultPath.empty() || !IsStarted) {
		return;
	}

	On_Scenario_Ended(Launch::ScenarioEnd::LEFT);
	Result.Scenarios.push_back(Launch::Scenario_Result(Scen->ScenarioName));
	IsScenarioRunning = true;
	HaveAllPlayersLoaded = false;
	Register_Crash_Result();
}


void LauncherClass::On_All_Players_Loaded(void)
{
	HaveAllPlayersLoaded = true;
}


/// <summary>
/// Only the first call after Scenario_Started has an effect.
/// </summary>
void LauncherClass::On_Scenario_Ended(Launch::ScenarioEnd end)
{
	if (!IsScenarioRunning || Result.Scenarios.empty()) {
		return;
	}

	Launch::Close_Scenario(Result.Scenarios.back(), end, HaveAllPlayersLoaded, PlayerPtr != NULL && PlayerPtr->IsObserver, std::uint32_t(Frame));
	if (EndCode == Launch::ResultCode::UNKNOWN) {
		EndCode = Launch::Scenario_End_Code(end, HaveAllPlayersLoaded);
	}
	IsScenarioRunning = false;
	Register_Crash_Result();
}


/// <summary>
/// The error to show to the player. NULL if there is none or it is written to the result file.
/// </summary>
char const * LauncherClass::Refusal(void) const
{
	return(RefusalText.empty() ? NULL : RefusalText.c_str());
}


bool LauncherClass::Has_Result_File(void) const
{
	return(!ResultPath.empty());
}


/// <summary>
/// Call this before the game closes. Only the first call writes the file.
/// </summary>
void LauncherClass::Write_Result(void)
{
	if (ResultPath.empty()) {
		return;
	}

	if (Result.Code == Launch::ResultCode::UNKNOWN) {
		if (IsPicture) {
			if (Headless::Exit_Code() == EXIT_SUCCESS) {
				Result.Code = Launch::ResultCode::OK;
				Result.OutputPath = Absolute_Path(MapPicture::Output_Path());
			} else {
				Result.Code = Launch::ResultCode::FAILED;
				Result.Message = *Headless::Failure() != '\0' ? Headless::Failure() : "The map picture could not be drawn.";
			}
		} else if (IsGameRequested && !IsStarted) {
			Result.Code = Launch::ResultCode::FAILED;
			Result.Message = "The game stopped before it set up the launch.";
		} else if (Result.Scenarios.empty()) {
			Result.Code = Launch::ResultCode::FAILED;
			Result.Message = "The game ended before its scenario started.";
		} else if (EndCode == Launch::ResultCode::START_MISMATCH) {
			Result.Code = EndCode;
			Result.Message = "The machines' start states differed, and the game ended before it started.";
		} else {
			Result.Code = Launch::ResultCode::OK;
		}
	}

	Launch::Bytes bytes;
	Launch::Encode(Result, bytes);
	std::error_code error;
	std::filesystem::create_directories(std::filesystem::path(ResultPath).parent_path(), error);
	// Another program never sees an incomplete result file.
	std::string const temporary = ResultPath + ".tmp";
	if (!Replace_File(ResultPath.c_str(), temporary.c_str(), bytes.data(), unsigned(bytes.size()))) {
		DebugString("[Launch] The result file %s could not be written.\n", ResultPath.c_str());
	}
	ResultPath.clear();
	Register_Crash_Result();
}
