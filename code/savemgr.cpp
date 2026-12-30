/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "savemgr.h"

#include "_map.h"
#include "_rules.h"
#include "_ui.h"
#include "_wsproto.h"
#include "ccfile.h"
#include "data.h"
#include "dbgprint.h"
#include "gamedirs.h"
#include "globals.h"
#include "ipxmgr.h"
#include "language/language.h"
#include "launch/launcher.h"
#include "loaddlg.h"
#include "msgbox.h"
#include "netdlg.h"
#include "netglobal.h"
#include "rawfile.h"
#include "rules.h"
#include "saveload.h"
#include "savever.h"
#include "scenario.h"
#include "session.h"
#include "stimer.h"
#include "ui/screens/waitbox/uiwaitbox.h"
#include "ui/uienginehost.h"
#include "ui/uishell.h"
#include "wsproto.h"

#include "dialog.hh"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <string>
#include <thread>
#include <vector>


static AutosaveClass::KindType Single_Player_Kind(void)
{
	return(Session.Type == GAME_NORMAL ? AutosaveClass::KindType::Campaign : AutosaveClass::KindType::Skirmish);
}


// ID of the "autosaving" message, which the result of the save replaces. Other messages use 0.
static constexpr int SAVE_ANNOUNCEMENT_ID = -1;


void SaveManagerClass::Service(void)
{
	Autosave_Service();
	Quick_Save_Service();
	Process_Pending_Save_Game();
	Post_Pending_Notice();
	Process_Pending_Load_Game();
}


static int Save_Message_Timeout(void)
{
	return(int(Rule->MessageDelay * TICKS_PER_MINUTE));
}


static void Add_Save_Message(int id, int text)
{
	Session.Messages.Add_Message(NULL, id, Fetch_String(text), PlayerPtr->Scheme,
		TextPrintType(TPF_6PT_GRAD|TPF_USE_GRAD_PAL|TPF_FULLSHADOW), Save_Message_Timeout());
	Map.Flag_To_Redraw();
}


void SaveManagerClass::Post_Save_Notice(int text)
{
	Add_Save_Message(0, text);
}


/// <summary>
/// In multiplayer, true only means that the request was accepted.
/// </summary>
bool SaveManagerClass::Request_Save_Game(char const * file_name, char const * descr, bool quiet,
	NoticeType notice)
{
	if (file_name == NULL || descr == NULL) return(false);

	if (!ScenarioActive) {
		DebugString("Ignoring save request because no scenario is active\n");
		Record_Save_Outcome(notice, false);
		return(false);
	}

	if (Session.Type == GAME_NORMAL || Session.Type == GAME_SKIRMISH) {
		bool saved = Save_Game(file_name, descr);
		Record_Save_Outcome(notice, saved);
		return(saved);
	}

	if (!MultiplayerSavingAllowed) {
		DebugString("Ignoring multiplayer save request because a player has left this match\n");
		Record_Save_Outcome(notice, false);
		return(false);
	}

	if (MultiplayerLoad.Is_Pending()) {
		DebugString("Ignoring multiplayer save request because a load is pending\n");
		Record_Save_Outcome(notice, false);
		return(false);
	}

	if (MultiplayerSavePending) {
		DebugString("Coalescing duplicate multiplayer save request\n");
		return(true);
	}

	PendingSaveFileName = file_name;
	PendingSaveDescription = descr;
	MultiplayerSaveQuiet = quiet;
	PendingSaveNotice = notice;
	MultiplayerSavePending = true;
	return(true);
}


void SaveManagerClass::Process_Pending_Save_Game(void)
{
	if (!MultiplayerSavePending) return;

	std::string file_name;
	std::string description;
	file_name.swap(PendingSaveFileName);
	description.swap(PendingSaveDescription);
	bool quiet = MultiplayerSaveQuiet;
	NoticeType notice = PendingSaveNotice;
	MultiplayerSavePending = false;
	MultiplayerSaveQuiet = false;
	PendingSaveNotice = NoticeType::None;

	if (MultiplayerSavingAllowed) {
		UIWaitBoxClass box;
		if (!quiet) {
			box.Show(Fetch_String(TXT_SAVING_GAME));
		}
		bool saved = Save_Game(file_name.c_str(), description.c_str());
		box.Hide();
		Record_Save_Outcome(notice, saved);
		if (saved && SpawnCopyPending) {
			Write_Spawn_Copy();
		}
	}
}


