/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "tagtype.h"

#include "ahtoi.h"
#include "ccini.h"
#include "findmake.h"
#include "globals.h"
#include "savestream.h"
#include "sun.h"
#include "swizzle.h"
#include "tag.h"
#include "tracker.h"
#include "trigtype.h"
#include "vector.h"

char const * const TagTypeClass::INI_NAME = "Tags";

DynamicVectorClass<TagTypeClass *> TagTypes;


TagTypeClass::TagTypeClass(char const *name) :
	BASECLASS(name),
	HeapID(-1),
	Persistence(VOLATILE),
	FirstTrigger(NULL)
{
	GivenName = TStringID<48>(IniName);

	HeapID = TagTypes.Count();
	TagTypes.Add(this);
	AbstractTypePtrTracker.Add(this);
}


TagTypeClass::~TagTypeClass(void)
{
	Detach_This_From_All(this, true);

	TriggerTypeClass *trigtype = FirstTrigger;
	FirstTrigger = NULL;

	while (trigtype != NULL) {
		TriggerTypeClass *linked = trigtype->LinkedTo;
		trigtype->LinkedTo = NULL;
		delete trigtype;
		trigtype = linked;
	}

	for (int i = 0; i < Tags.Count(); i++) {
		if (Tags[i]->Class == this) {
			delete Tags[i];
			i--;
		}
	}

	AbstractTypePtrTracker.Delete(this);
	TagTypes.Delete(this);
}


bool TagTypeClass::Link(TriggerTypeClass *trigger)
{
	if (trigger != NULL) {
		trigger->LinkedTo = FirstTrigger;
		FirstTrigger = trigger;
		return(true);
	}
	return(false);
}


bool TagTypeClass::Unlink(TriggerTypeClass *trigger)
{
	if (FirstTrigger == trigger) {
		FirstTrigger = trigger->LinkedTo;
		return(true);
	}
	TriggerTypeClass *trigtype = FirstTrigger;
	while (trigtype != NULL) {
		if (trigtype->LinkedTo == trigger) {
			trigtype->LinkedTo = trigger->LinkedTo;
			return(true);
		}
		trigtype = trigtype->LinkedTo;
	}
	return(false);
}


void TagTypeClass::Detach(AbstractClass const * target, bool all)
{
	BASECLASS::Detach(target, all);

	if (FirstTrigger == target) {
		FirstTrigger = FirstTrigger->LinkedTo;
	}
}


TagTypeClass * TagTypeClass::From_Name(char const * name)
{
	if (name != NULL) {
		for (int index = 0; index < TagTypes.Count(); index++) {
			TagTypeClass *ttptr = TagTypes[index];
			if (stricmp(ttptr->IniName, name) == 0 || stricmp(ttptr->GivenName, name) == 0) {
				return(ttptr);
			}
		}
	}
	return(NULL);
}


void TagTypeClass::Read_All(CCINIClass const & ini)
{
	int len = ini.Entry_Count(INI_NAME);
	for (int index = 0; index < len; index++) {
		char const * entry = ini.Get_Entry(INI_NAME, index);
		assert(entry != NULL);
		if (ini.Get_String(INI_NAME, entry).empty()) {
			continue;
		}
		TagTypeClass * tag = Find_Or_Make(entry);
		assert(tag != NULL);

		Swizzle_Here_I_Am(ahtoi(entry), tag);
		tag->Read_INI(ini);
	}
}


void TagTypeClass::Write_All(CCINIClass & ini)
{
	int numtypes = ini.Entry_Count(INI_NAME);
	int index;
	for (index = 0; index < numtypes; index++) {
		char const * entry = ini.Get_Entry(INI_NAME, index);
		char buffer[32];
		ini.Get_String(INI_NAME, entry, "", buffer, sizeof(buffer));
		ini.Clear(buffer);
	}
	ini.Clear(INI_NAME);

	for (index = 0; index < TagTypes.Count(); index++) {
		TagTypes[index]->Write_INI(ini);
	}
}


bool TagTypeClass::Read_INI(CCINIClass const & ini)
{
	char buffer[128];

	if (ini.Get_String(INI_NAME, IniName, "", buffer, sizeof(buffer))) {

		char * token = strtok(buffer, ",");

		Persistence = (PersistentType)atoi(buffer);

		token = strtok(NULL, ",");
		GivenName = TStringID<48>(token);

		token = strtok(NULL, ",");
		FirstTrigger = TriggerTypeClass::From_Name(token);

		return(true);
	}
	return(false);
}


bool TagTypeClass::Write_INI(CCINIClass & ini) const
{
	char buffer[128];

	if (FirstTrigger == NULL) {
		snprintf(buffer, sizeof(buffer), "%s,<none>", (char const *)GivenName);
		ini.Put_String(INI_NAME, IniName, buffer);
	} else {
		snprintf(buffer, sizeof(buffer), "%d,%s,%s", Persistence, (char const *)GivenName, (char const *)FirstTrigger->IniName);
		ini.Put_String(INI_NAME, IniName, buffer);
	}

	return(true);
}


AttachType TagTypeClass::Attaches_To(void) const
{
	AttachType attach = ATTACH_NONE;
	TriggerTypeClass * trigger = FirstTrigger;
	while (trigger != NULL) {
		attach = AttachType(attach | trigger->Attaches_To());
		trigger = trigger->LinkedTo;
	}
	return(attach);
}


bool TagTypeClass::Is_Allow_Win(void) const
{
	TriggerTypeClass * trigger = FirstTrigger;
	while (trigger != NULL) {
		if (trigger->Is_Allow_Win()) {
			return(true);
		}
		trigger = trigger->LinkedTo;
	}
	return(false);
}


bool TagTypeClass::Is_Cross_Horizontal(void) const
{
	TriggerTypeClass * trigger = FirstTrigger;
	while (trigger != NULL) {
		if (trigger->Is_Cross_Horizontal()) {
			return(true);
		}
		trigger = trigger->LinkedTo;
	}
	return(false);
}


bool TagTypeClass::Is_Cross_Vertical(void) const
{
	TriggerTypeClass * trigger = FirstTrigger;
	while (trigger != NULL) {
		if (trigger->Is_Cross_Vertical()) {
			return(true);
		}
		trigger = trigger->LinkedTo;
	}
	return(false);
}


bool TagTypeClass::Is_Enters_Zone(void) const
{
	TriggerTypeClass * trigger = FirstTrigger;
	while (trigger != NULL) {
		if (trigger->Is_Enters_Zone()) {
			return(true);
		}
		trigger = trigger->LinkedTo;
	}
	return(false);
}


bool TagTypeClass::Is_Linked(TriggerTypeClass *trigger) const
{
	TriggerTypeClass * trigtype = FirstTrigger;
	while (trigtype != NULL) {
		if (trigtype == trigger) {
			return(true);
		}
		trigtype = trigtype->LinkedTo;
	}
	return(false);
}


TagTypeClass * TagTypeClass::Find_Or_Make(char const * name)
{
	return(TFind_Or_Make<TagTypeClass>(name, TagTypes));
}


ClassID TagTypeClass::Class_ID(void) const
{
	return(ClassID_TagTypeClass);
}


void TagTypeClass::Compute_CRC(CRCEngine & crc) const
{
	BASECLASS::Compute_CRC(crc);

	crc(Persistence);

	if (FirstTrigger != NULL) crc(FirstTrigger->HeapID);
}


void TagTypeClass::Serialize(SaveStreamClass & stream)
{
	BASECLASS::Serialize(stream);

	stream.Serialize(HeapID);
	stream.Serialize(Persistence);
	stream.Serialize(FirstTrigger);
}
