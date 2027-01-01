/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "tag.h"

#include "_map.h"
#include "cell.h"
#include "crc.h"
#include "globals.h"
#include "house.h"
#include "houstype.h"
#include "savestream.h"
#include "sun.h"
#include "swizzle.h"
#include "tagtype.h"
#include "tracker.h"
#include "trigger.h"
#include "trigtype.h"
#include "vector.h"

DynamicVectorClass<TagClass *> Tags;


TagClass::TagClass(TagTypeClass *type) :
	BASECLASS(),
	Class(type),
	Trigger(NULL),
	AttachCount(0),
	CellID(CELL_NONE),
	IsToDie(false),
	IsCurrentlySprung(false)
{
	Tags.Add(this);
	AbstractTypePtrTracker.Add(this);
	TriggerPtrTracker.Add(this);

	if (type != NULL) {
		TriggerTypeClass *tt = type->FirstTrigger;
		while (tt != NULL) {

			TriggerClass *trigger = new TriggerClass(tt);

			// This reverses the order of the triggers.
			trigger->LinkedTo = Trigger;
			Trigger = trigger;

			tt = tt->LinkedTo;
		}
	}
}


TagClass::~TagClass(void)
{
	Detach_This_From_All(this, true);

	// LogicClass::AI could be in its loop over LogicTags. Adjust its index.
	if (GameActive && ScenarioActive &&
		Class != NULL && (Class->Attaches_To() & ATTACH_GENERAL) != 0) {
		if (LogicTriggerID >= LogicTags.ID(this)) {
			LogicTriggerID--;
			if (LogicTriggerID < 0 && LogicTags.Count() == 0) {
				LogicTriggerID = 0;
			}
		}
	}

	// The same for MapTags and FootClass.
	if (GameActive && ScenarioActive &&
		Class != NULL && (Class->Attaches_To() & ATTACH_MAP) != 0) {
		if (MapTriggerID >= MapTags.ID(this)) {
			MapTriggerID--;
			if (MapTriggerID < 0 && MapTags.Count() == 0) {
				MapTriggerID = 0;
			}
		}
	}

	// TACTION_ALLOWWIN has no function of its own. The house can win when all tags with this action
	// are gone.
	if (GameActive && ScenarioActive &&
		Trigger != NULL && Trigger->Class != NULL && Trigger->Class->House != NULL && Class->Is_Allow_Win()) {
		HouseClass *hptr = Trigger->Class->House;

		if (hptr->Blockage) hptr->Blockage--;
		hptr->BorrowedTime = TICKS_PER_SECOND*4;
	}

	TriggerClass *trigger = Trigger;
	while (trigger != NULL) {

		ObjectsToDelete.Add(trigger);

		trigger = trigger->LinkedTo;
	}

	AbstractTypePtrTracker.Delete(this);
	TriggerPtrTracker.Delete(this);
	Tags.Delete(this);

	Detach_This_From_All(this, true);
}


void TagClass::Mark_To_Delete(void)
{
	IsToDie = true;
	ObjectsToDelete.Add(this);
}


bool TagClass::Is_Marked_To_Delete(void) const
{
	return(IsToDie);
}


/// <summary>
/// Returns an existing tag of the type, even if it is already attached to something else.
/// </summary>
TagClass * Find_Or_Make(TagTypeClass *type)
{
	for (int index = 0; index < Tags.Count(); index++) {
		TagClass *tag = Tags[index];
		if (tag->Class == type) {
			return(tag);
		}
	}

	return(new TagClass(type));
}


Cell TagClass::Get_Position(void) const
{
	return(CellID);
}


bool TagClass::Is_Cross_Vertical(void) const
{
	return(Class->Is_Cross_Vertical());
}


bool TagClass::Is_Cross_Horizontal(void) const
{
	return(Class->Is_Cross_Horizontal());
}


bool TagClass::Is_Enters_Zone(void) const
{
	return(Class->Is_Enters_Zone());
}


bool TagClass::Is_Allow_Win(void) const
{
	return(Class->Is_Allow_Win());
}


bool TagClass::Is_Trigger_Attached(TriggerClass *trigger) const
{
	TriggerClass * trigptr = Trigger;
	while (trigptr != NULL) {
		if (trigptr == trigger) {
			return(true);
		}
		trigptr = trigptr->LinkedTo;
	}
	return(false);
}