void SaveManagerClass::Record_Save_Outcome(NoticeType notice, bool saved)
{
	if (notice == NoticeType::None) return;

	OutcomeNotice = notice;
	OutcomeSaved = saved;
}


void SaveManagerClass::Post_Pending_Notice(void)
{
	if (OutcomeNotice == NoticeType::None) return;

	NoticeType notice = OutcomeNotice;
	bool saved = OutcomeSaved;
	OutcomeNotice = NoticeType::None;
	OutcomeSaved = false;

	if (!ScenarioActive || PlayerPtr == NULL) return;

	if (notice == NoticeType::Requested) {
		Post_Save_Notice(saved ? TXT_GAME_SAVED : TXT_SAVE_FAILED);
		return;
	}

	int text = saved ? TXT_GAME_AUTO_SAVED : TXT_AUTOSAVE_FAILED;
	if (Session.Messages.Replace_Message(SAVE_ANNOUNCEMENT_ID, 0, Fetch_String(text), Save_Message_Timeout())) {
		Map.Flag_To_Redraw();
		return;
	}
	if (!saved) {
		Post_Save_Notice(text);
	}
}


void SaveManagerClass::Reset_Multiplayer_Save_State(void)
{
	MultiplayerSavingAllowed = true;
	MultiplayerSavePending = false;
	PendingSaveFileName.clear();
	PendingSaveDescription.clear();
	PendingSaveNotice = NoticeType::None;
	QuickSaveRequested = false;
	OutcomeNotice = NoticeType::None;
	OutcomeSaved = false;
}


/// <summary>
/// Drops a pending save. Saving stays off until Reset_Multiplayer_Save_State.
/// </summary>
void SaveManagerClass::Disable_Multiplayer_Saving(void)
{
	MultiplayerSavingAllowed = false;
	MultiplayerSavePending = false;
	PendingSaveFileName.clear();
	PendingSaveDescription.clear();
	PendingSaveNotice = NoticeType::None;
}


bool SaveManagerClass::Is_Multiplayer_Saving_Allowed(void) const
{
	return(MultiplayerSavingAllowed);
}


void SaveManagerClass::Autosave_Service(void)
{
	// The autosaves of a replay would overwrite those of the player.
	if (Session.Is_Replay()) {
		return;
	}

	bool single = Session.Type == GAME_NORMAL || Session.Type == GAME_SKIRMISH;

	if (!single && (!MultiplayerSavingAllowed || MultiplayerLoad.Is_Pending())) return;

	if (Autosave.Take_Armed()) {
		Autosave.Schedule(Frame);

		if (single) {
			AutosaveClass::KindType kind = Single_Player_Kind();
			int slot = Autosave.Advance(kind);

			char buffer[512];
			std::snprintf(buffer, sizeof(buffer), Fetch_String(TXT_AUTOSAVE_DESCRIPTION), slot + 1, Scen->Description);

			Request_Save_Game(AutosaveClass::File_Name(kind, slot).c_str(), buffer, true, NoticeType::Automatic);
		} else {
			Request_Multiplayer_Save(Fetch_String(TXT_AUTOSAVE_MULTIPLAYER), true, NoticeType::Automatic);
		}
		return;
	}

	// In multiplayer, all players need the same interval, so it has to come from a launch file.
	if ((single || Launcher.Has_Started()) && Autosave.Is_Due(Frame)) {
		// Save on the next call, so that the message is drawn first.
		Autosave.Arm();
		Add_Save_Message(SAVE_ANNOUNCEMENT_ID, TXT_AUTOSAVING);
	}
}


void SaveManagerClass::Request_Quick_Save(void)
{
	QuickSaveRequested = true;
}


void SaveManagerClass::Quick_Save_Service(void)
{
	if (!QuickSaveRequested) return;
	QuickSaveRequested = false;

	if (!ScenarioActive) return;
	if (Session.Type != GAME_NORMAL && Session.Type != GAME_SKIRMISH) return;

	char description[512];
	std::snprintf(description, sizeof(description), Fetch_String(TXT_QUICKSAVE_DESCRIPTION), Scen->Description);

	UIWaitBoxClass box;
	box.Show(Fetch_String(TXT_SAVING_GAME));
	Request_Save_Game(Quick_Save_File_Name(Single_Player_Kind()).c_str(), description, false,
		NoticeType::Requested);
	box.Hide();
}


