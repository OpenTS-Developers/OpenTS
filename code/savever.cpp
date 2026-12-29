/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "savever.h"

#include "savefile.h"

#include "dbgprint.h"
#include "session.h"
#include "utf8.h"


SaveVersionInfo::SaveVersionInfo(void) :
	InternalVersion(0),
	Version(0),
	CampaignNumber(-1),
	ScenarioNumber(0),
	GameType(GAME_NORMAL)
{
	ScenarioDescription[0] = '\0';
	PlayerHouse[0] = '\0';
	ExecutableName[0] = '\0';

	StartTime.dwLowDateTime = 0;
	StartTime.dwHighDateTime = 0;

	PlayTime.dwLowDateTime = 0;
	PlayTime.dwHighDateTime = 0;

	LastSaveTime.dwLowDateTime = 0;
	LastSaveTime.dwHighDateTime = 0;

}


void SaveVersionInfo::Set_Version(int num)
{
	Version = num;
}


int SaveVersionInfo::Get_Version(void)
{
	return(Version);
}


void SaveVersionInfo::Set_Internal_Version(int num)
{
	InternalVersion = num;
}


int SaveVersionInfo::Get_Internal_Version(void)
{
	return(InternalVersion);
}


void SaveVersionInfo::Set_Scenario_Description(const char * desc)
{
	UTF8::Copy(ScenarioDescription, ARRAY_SIZE(ScenarioDescription), desc);
}


const char * SaveVersionInfo::Get_Scenario_Description(void)
{
	return(ScenarioDescription);
}


void SaveVersionInfo::Set_Player_House(const char * name)
{
	PlayerHouse[ARRAY_SIZE(PlayerHouse) - 1] = 0;
	strncpy(PlayerHouse, name, ARRAY_SIZE(PlayerHouse) - 1);
}


const char * SaveVersionInfo::Get_Player_House(void)
{
	return(PlayerHouse);
}


void SaveVersionInfo::Set_Campaign_Number(int num)
{
	CampaignNumber = num;
}


int SaveVersionInfo::Get_Campaign_Number(void)
{
	return(CampaignNumber);
}


void SaveVersionInfo::Set_Scenario_Number(int num)
{
	ScenarioNumber = num;
}


int SaveVersionInfo::Get_Scenario_Number(void)
{
	return(ScenarioNumber);
}


void SaveVersionInfo::Set_Executable_Name(const char * name)
{
	ExecutableName[sizeof(ExecutableName) - 1] = 0;
	strncpy(ExecutableName, name, sizeof(ExecutableName) - 1);
}


const char * SaveVersionInfo::Get_Executable_Name(void)
{
	return(ExecutableName);
}


void SaveVersionInfo::Set_Start_Time(FILETIME &time)
{
	StartTime = time;
}


FILETIME SaveVersionInfo::Get_Start_Time(void)
{
	return(StartTime);
}


void SaveVersionInfo::Set_Play_Time(FILETIME &time)
{
	PlayTime = time;
}


FILETIME SaveVersionInfo::Get_Play_Time(void)
{
	return(PlayTime);
}


void SaveVersionInfo::Set_Last_Time(FILETIME &time)
{
	LastSaveTime = time;
}


FILETIME SaveVersionInfo::Get_Last_Time(void)
{
	return(LastSaveTime);
}


void SaveVersionInfo::Set_Game_Type(int type)
{
	GameType = type;
}


int SaveVersionInfo::Get_Game_Type(void)
{
	return(GameType);
}


void SaveVersionInfo::Save(SaveFileClass & file) const
{
	file.Set_String(PIDSI_SCEN_DESCRIP, ScenarioDescription);
	file.Set_String(PIDSI_PLAYER_HOUSE, PlayerHouse);
	file.Set_Int(PIDSI_G_VERSION, Version);
	file.Set_Int(PIDSI_INTERNAL_VER, InternalVersion);
	file.Set_Time(PIDSI_G_START_TIME, StartTime);
	file.Set_Time(PIDSI_LAST_SAVE_TIME, LastSaveTime);
	file.Set_Time(PIDSI_G_PLAY_TIME, PlayTime);
	file.Set_String(PIDSI_EXEC_NAME, ExecutableName);
	file.Set_Int(PIDSI_SCENARIO_NUM, ScenarioNumber);
	file.Set_Int(PIDSI_CAMPAIGN_NUM, CampaignNumber);
	file.Set_Int(PIDSI_GAME_TYPE, GameType);
}


/// <summary>
/// Only returns false if the internal version is missing. Other missing fields keep their values.
/// </summary>
bool SaveVersionInfo::Load(SaveFileClass const & file)
{
	file.Get_String(PIDSI_SCEN_DESCRIP, ScenarioDescription, sizeof(ScenarioDescription));
	file.Get_String(PIDSI_PLAYER_HOUSE, PlayerHouse, sizeof(PlayerHouse));
	file.Get_Int(PIDSI_G_VERSION, &Version);
	file.Get_Time(PIDSI_G_START_TIME, &StartTime);
	file.Get_Time(PIDSI_LAST_SAVE_TIME, &LastSaveTime);
	file.Get_Time(PIDSI_G_PLAY_TIME, &PlayTime);
	file.Get_String(PIDSI_EXEC_NAME, ExecutableName, sizeof(ExecutableName));
	file.Get_Int(PIDSI_SCENARIO_NUM, &ScenarioNumber);
	file.Get_Int(PIDSI_CAMPAIGN_NUM, &CampaignNumber);
	file.Get_Int(PIDSI_GAME_TYPE, &GameType);

	return(file.Get_Int(PIDSI_INTERNAL_VER, &InternalVersion));
}