bool TagClass::Spring(TEventType event, ObjectClass * object, Cell cell, bool forced, TechnoClass *source)
{
	bool res = false;	// At least one trigger was sprung.
	bool die = false;	// Delete the tag.
	bool det = false;	// Remove the tag from the object and the cell.

	// An action of this tag can cause another event for it.
	if (IsCurrentlySprung) {
		return(false);
	}

	TriggerClass *trigger = Trigger;

	IsCurrentlySprung = true;

	while (trigger != NULL) {
		if (trigger->Should_Spring(event, object, forced, Class->Persistence == PERSISTENT, source)) {
			switch (Class->Persistence) {

				case VOLATILE:
					trigger->Spring(object, cell);
					trigger->Mark_To_Delete();
					res = true;
					die = true;
					det = true;
					break;

				// Spring only when the last object or cell that has the tag gets the event.
				case SEMIPERSISTENT:
					if (AttachCount == 1) {
						trigger->Spring(object, cell);
						trigger->Mark_To_Delete();
						die = true;
						res = true;
						break;
					}
					det = true;
					break;

				case PERSISTENT:
					trigger->Spring(object, cell);
					res = true;
					break;

				default:
					break;
			}
		}
		trigger = trigger->LinkedTo;
	}

	IsCurrentlySprung = false;

	if (det) {
		if (object != NULL && object->Tag == this) {
			object->Attach_Tag(NULL);
		}
		if (cell != CELL_NONE) {
			Map[cell].Attach_Tag(NULL);
		}
	}

	if (die) {
		Detach_This_From_All(this, true);
		ObjectsToDelete.Add(this);
	}

	return(res);
}


void TagClass::Set_Position(Cell cell)
{
	CellID = cell;
}


void TagClass::Delete_All(void)
{
	while (Tags.Count() > 0) {
		delete Tags[0];
	}
}


void TagClass::Timer_Global_Reset(int global)
{
	if (Trigger != nullptr) {
		Trigger->Reset_Global_Linked_Timed_Events(global);
	}
}


void TagClass::Timer_Local_Reset(int local)
{
	if (Trigger != nullptr) {
		Trigger->Reset_Local_Linked_Timed_Events(local);
	}
}


void TagClass::Link(TriggerClass *trigger)
{
	trigger->LinkedTo = Trigger;
	Trigger = trigger;
}


bool TagClass::Unlink(TriggerClass *trigger)
{
	if (trigger != NULL) {
		if (Trigger == trigger) {
			Trigger = trigger->LinkedTo;
			return(true);
		}
		TriggerClass *trigptr = Trigger;
		while (trigptr != NULL) {
			if (trigptr->LinkedTo == trigger) {
				trigptr->LinkedTo = trigger->LinkedTo;
				return(true);
			}
			trigptr = trigptr->LinkedTo;
		}
	}
	return(false);
}


void TagClass::Detach(AbstractClass const * target, bool all)
{
	BASECLASS::Detach(target, all);

	if (Class == target) {
		Class = NULL;
	}

	if (Trigger == target) {
		Trigger = Trigger->LinkedTo;
	}

	if (Class == NULL) {
		Mark_To_Delete();
	}
}


ClassID TagClass::Class_ID(void) const
{
	return(ClassID_TagClass);
}


void TagClass::Compute_CRC(CRCEngine & crc) const
{
	BASECLASS::Compute_CRC(crc);

	crc(Class->HeapID);
	crc(Trigger != NULL ? Trigger->Class->Fetch_Heap_ID() : -1);
	crc(AttachCount);
	crc(CellID.X);
	crc(CellID.Y);
	crc(IsToDie);
	crc(IsCurrentlySprung);
}


void TagClass::Serialize(SaveStreamClass & stream)
{
	BASECLASS::Serialize(stream);

	stream.Serialize(Class);
	stream.Serialize(Trigger);
	stream.Serialize(AttachCount);
	stream.Serialize(CellID);
	stream.Serialize(IsToDie);
	stream.Serialize(IsCurrentlySprung);
}


bool TagClass::Is_To_Inherit(void) const
{
	TriggerClass *trigger = Trigger;
	while (trigger != NULL) {
		if (trigger->Class->Is_To_Inherit()) {
			return(true);
		}
		trigger = trigger->LinkedTo;
	}
	return(false);
}


void TagClass::All_Timer_Global_Reset(int global)
{
	for (int index = 0; index < Tags.Count(); index++) {
		Tags[index]->Timer_Global_Reset(global);
	}
}


void TagClass::All_Timer_Local_Reset(int local)
{
	for (int index = 0; index < Tags.Count(); index++) {
		Tags[index]->Timer_Local_Reset(local);
	}
}


bool TagClass::Is_One_Of_A_Kind(void)
{
	for (int i = 0; i < Tags.Count(); i++) {
		TagClass *tag = Tags[i];
		if (tag != this && tag->Class == Class) {
			return(false);
		}
	}
	return(true);
}
