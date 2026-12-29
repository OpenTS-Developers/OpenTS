/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "swizzle.h"

#include "dbgprint.h"

#include <algorithm>
#include <unordered_map>


SwizzleManagerClass Swizzler;


static char const * Base_Name(char const * path)
{
	if (path == NULL) {
		return("<unknown>");
	}

	char const * name = path;
	for (char const * ptr = path; *ptr != '\0'; ptr++) {
		if (*ptr == '\\' || *ptr == '/') {
			name = ptr + 1;
		}
	}
	return(name);
}


namespace {

std::unordered_map<void const *, SwizzleIDType> IDTable;
// 0 is a NULL pointer.
SwizzleIDType NextID = 1;

}	// namespace


SwizzleManagerClass::SwizzleManagerClass(void)
{
	RequestTable.reserve(1000);
	PointerTable.reserve(1000);
}


/// <summary>
/// Call this before each save.
/// </summary>
void SwizzleManagerClass::Begin_Save(void)
{
	IDTable.clear();
	NextID = 1;
}


/// <summary>
/// Gives a fixed ID to an object that has no record in the save. Choose one that the counter never
/// reaches.
/// </summary>
void SwizzleManagerClass::Assign_ID(void const * pointer, SwizzleIDType id)
{
	IDTable[pointer] = id;
}


/// <summary>
/// Creates an ID if the object has none yet.
/// </summary>
SwizzleIDType SwizzleManagerClass::ID_Of(void const * pointer)
{
	if (pointer == nullptr) {
		return(0);
	}

	auto found = IDTable.find(pointer);
	if (found != IDTable.end()) {
		return(found->second);
	}

	SwizzleIDType const id = NextID++;
	IDTable.emplace(pointer, id);
	return(id);
}


/// <summary>
/// The pointer is NULL until Resolve is called.
/// </summary>
void SwizzleManagerClass::Swizzle(void ** pointer, SwizzleIDType id, char const * ownertype, SwizzleIDType ownerid, char const * slottype, char const * file, unsigned int line)
{
	if (pointer == NULL) {
		return;
	}

	if (id == 0) {
		*pointer = nullptr;
		return;
	}

	RequestTable.emplace_back(id, pointer, ownertype, ownerid, slottype, file, line);

	*pointer = NULL;
}


void SwizzleManagerClass::Here_I_Am(SwizzleIDType id, void * pointer)
{
	PointerTable.emplace_back(id, pointer);
}


/// <summary>
/// Call this when everything has been loaded. Returns false if an object wasn't found. The pointers
/// to it stay NULL.
/// </summary>
bool SwizzleManagerClass::Resolve(void)
{
	if (RequestTable.empty()) {
		Discard();
		return(true);
	}

	std::sort(PointerTable.begin(), PointerTable.end(),
		[](SwizzlePointerClass const & left, SwizzlePointerClass const & right) { return(left.ID < right.ID); });

	for (unsigned int index = 1; index < PointerTable.size(); index++) {
		if (PointerTable[index].ID == PointerTable[index - 1].ID) {
			DebugString("SWIZZLE: ID %08X was announced twice, at %p and at %p.\n",
				PointerTable[index].ID, PointerTable[index - 1].Pointer, PointerTable[index].Pointer);
		}
	}

	int orphans = 0;

	for (SwizzleRequestClass const & request : RequestTable) {

		auto entry = std::lower_bound(PointerTable.begin(), PointerTable.end(), request.ID,
			[](SwizzlePointerClass const & left, SwizzleIDType id) { return(left.ID < id); });

		if (entry != PointerTable.end() && entry->ID == request.ID) {
			*(void **)request.Pointer = entry->Pointer;
			continue;
		}

		DebugString("SWIZZLE: Nothing announced ID %08X, wanted by a %s slot in %s record %08X, serialized at %s(%u).\n",
			request.ID,
			request.SlotType != NULL ? request.SlotType : "<unknown>",
			request.OwnerType != NULL ? request.OwnerType : "<unknown>",
			request.OwnerID,
			Base_Name(request.File),
			request.Line);

		orphans++;
	}

	if (orphans > 0) {
		DebugString("SWIZZLE: %d pointer(s) could not be remapped.\n", orphans);
	}

	Discard();
	return(orphans == 0);
}


/// <summary>
/// Removes everything that was added after the mark, for example by an object that couldn't be
/// loaded.
/// </summary>
void SwizzleManagerClass::Abandon(MarkType const & mark)
{
	RequestTable.resize(mark.Requests);
	PointerTable.resize(mark.Pointers);
}


void SwizzleManagerClass::Discard(void)
{
	RequestTable.clear();
	PointerTable.clear();
}
