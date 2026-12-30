/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "autosave.h"
#include "mpload.h"

#include <string>

class SaveManagerClass
{
	public:

		enum class NoticeType {
			None,
			Requested,
			Automatic,
		};

		AutosaveClass Autosave;
		MultiplayerLoadClass MultiplayerLoad;

		bool Request_Save_Game(char const * file_name, char const * descr, bool quiet, NoticeType notice);
		void Request_Quick_Save(void);
		bool Request_Multiplayer_Save(char const * descr, bool quiet, NoticeType notice);
		void Post_Save_Notice(int text);

		void Reset_Multiplayer_Save_State(void);
		void Disable_Multiplayer_Saving(void);
		bool Is_Multiplayer_Saving_Allowed(void) const;
		void Multiplayer_Saves_Begin_Match(bool resumed);

		bool Multiplayer_Load_Is_Allowed(void) const;
		bool Multiplayer_Load_Prompt(void);
		bool Multiplayer_Load_Request(int slot);
		void Multiplayer_Load_Receive(int slot);
		bool Multiplayer_Load_Is_Pending(void) const;
		bool Multiplayer_Load_Is_In_Progress(void) const;
		void Multiplayer_Load_Unseat(int index);

		void Service(void);

	private:

		void Autosave_Service(void);
		void Quick_Save_Service(void);
		void Process_Pending_Save_Game(void);
		void Record_Save_Outcome(NoticeType notice, bool saved);
		void Post_Pending_Notice(void);
		void Process_Pending_Load_Game(void);
		bool Perform_Multiplayer_Load(char const * file_name);
		int Next_Multiplayer_Save_Slot(void);
		void Write_Spawn_Copy(void);

		bool MultiplayerSavingAllowed = true;
		bool MultiplayerSavePending = false;
		bool MultiplayerSaveQuiet = false;
		bool MultiplayerLoadInProgress = false;
		bool SpawnCopyPending = false;	// Copy SPAWN.INI to spawnSG.ini after the next save.
		std::string PendingSaveFileName;
		std::string PendingSaveDescription;
		NoticeType PendingSaveNotice = NoticeType::None;
		bool QuickSaveRequested = false;

		NoticeType OutcomeNotice = NoticeType::None;
		bool OutcomeSaved = false;
};

extern SaveManagerClass SaveManager;
