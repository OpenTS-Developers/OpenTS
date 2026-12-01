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


/// <summary>
/// Reduces a source path to the file name alone.
/// The source location a request carries is the path the compiler was given, which is
/// long enough to bury the rest of the report.
/// </summary>
/// <param name="path">The path to trim, which may be NULL.</param>
/// <returns>Returns with the file name, or a placeholder if there is no path.</returns>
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
SwizzleIDType NextID = 1;

}	// namespace


/// <summary>
/// Constructor for the pointer swizzle manager.
/// The request and pointer tables are given generous room up front, since a save game
/// hands the swizzler thousands of pointers in a single pass.
/// </summary>
SwizzleManagerClass::SwizzleManagerClass(void)
{
	RequestTable.reserve(1000);
	PointerTable.reserve(1000);
}


/// <summary>
/// Starts a fresh numbering of saved identities.
/// </summary>
/// <remarks>An identity only has to be unique within one saved game, so the save code
/// calls this before it writes the first record.</remarks>
void SwizzleManagerClass::Begin_Save(void)
{
	IDTable.clear();
	NextID = 1;
}


/// <summary>
/// Saves every pointer to an object that has no record of its own under a fixed identity.
/// </summary>
/// <param name="pointer">The object that pointers in the save may name.</param>
/// <param name="id">The identity to save those pointers under. It must lie above any
/// identity the save numbers, and the load must announce it through Here_I_Am.</param>
/// <remarks>Call this after Begin_Save, which forgets the assignment.</remarks>
void SwizzleManagerClass::Assign_ID(void const * pointer, SwizzleIDType id)
{
	IDTable[pointer] = id;
}


/// <summary>
/// Fetches the identity a pointer is saved under.
/// Pointers are numbered in the order the save first meets them, so what a save holds
/// does not depend on where the objects happened to sit in memory, or on how wide a
/// pointer is on the host that wrote it.
/// </summary>
/// <param name="pointer">The pointer being written, which may be null.</param>
/// <returns>Returns with the identity to write in the pointer's place, or zero for a
/// null pointer.</returns>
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
/// Registers a saved pointer to be resolved later.
/// The load code calls this routine for every pointer it reads back, since the value on
/// disk is a swizzle ID rather than an address. The request is remembered and the pointer
/// is cleared until the tables are resolved and the real address is known.
/// </summary>
/// <param name="pointer">Pointer to the pointer that needs resolving.</param>
/// <param name="id">The identity read from the save in the pointer's place.</param>
/// <param name="ownertype">The type of the record being read, for the failure report.</param>
/// <param name="ownerid">The swizzle ID of the record being read.</param>
/// <param name="slottype">The type the pointer slot names.</param>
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


/// <summary>
/// Announces the real address of a swizzle ID.
/// Objects call this routine as they are loaded, to say where they ended up. The requests
/// gathered by Swizzle are matched against these announcements when the tables are
/// resolved.
/// </summary>
/// <param name="id">The swizzle ID the object was saved under.</param>
/// <param name="pointer">The address the object now resides at.</param>
void SwizzleManagerClass::Here_I_Am(SwizzleIDType id, void * pointer)
{
	PointerTable.emplace_back(id, pointer);
}


/// <summary>
/// Writes the announced address into every pointer registered by Swizzle, then empties both
/// tables.
/// </summary>
/// <remarks>A request whose ID nobody announced is logged and its pointer stays null. The
/// requests that did match are still written, so on failure the caller has a partly built
/// game, as after a failed record.</remarks>
/// <returns>bool; Was every request matched?</returns>
bool SwizzleManagerClass::Resolve(void)
{
	if (RequestTable.empty()) {
		Discard();
		return(true);
	}

	std::sort(PointerTable.begin(), PointerTable.end(),
		[](SwizzlePointerClass const & left, SwizzlePointerClass const & right) { return(left.ID < right.ID); });

	/*
	 * An ID announced twice means two objects claim one identity, or one record was read
	 * twice. The requests for it are about to be answered with whichever arrival sorted
	 * first, so say so.
	 */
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
/// Takes back everything registered since the mark.
/// The slots those requests name were left null by Swizzle and nothing has filled them,
/// since Resolve runs only after every record has been read, so dropping the requests is
/// all it takes to let the objects holding them be destroyed.
/// </summary>
void SwizzleManagerClass::Abandon(MarkType const & mark)
{
	RequestTable.resize(mark.Requests);
	PointerTable.resize(mark.Pointers);
}


/// <summary>
/// Throws away every pending request and announcement.
/// The load code calls this routine before it starts reading, so that whatever a load that
/// gave up partway through left behind cannot be resolved into the game that follows it.
/// </summary>
void SwizzleManagerClass::Discard(void)
{
	RequestTable.clear();
	PointerTable.clear();
}
