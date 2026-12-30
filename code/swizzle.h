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

#include <stdint.h>
#include <vector>


using SwizzleIDType = uint32_t;


class SwizzlePointerClass
{
	public:
		SwizzlePointerClass(SwizzleIDType id = 0, void * pointer = nullptr) : ID(id), Pointer(pointer) {}

	public:
		SwizzleIDType ID;

		void * Pointer;
};


class SwizzleRequestClass
{
	public:
		SwizzleRequestClass(SwizzleIDType id = 0, void * pointer = nullptr, char const * ownertype = nullptr, SwizzleIDType ownerid = 0, char const * slottype = nullptr, char const * file = nullptr, unsigned int line = 0) :
			ID(id), Pointer(pointer), OwnerType(ownertype), OwnerID(ownerid), SlotType(slottype), File(file), Line(line) {}

	public:
		SwizzleIDType ID;
		void * Pointer;

		// Only for the message in the debug log if the object isn't found.
		char const * OwnerType;
		SwizzleIDType OwnerID;
		char const * SlotType;
		char const * File;
		unsigned int Line;
};


class SwizzleManagerClass
{
	public:
		SwizzleManagerClass(void);

		void Begin_Save(void);
		void Assign_ID(void const * pointer, SwizzleIDType id);
		SwizzleIDType ID_Of(void const * pointer);

		void Swizzle(void ** pointer, SwizzleIDType id, char const * ownertype = nullptr, SwizzleIDType ownerid = 0, char const * slottype = nullptr, char const * file = nullptr, unsigned int line = 0);
		void Here_I_Am(SwizzleIDType id, void * pointer);

		bool Resolve(void);
		void Discard(void);

		struct MarkType {
			std::size_t Requests;
			std::size_t Pointers;
		};
		MarkType Mark(void) const {return(MarkType{RequestTable.size(), PointerTable.size()});}
		void Abandon(MarkType const & mark);

	private:
		std::vector<SwizzleRequestClass> RequestTable;

		std::vector<SwizzlePointerClass> PointerTable;
};


extern SwizzleManagerClass Swizzler;

template<class T>
inline void Swizzle_Here_I_Am(SwizzleIDType id, T * ptr)
{
	Swizzler.Here_I_Am(id, (void *)ptr);
}