int SaveManagerClass::Next_Multiplayer_Save_Slot(void)
{
	for (int slot = 0; slot < MULTIPLAYER_SAVE_SLOTS; slot++) {
		std::string path = Saved_Game_Name(Multiplayer_Save_File_Name(slot).c_str());
		if (GetFileAttributesA(path.c_str()) == INVALID_FILE_ATTRIBUTES) {
			return(slot);
		}
	}
	// All slots are used, so overwrite the last one.
	return(MULTIPLAYER_SAVE_SLOTS - 1);
}


bool SaveManagerClass::Request_Multiplayer_Save(char const * descr, bool quiet, NoticeType notice)
{
	return(Request_Save_Game(Multiplayer_Save_File_Name(Next_Multiplayer_Save_Slot()).c_str(), descr, quiet,
		notice));
}


/// <summary>
/// Deletes all multiplayer saves of the previous match, unless this match continues one of them.
/// </summary>
void SaveManagerClass::Multiplayer_Saves_Begin_Match(bool resumed)
{
	if (resumed) {
		return;
	}

	int removed = 0;
	for (int slot = 0; slot < MULTIPLAYER_SAVE_SLOTS; slot++) {
		std::string path = Saved_Game_Name(Multiplayer_Save_File_Name(slot).c_str());
		if (DeleteFileA(path.c_str())) {
			removed++;
		}
	}
	if (removed > 0) {
		DebugString("Removed %d multiplayer saves of a previous match\n", removed);
	}
	if (DeleteFileA(Saved_Game_Name("spawnSG.ini").c_str())) {
		DebugString("Removed the launch-file copy of a previous match\n");
	}

	SpawnCopyPending = Launcher.Is_From_Spawn_INI();
}


void SaveManagerClass::Write_Spawn_Copy(void)
{
	CCFileClass source("SPAWN.INI");
	if (!source.Is_Available() || !source.Open(FileClass::READ)) {
		DebugString("Couldn't read SPAWN.INI for spawnSG.ini\n");
		return;
	}
	int size = source.Size();
	std::vector<char> bytes(size > 0 ? size : 0);
	bool read = size > 0 && source.Read(bytes.data(), size) == size;
	source.Close();
	if (!read) {
		DebugString("Couldn't read SPAWN.INI for spawnSG.ini\n");
		return;
	}

	// Keep this string, because the file object only stores a pointer to it.
	std::string copy_path = Saved_Game_Name("spawnSG.ini");
	RawFileClass copy(copy_path.c_str());
	bool written = copy.Open(FileClass::WRITE) && copy.Write(bytes.data(), size) == size;
	copy.Close();
	DebugString(written ? "Wrote spawnSG.ini next to the multiplayer saves\n" : "Couldn't write spawnSG.ini\n");
	if (written) {
		SpawnCopyPending = false;
	}
}


bool SaveManagerClass::Multiplayer_Load_Is_Allowed(void) const
{
	return(Session.Is_Network_Game() && Session.Am_I_Master() && !MultiplayerLoad.Is_Pending());
}


bool SaveManagerClass::Multiplayer_Load_Prompt(void)
{
	if (!Multiplayer_Load_Is_Allowed()) {
		return(false);
	}

	MultiplayerLoadOptionsClass list;
	return(list.Load() && Multiplayer_Load_Request(Multiplayer_Save_Slot(list.Picked_File())));
}


/// <summary>
/// Tells the other players to load the save too. True only means that the countdown has started.
/// </summary>
bool SaveManagerClass::Multiplayer_Load_Request(int slot)
{
	if (!MultiplayerLoadClass::Slot_Is_Valid(slot) || !Multiplayer_Load_Is_Allowed()) {
		return(false);
	}

	std::string file_name = Multiplayer_Save_File_Name(slot);
	SaveVersionInfo info;
	if (!Get_Savefile_Info(file_name.c_str(), &info) || info.Get_Internal_Version() != ExpectedGameVersion
		|| (GameType)info.Get_Game_Type() != Session.Type) {
		DebugString("Refusing to request the multiplayer save %s\n", file_name.c_str());
		return(false);
	}

	if (!MultiplayerLoad.Schedule(slot, Monotonic_Milliseconds())) {
		return(false);
	}
	DebugString("Asking every machine to load %s\n", file_name.c_str());

	GlobalPacketType packet;
	NetGlobal::Initialize_Packet(packet, NET_LOAD_GAME);
	std::snprintf(packet.Name, sizeof(packet.Name), "%s", Session.Players[0]->Name);
	packet.LoadGame.Slot = (unsigned short)slot;

	for (int index = 1; index < Session.Players.Count(); index++) {
		Ipx.Send_Global_Message(&packet, sizeof(packet), 1, &Session.Players[index]->Address);
		Ipx.Service();
	}
	return(true);
}


