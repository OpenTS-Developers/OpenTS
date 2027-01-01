/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "win.h"

class SaveFileClass;

// The numbers are stored in the saves, so don't change them.
enum {
	PIDSI_SCEN_DESCRIP = 2,
	PIDSI_PLAYER_HOUSE = 3,
	PIDSI_PLAYER_NAME1 = 4,	// Unused.
	PIDSI_PLAYER_NAME2 = 8,	// Unused.
	PIDSI_G_VERSION = 9,
	PIDSI_G_PLAY_TIME = 10,
	PIDSI_G_START_TIME = 12,
	PIDSI_LAST_SAVE_TIME = 13,
	PIDSI_INTERNAL_VER = 16,
	PIDSI_EXEC_NAME = 18,

	PIDSI_SCENARIO_NUM = 100,
	PIDSI_CAMPAIGN_NUM,
	PIDSI_GAME_TYPE,
};

class SaveVersionInfo
{
	public:
		SaveVersionInfo(void);

		void Set_Version(int num);
		int Get_Version(void);

		void Set_Internal_Version(int num);
		int Get_Internal_Version(void);

		void Set_Scenario_Description(const char * desc);
		const char * Get_Scenario_Description(void);

		void Set_Player_House(const char * name);
		const char * Get_Player_House(void);

		void Set_Campaign_Number(int num);
		int Get_Campaign_Number(void);

		void Set_Scenario_Number(int num);
		int Get_Scenario_Number(void);

		void Set_Executable_Name(const char * name);
		const char * Get_Executable_Name(void);

		void Set_Start_Time(FILETIME &time);
		FILETIME Get_Start_Time(void);

		void Set_Play_Time(FILETIME &time);
		FILETIME Get_Play_Time(void);

		void Set_Last_Time(FILETIME &time);
		FILETIME Get_Last_Time(void);

		void Set_Game_Type(int id);
		int Get_Game_Type(void);

		void Save(SaveFileClass & file) const;
		bool Load(SaveFileClass const & file);

	private:
		int InternalVersion;

		int Version;

		char ScenarioDescription[128];

		char PlayerHouse[64];

		int CampaignNumber;
		int ScenarioNumber;

		char ExecutableName[260];

		// All three are the time of the save.
		FILETIME StartTime;
		FILETIME PlayTime;
		FILETIME LastSaveTime;

		int GameType;
};
