/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2025 Electronic Arts Inc.
 * Copyright 2026 OpenTS contributors
 *
 * Contains material derived from Electronic Arts source code.
 * Modified by OpenTS contributors, 2026.
 * EA's GPLv3 Section 7 additional terms and supplemental warranty
 * disclaimers apply; see LICENSE.md.
 ******************************************************************************/

#include "always.h"

#include "taskforc.h"

#include "ahtoi.h"
#include "ccini.h"
#include "findmake.h"
#include "globals.h"
#include "savestream.h"
#include "sun.h"
#include "swizzle.h"
#include "techtype.h"
#include "tracker.h"
#include "trim.h"
#include "vector.h"

#include <cstdio>


TaskForceClass::TaskForceClass(char const *name) :
	BASECLASS(name),
	Group(-1),
	ClassCount(0),
	Scope(SCOPE_LOCAL)
{
	TaskForces.Add(this);

	for (int i = 0; i < MAX_TEAM_CLASSCOUNT; i++) {
		Members[i] = EnlistedMemberClass(0,NULL);
	}
}


TaskForceClass::~TaskForceClass(void)
{
	Detach_This_From_All(this, true);
	TaskForces.Delete(this);
}


TaskForceClass::TaskForceClass(TaskForceClass const & that) :
	BASECLASS(that)
{
	Group = that.Group;
	ClassCount = that.ClassCount;
	Scope = that.Scope;

	for (int i = 0; i < ClassCount; i++) {
		Members[i] = that.Members[i];
	}
}


TaskForceClass TaskForceClass::operator=(TaskForceClass const & that)
{
	if (this != &that) {
		Group = that.Group;
		ClassCount = that.ClassCount;
		Scope = that.Scope;

		for (int i = 0; i < ClassCount; i++) {
			Members[i] = that.Members[i];
		}
	}
	return(*this);
}


int TaskForceClass::Required_Object_Count(void) const
{
	int desired = 0;
	/*
	**	Figure out the total number of objects that this team type requires.
	*/
	for (int index = 0; index < ClassCount; index++) {
		desired += Members[index].Quantity;
	}
	assert(desired != 0);

	return(desired);
}


TaskForceClass * TaskForceClass::From_Name(char const * name)
{
	if (name != NULL) {
		for (int index = 0; index < TaskForces.Count(); index++) {
			if (stricmp(name, TaskForces[index]->IniName) == 0) {
				return(TaskForces[index]);
			}
		}
	}
	return(NULL);
}


TaskForceClass * TaskForceClass::From_Given_Name(char const * name)
{
	if (name != NULL) {
		for (int index = 0; index < TaskForces.Count(); index++) {
			if (stricmp(name, TaskForces[index]->GivenName) == 0) {
				return(TaskForces[index]);
			}
		}
	}
	return(NULL);
}


void TaskForceClass::Read_All(CCINIClass const & ini, INIScopeType scope)
{
	int len = ini.Entry_Count("TaskForces");
	for (int index = 0; index < len; index++) {
		char const * entry = ini.Get_Entry("TaskForces", index);
		assert(entry != NULL);
		char name[24];
		if (ini.Get_String("TaskForces", entry, "", name, sizeof(name)) <= 0) {
			continue;
		}

		TaskForceClass * tforce = Find_Or_Make(name);
		assert(tforce != NULL);
		Swizzle_Here_I_Am(ahtoi(name), tforce);

		tforce->Read_INI(ini);
		tforce->Scope = scope;
	}
}


void TaskForceClass::Write_All(CCINIClass & ini, INIScopeType scope)
{
	char buffer[32];
	int index;

	int numtypes = ini.Entry_Count("TaskForces");
	for (index = 0; index < numtypes; index++) {
		char const * entry = ini.Get_Entry("TaskForces", index);
		ini.Get_String("TaskForces", entry, "", buffer, sizeof(buffer));
		ini.Clear(buffer);
	}
	ini.Clear("TaskForces");

	int i = 0;
	for (index = 0; index < TaskForces.Count(); index++) {
		TaskForceClass *tforce = TaskForces[index];
		if (tforce->Scope == scope) {
			sprintf(buffer, "%d", i++);
			strtrim(buffer);
			ini.Put_String("TaskForces", buffer, (char const *)tforce->IniName);
			tforce->Write_INI(ini);
		}
	}
}


bool TaskForceClass::Read_INI(CCINIClass const & ini)
{
	if (BASECLASS::Read_INI(ini)) {
		char buf[128];
		char entry[32];

		ClassCount = 0;

		for (int index = 0; index < MAX_TEAM_CLASSCOUNT; index++) {
			sprintf(entry, "%d", index);

			if (ini.Get_String(Name(), entry, "", buf, sizeof(buf)) > 0) {
				Members[ClassCount] = EnlistedMemberClass(buf);
				if (Members[ClassCount].Class != NULL) {
					ClassCount++;
				}
			}
		}
		Group = ini.Get_Int(IniName, "Group", Group);
		return(true);
	}
	return(false);
}


bool TaskForceClass::Write_INI(CCINIClass & ini) const
{
	if (BASECLASS::Write_INI(ini)) {
		char entry[32];

		for (int index = 0; index < MAX_TEAM_CLASSCOUNT; index++) {
			EnlistedMemberClass enlisted;

			sprintf(entry, "%d", index);
			if (index < ClassCount) {
				ini.Put_String(Name(), entry, Members[index].Build_INI_Entry());
			} else {
				ini.Clear(Name(), entry);
			}
		}
		ini.Put_Int(IniName, "Group", Group, 0);
		return(true);
	}
	return(false);
}


bool TaskForceClass::Has_Only_Infantry(void) const
{
	for (int i = 0; i < ClassCount; i++) {
		if (Members[i].Class->RTTI != RTTI_INFANTRYTYPE) {
			return(false);
		}
	}
	return(true);
}


TaskForceClass * TaskForceClass::Find_Or_Make(char const * name)
{
	return(TFind_Or_Make<TaskForceClass>(name, TaskForces));
}


void TaskForceClass::Serialize(SaveStreamClass & stream)
{
	BASECLASS::Serialize(stream);

	stream.Serialize(Group);
	stream.Serialize(ClassCount);
	stream.Serialize(Scope);
	stream.Serialize(Members);
}


ClassID TaskForceClass::Class_ID(void) const
{
	return(ClassID_TaskForceClass);
}


void TaskForceClass::Compute_CRC(CRCEngine & crc) const
{
	BASECLASS::Compute_CRC(crc);

	crc(Group);
	crc(ClassCount);

	for (int index = 0; index < ClassCount; index++) {
		Members[index].Compute_CRC(crc);
	}
}


int TaskForceClass::Needed_Tech_Level(void) const
{
	int needed = 0;

	for (int i = 0; i < ClassCount; i++) {
		int level = Members[i].Class->Level;
		if (level > needed) {
			needed = level;
		} else {
			// This unit can't be built. 11 is one more than the highest tech level in multiplayer.
			if (level == -1) {
				needed = 11;
			}
		}
	}
	return(needed);
}
