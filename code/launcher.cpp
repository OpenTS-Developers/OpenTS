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
#include "launch/launchmessages.h"
#include "launcherapply.h"
#include "mapcapture.h"
#include "msgbox.h"
#include "scenario.h"
#include "session.h"
#include "spawner.h"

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

std::string RequestFile;
bool IsSpawnFileRequested = false;
char const * ConflictingSwitch = nullptr;
Launch::Message::Request Request;
bool IsGameRequested = false;
bool IsGameConsumed = false;
bool IsFromSpawnFile = false;
int SessionIdentity = 0;
bool IsHost = false;
bool IsCapture = false;
std::string RefusalText;

// Empty if no result is needed or it has already been written.
std::string ResultFile;
Launch::Message::Result Result;
bool IsScenarioOpen = false;
bool IsScenarioJoined = false;
// How the first scenario has ended.
Launch::ResultCode EndCode = Launch::ResultCode::RESULT_CODE_UNKNOWN;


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


// The launcher never sees an incomplete file.
bool Write_File_Whole(std::string const & path, Launch::Bytes const & bytes)
{
	std::error_code error;
	std::filesystem::path const folder = std::filesystem::path(path).parent_path();
	if (!folder.empty()) {
		std::filesystem::create_directories(folder, error);
	}

	std::string const temporary = path + ".tmp";
	return(Replace_File(path.c_str(), temporary.c_str(), bytes.data(), unsigned(bytes.size())));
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


// Prepares the result file that is written if the game crashes from now on.
void Register_Crash_Result(void)
{
	if (ResultFile.empty() || Result.Code != Launch::ResultCode::RESULT_CODE_UNKNOWN) {
		Exception_Register_Result(nullptr, nullptr, 0, 0);
		return;
	}

	Launch::Bytes bytes;
	Launch::Encode(Launch::Crash_Result(Result), bytes);
	if (!Exception_Register_Result(ResultFile.c_str(), bytes.data(), unsigned(bytes.size()), Launch::RESULT_CRASH_PATH_FIELD)) {
		DebugString("[Launch] A crash now writes no result file; the result or its path is too long.\n");
	}
}


// Always returns false.
bool Record_Refusal(Launch::ResultCode code, std::string const & text)
{
	DebugString("[Launch] Refusing the launch request: %s\n", text.c_str());
	Result.Code = code;
	Result.Message = text;
	if (ResultFile.empty()) {
		RefusalText = text;
	}
	Register_Crash_Result();
	return(false);
}


// Only call this when there is a window. Always returns false.
bool Refuse_In_Game(Launch::ResultCode code, std::string const & text)
{
	Record_Refusal(code, text);
	if (ResultFile.empty()) {
		WWMessageBox().Process(text.c_str(), TXT_OK);
	}
	return(false);
}


void Start_Capture(Launch::Message::Capture const & capture)
{
	IsCapture = true;
	if (!capture.DescriptionPath.empty()) {
		MapCapture::Request_Description(capture.DescriptionPath.c_str());
		return;
	}

	MapCapture::Request_Map(capture.MapPath.c_str());
	MapCapture::Request_Output(Launcher_File_Name(capture.OutPath.c_str()).c_str());
}

}


/// <summary>
/// True if a match or a saved game starts instead of the menu.
/// </summary>
bool Launch::Is_Game_Requested(void)
{
	return(IsSpawnFileRequested || IsGameRequested);
}


/// <summary>
/// Unlike Is_Game_Requested, this is also true for headless runs.
/// </summary>
bool Launch::Replaces_Menu(void)
{
	return(Is_Game_Requested() || Headless::Is_Active());
}


/// <summary>
/// True as soon as Prepare has been called.
/// </summary>
bool Launch::Is_Active(void)
{
	return(IsGameConsumed);
}


bool Launch::Is_From_Spawn_File(void)
{
	return(IsFromSpawnFile);
}


/// <summary>
/// Calculated from the settings of the game, so it is the same for all players. 0 for saved games.
/// </summary>
int Launch::Session_Identity(void)
{
	return(SessionIdentity);
}


