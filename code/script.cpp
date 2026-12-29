/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "script.h"

#include "_script.h"
#include "ccini.h"
#include "crc.h"
#include "findmake.h"
#include "globals.h"
#include "savestream.h"
#include "sun.h"
#include "swizzle.h"
#include "tracker.h"
#include "trim.h"
#include "vector.h"

#include <cstdio>

ScriptClass::ScriptClass(ScriptTypeClass *type):
	Class(type),
	CurrentLineNumber(-1)
{
	Scripts.Add(this);
}


ScriptClass::~ScriptClass(void)
{
	Detach_This_From_All(this, true);
	Scripts.Delete(this);
}


void ScriptClass::Compute_CRC(CRCEngine &crc) const
{
	BASECLASS::Compute_CRC(crc);
	if (Class != NULL) crc(Class->HeapID);
	crc(CurrentLineNumber);
}


TeamMissionClass ScriptClass::Get_Current_Mission(void)
{
	if (CurrentLineNumber == -1) {
		return(TeamMissionClass(TMISSION_NONE, 0));
	}

	return(Class->MissionList[CurrentLineNumber]);
}


TeamMissionClass ScriptClass::Get_Next_Mission(void)
{
	if (CurrentLineNumber + 1 >= Class->MissionCount) {
		return(TeamMissionClass(TMISSION_NONE, 0));
	}

	return(Class->MissionList[CurrentLineNumber + 1]);
}


/// <summary>
/// Call Next_Mission to start again with the first mission.
/// </summary>
bool ScriptClass::Stop_Script(void)
{
	CurrentLineNumber = -1;
	return(true);
}


bool ScriptClass::Set_Line(int linenum)
{
	CurrentLineNumber = linenum;
	return(true);
}


bool ScriptClass::Next_Mission(void)
{
	CurrentLineNumber++;
	return(Has_Missions_Remaining());
}


bool ScriptClass::Has_Missions_Remaining(void)
{
	return((unsigned)CurrentLineNumber < (unsigned)Class->MissionCount);
}


ClassID ScriptClass::Class_ID(void) const
{
	return(ClassID_ScriptClass);
}


void ScriptClass::Serialize(SaveStreamClass & stream)
{
	BASECLASS::Serialize(stream);

	stream.Serialize(Class);
	stream.Serialize(CurrentLineNumber);
}


ScriptTypeClass::ScriptTypeClass(char const *name) :
	BASECLASS(name),
	Scope(SCOPE_LOCAL),
	MissionCount(0)
{
	ScriptTypes.Add(this);
	HeapID = ScriptTypes.ID(this);
}


ScriptTypeClass::~ScriptTypeClass(void)
{
	Detach_This_From_All(this, true);
	ScriptTypes.Delete(this);
}


bool ScriptTypeClass::Write_INI(CCINIClass & ini) const
{
	if (BASECLASS::Write_INI(ini)) {
		char buf[128];
		char entry[16];

		for (int index = 0; index < MAX_TEAM_MISSIONS; index++) {
			TeamMissionClass tmission;

			sprintf(entry, "%d", index);
			strtrim(entry);
			if (index < MissionCount) {
				MissionList[index].Build_INI_Entry(buf);
				ini.Put_String(Name(), entry, buf);
			} else {
				ini.Clear(Name(), entry);
			}
		}
		return(true);
	}
	return(false);
}


bool ScriptTypeClass::Read_INI(CCINIClass const & ini)
{
	if (BASECLASS::Read_INI(ini)) {
		char buf[128];
		char entry[16];

		MissionCount = 0;

		for (int index = 0; index < MAX_TEAM_MISSIONS; index++) {
			TeamMissionClass tmission;

			sprintf(entry, "%d", index);
			strtrim(entry);

			if (ini.Get_String(Name(), entry, "", buf, sizeof(buf)) > 0) {
				tmission.Fill_In(buf);
				if (MissionCount < MAX_TEAM_MISSIONS) {
					MissionList[MissionCount] = tmission;
					MissionCount++;
				}
			}
		}
		return(true);
	}
	return(false);
}


void ScriptTypeClass::Read_All(CCINIClass const & ini, INIScopeType scope)
{
	int len = ini.Entry_Count("ScriptTypes");
	for (int index = 0; index < len; index++) {
		char const * entry = ini.Get_Entry("ScriptTypes", index);
		assert(entry != NULL);
		char name[24];
		if (ini.Get_String("ScriptTypes", entry, "", name, sizeof(name)) <= 0) {
			continue;
		}

		ScriptTypeClass * script = Find_Or_Make(name);
		assert(script != NULL);
		script->Read_INI(ini);
		script->Scope = scope;
	}
}


// Not implemented.
void ScriptTypeClass::Write_All(CCINIClass & ini, INIScopeType scope)
{
}


ScriptTypeClass * ScriptTypeClass::From_Name(char const * name)
{
	if (name != NULL) {
		for (int index = 0; index < ScriptTypes.Count(); index++) {
			if (stricmp(name, ScriptTypes[index]->IniName) == 0 || stricmp(name, ScriptTypes[index]->GivenName) == 0) {
				return(ScriptTypes[index]);
			}
		}
	}
	return(NULL);
}


ScriptTypeClass * ScriptTypeClass::From_Given_Name(char const * name)
{
	if (name != NULL) {
		for (int index = 0; index < ScriptTypes.Count(); index++) {
			if (stricmp(name, ScriptTypes[index]->GivenName) == 0) {
				return(ScriptTypes[index]);
			}
		}
	}
	return(NULL);
}


ScriptTypeClass * ScriptTypeClass::Find_Or_Make(char const * name)
{
	return(TFind_Or_Make<ScriptTypeClass>(name, ScriptTypes));
}


ClassID ScriptTypeClass::Class_ID(void) const
{
	return(ClassID_ScriptTypeClass);
}


void ScriptTypeClass::Serialize(SaveStreamClass & stream)
{
	BASECLASS::Serialize(stream);

	stream.Serialize(HeapID);
	stream.Serialize(Scope);
	stream.Serialize(MissionCount);
	stream.Serialize(MissionList);
}


void ScriptTypeClass::Compute_CRC(CRCEngine & crc) const
{
	BASECLASS::Compute_CRC(crc);

	crc(MissionCount);

	for (int index = 0; index < MissionCount; index++) {
		crc((int)MissionList[index].Mission);
		crc(MissionList[index].Data.Value);
	}
}
