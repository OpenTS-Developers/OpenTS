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

#include "cdfile.h"
#include "dbgprint.h"
#include "gamedirs.h"
#include "globals.h"
#include "launch/gamelaunch.h"
#include "rawfile.h"
#include "replay/replayrecorder.h"
#include "scenario.h"
#include "session.h"

#include <memory>
#include <string>

// Recording launched games.


namespace {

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
/// Does nothing if the match isn't being recorded.
/// </summary>
/// <param name="completed">False if the game was neither won nor lost.</param>
void LauncherClass::Finish_Recording(bool completed)
{
	Replay::WriteResult const result = ReplayRecorder.Finish(completed);
	// STATE means that nothing was being recorded.
	if (result != Replay::WriteResult::OK && result != Replay::WriteResult::STATE) {
		Set_Recording_Result(std::string(), Launch::NotRecorded::WRITE_FAILED);
	}
}