/// <summary>
/// Sets the file from -LAUNCH=. Read_Request loads it.
/// </summary>
void Launch::Request_File(char const * path)
{
	RequestFile = path;
}


void Launch::Request_Spawn_File(void)
{
	IsSpawnFileRequested = true;
}


/// <summary>
/// Call this for each command line option that can't be used together with -LAUNCH=.
/// </summary>
void Launch::Note_Switch(char const * name)
{
	if (ConflictingSwitch == nullptr) {
		ConflictingSwitch = name;
	}
}


/// <summary>
/// Call this after the command line has been read. If it returns false, close the game. True if
/// there is no request.
/// </summary>
bool Launch::Read_Request(void)
{
	if (RequestFile.empty()) {
		return(true);
	}

	if (IsSpawnFileRequested) {
		Launch::Note_Switch("-SPAWN");
	}

	Launch::Bytes bytes;
	if (!Read_Request_File(RequestFile, bytes)) {
		return(Record_Refusal(Launch::ResultCode::RESULT_CODE_REFUSED,
			"The launch request " + RequestFile + " is missing or cannot be read."));
	}

	// Even a damaged request can have an ID and a result path.
	Launch::RequestFault const fault = Launch::Decode_Request(bytes, Request);
	Result.RequestId = Request.RequestId;
	if (!Request.ResultPath.empty()) {
		ResultFile = Launcher_File_Name(Request.ResultPath.c_str());
		DeleteFileA(ResultFile.c_str());
	}

	std::string refusal;
	if (!Launch::Judge_Request(fault, Request, ConflictingSwitch, refusal)) {
		return(Record_Refusal(Launch::ResultCode::RESULT_CODE_REFUSED, refusal));
	}

	if (std::holds_alternative<Launch::Message::Play>(Request.Verb) || std::holds_alternative<Launch::Message::Load>(Request.Verb)) {
		IsGameRequested = true;
	} else if (Launch::Message::Capture const * capture = std::get_if<Launch::Message::Capture>(&Request.Verb)) {
		Start_Capture(*capture);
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
bool Launch::Prepare(bool & gameloaded)
{
	if (!(IsSpawnFileRequested || IsGameRequested) || IsGameConsumed) {
		return(false);
	}
	IsGameConsumed = true;

	Prepare_Side_Roster();

	std::string fault;
	std::optional<Spawner::Config> spawn_file;
	if (IsSpawnFileRequested) {
		bool const read = Spawner::Read_Request(Request, spawn_file, fault);
		IsFromSpawnFile = spawn_file.has_value();
		if (!read) {
			return(Refuse_In_Game(Launch::ResultCode::RESULT_CODE_REFUSED, fault));
		}
	}

	Launch::FaultSite site;
	auto const refuse = [&](void) {
		return(Refuse_In_Game(Launch::ResultCode::RESULT_CODE_REFUSED, spawn_file ? spawn_file->Describe_Fault(site, fault) : fault));
	};

	if (Launch::Message::Load const * load = std::get_if<Launch::Message::Load>(&Request.Verb)) {
		if (!Launch::Judge_Load(*load, fault, &site)) {
			return(refuse());
		}
		if (!Launch::Apply_Load(*load, gameloaded, fault)) {
			return(Refuse_In_Game(Launch::ResultCode::RESULT_CODE_FAILED, fault));
		}
		IsHost = load->Session.Host;

		DebugString("[Launch] Resuming %s.\n", load->Save.c_str());
		Launch::Scenario_Started();
		return(true);
	}

	Launch::Message::Play const & play = std::get<Launch::Message::Play>(Request.Verb);
	Launch::Game game;
	Launch::Machine machine;
	if (!game.From_Message(play.Game, Launch::Limits(), fault, &site) || !machine.From_Request(play, game, fault, &site)) {
		return(refuse());
	}
	if (!Launch::Apply(game, machine, fault)) {
		return(Refuse_In_Game(Launch::ResultCode::RESULT_CODE_REFUSED, fault));
	}
	IsHost = machine.Host;
	SessionIdentity = Identity_Of(game);

	DebugString("[Launch] Launching %s with session identity %08x.\n", Scen->ScenarioName, SessionIdentity);

	if (Session.Type == GAME_INTERNET && !Launch::Wire_Network(machine, fault)) {
		return(Refuse_In_Game(Launch::ResultCode::RESULT_CODE_FAILED, fault));
	}

	return(true);
}


void Launch::Announce_Master(void)
{
	if (IsGameConsumed && IsHost && Session.Type == GAME_INTERNET) {
		Session.Announce_Master();
	}
}


/// <summary>
/// Adds the scenario to the result file. Call Scenario_Ended when it is over.
/// </summary>
void Launch::Scenario_Started(void)
{
	if (ResultFile.empty() || !IsGameConsumed) {
		return;
	}

	Launch::Scenario_Ended(Launch::ScenarioEnd::LEFT);
	Result.Scenarios.push_back(Launch::Scenario_Result(Scen->ScenarioName));
	IsScenarioOpen = true;
	IsScenarioJoined = false;
	Register_Crash_Result();
}


/// <summary>
/// Call this when all players have finished loading.
/// </summary>
void Launch::Scenario_Joined(void)
{
	IsScenarioJoined = true;
}


/// <summary>
/// Only the first call after Scenario_Started has an effect.
/// </summary>
void Launch::Scenario_Ended(Launch::ScenarioEnd end)
{
	if (!IsScenarioOpen || Result.Scenarios.empty()) {
		return;
	}

	Launch::Close_Scenario(Result.Scenarios.back(), end, IsScenarioJoined, PlayerPtr != NULL && PlayerPtr->IsObserver, std::uint32_t(Frame));
	if (EndCode == Launch::ResultCode::RESULT_CODE_UNKNOWN) {
		EndCode = Launch::Scenario_End_Code(end, IsScenarioJoined);
	}
	IsScenarioOpen = false;
	Register_Crash_Result();
}


/// <summary>
/// The error to show to the player. NULL if there is none or it is written to the result file.
/// </summary>
char const * Launch::Refusal(void)
{
	return(RefusalText.empty() ? NULL : RefusalText.c_str());
}


bool Launch::Has_Result_File(void)
{
	return(!ResultFile.empty());
}


/// <summary>
/// Call this before the game closes. Only the first call writes the file.
/// </summary>
void Launch::Write_Result(void)
{
	if (ResultFile.empty()) {
		return;
	}

	if (Result.Code == Launch::ResultCode::RESULT_CODE_UNKNOWN) {
		if (IsCapture) {
			if (Headless::Exit_Code() == EXIT_SUCCESS) {
				Result.Code = Launch::ResultCode::RESULT_CODE_OK;
				Result.OutputPath = Absolute_Path(MapCapture::Output_Path());
			} else {
				Result.Code = Launch::ResultCode::RESULT_CODE_FAILED;
				Result.Message = *Headless::Failure() != '\0' ? Headless::Failure() : "The capture failed.";
			}
		} else if (IsGameRequested && !IsGameConsumed) {
			Result.Code = Launch::ResultCode::RESULT_CODE_FAILED;
			Result.Message = "The game stopped before it set up the launch.";
		} else if (Result.Scenarios.empty()) {
			Result.Code = Launch::ResultCode::RESULT_CODE_FAILED;
			Result.Message = "The game ended before its scenario started.";
		} else if (EndCode == Launch::ResultCode::RESULT_CODE_START_MISMATCH) {
			Result.Code = EndCode;
			Result.Message = "The machines' start states differed, and the game ended before it started.";
		} else {
			Result.Code = Launch::ResultCode::RESULT_CODE_OK;
		}
	}

	Launch::Bytes bytes;
	Launch::Encode(Result, bytes);
	if (!Write_File_Whole(ResultFile, bytes)) {
		DebugString("[Launch] The result file %s could not be written.\n", ResultFile.c_str());
	}
	ResultFile.clear();
	Register_Crash_Result();
}