void SaveManagerClass::Multiplayer_Load_Receive(int slot)
{
	if (!Session.Is_Network_Game()) {
		DebugString("Ignoring a load request outside a network game\n");
		return;
	}

	if (MultiplayerLoad.Is_Pending()) {
		DebugString("Ignoring a load request while slot %d is pending\n", MultiplayerLoad.Slot());
		return;
	}

	if (MultiplayerLoad.Schedule(slot, Monotonic_Milliseconds())) {
		DebugString("The master asked every machine to load %s\n", Multiplayer_Save_File_Name(slot).c_str());
	}
}


bool SaveManagerClass::Multiplayer_Load_Is_Pending(void) const
{
	return(MultiplayerLoad.Is_Pending());
}


bool SaveManagerClass::Multiplayer_Load_Is_In_Progress(void) const
{
	return(MultiplayerLoadInProgress);
}


void SaveManagerClass::Multiplayer_Load_Unseat(int index)
{
	if (index <= 0 || index >= Session.Players.Count()) {
		return;
	}

	NodeNameType * seat = Session.Players[index];
	DebugString("%s signed off during the load; dropping the seat\n", seat->Name);
	Session.Players.Delete(seat);
	delete seat;
	Session.NumPlayers--;
}


bool SaveManagerClass::Perform_Multiplayer_Load(char const * file_name)
{
	DebugString("Loading %s in place of the running match\n", file_name);

	// Packets from before the load are no longer valid.
	if (PacketTransport != NULL) {
		PacketTransport->Discard_In_Buffers();
		PacketTransport->Discard_Out_Buffers();
	}
	while (Ipx.Num_Connections() > 0) {
		Ipx.Delete_Connection(Ipx.Connection_ID(0));
	}
	DoList.clear();
	OutList.clear();

	Session.LoadGame = true;
	MultiplayerLoadInProgress = true;
	bool const loaded = LoadOptionsClass().Load_File(file_name);
	MultiplayerLoadInProgress = false;
	if (!loaded) {
		return(false);
	}
	if (!Reconcile_Players()) {
		return(false);
	}

	if (PacketTransport != NULL) {
		PacketTransport->Discard_In_Buffers();
		PacketTransport->Discard_Out_Buffers();
	}
	if (!Session.Create_Connections()) {
		return(false);
	}
	Ipx.Set_Timing(std::max<unsigned>(TIMER_SECOND, Ipx.Global_Response_Time() + 2), (unsigned int)-1, 10 * TIMER_SECOND);
	Launcher.Announce_Master();

	Reset_Multiplayer_Save_State();
	Restore_Scenario_Input_Lock();
	Map.Flag_To_Redraw(GS_REDRAW_ALL);
	return(true);
}


void SaveManagerClass::Process_Pending_Load_Game(void)
{
	if (!MultiplayerLoad.Is_Pending()) {
		return;
	}

	DoList.clear();
	OutList.clear();

	Session.Suspended++;
	TacticalActive = false;

	UIWaitBoxClass box;
	box.Show(Fetch_String(TXT_LOADING_SAVED_GAME));

	int shown = -1;
	while (!MultiplayerLoad.Is_Due(Monotonic_Milliseconds())) {
		int seconds = MultiplayerLoad.Seconds_Left(Monotonic_Milliseconds());
		if (box.Is_Shown() && seconds != shown) {
			shown = seconds;
			char buffer[128];
			std::snprintf(buffer, sizeof(buffer),
				Fetch_String(seconds == 1 ? TXT_LOADING_IN_SECOND : TXT_LOADING_IN_SECONDS), seconds);
			box.Set_Text(buffer);
		}
		UI_Service_Game();
		UIShell.Tick();
		std::this_thread::sleep_for(std::chrono::milliseconds(10));
	}

	box.Hide();
	Session.Suspended--;
	TacticalActive = true;

	std::string file_name = Multiplayer_Save_File_Name(MultiplayerLoad.Slot());
	MultiplayerLoad.Clear();

	if (!Perform_Multiplayer_Load(file_name.c_str())) {
		DebugString("The multiplayer load of %s failed; leaving the match\n", file_name.c_str());
		Session.LoadGame = false;
		Sign_Off_Match();
		Session.Suspended++;
		WWMessageBox().Process(TXT_ERROR_LOADING_GAME, TXT_OK);
		Session.Suspended--;
		GameActive = false;
	}
}
