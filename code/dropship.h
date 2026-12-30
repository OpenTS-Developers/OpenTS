/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

class TechnoTypeClass;
class XSurface;
class ConvertClass;
class Blitter;


class DropshipLoadoutClass
{
	enum {
		MAX_ENTRIES = 5
	};

	public:
		DropshipLoadoutClass(void);
		~DropshipLoadoutClass(void);

		bool Add(TechnoTypeClass * ttype);
		bool Remove(int index);
		void Clear(void);
		TechnoTypeClass * Fetch(int index);

	private:
		friend void Dropship_Screen(void);
		static int Get_Allowable_Index(TechnoTypeClass * ttype);

	public:
		int EntryCount;

		TechnoTypeClass * Entries[MAX_ENTRIES];

		int TotalCost;	// Updated, but never used.

		template<typename S>
		void Serialize(S & stream)
		{
			stream.Serialize(EntryCount);
			stream.Serialize(Entries);
			stream.Serialize(TotalCost);
		}
};

void Dropship_Screen(void);
