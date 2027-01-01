/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "vox.hh"


enum VoxControlType {
	VOXC_QUEUE,
	VOXC_CRITICAL,			// Played before all others.
	VOXC_QUEUED_INTERRUPT,	// Played next, after the critical ones.
	VOXC_STANDARD,			// Played last. Only the one with the highest priority waits.
	VOXC_INTERRUPT			// Clears the queue and stops the message that is playing.
};


class VoxQueueClass
{
	public:
		enum { MAX_PENDING = 8 };

		VoxQueueClass(void) = default;

		bool Submit(VoxType voice, int priority, VoxControlType control, VoxType playing);

		bool Next(VoxType & voice);

		bool Contains(VoxType voice) const;
		int Count(void) const { return(Pending); }
		void Clear(void);

	private:
		struct EntryClass {
			VoxType Voice;
			int Priority;
			VoxControlType Control;
			unsigned Order;
		};

		static int Rank(VoxControlType control);
		bool Before(EntryClass const & a, EntryClass const & b) const;
		void Remove(int index);

		EntryClass Entries[MAX_PENDING];
		int Pending = 0;
		unsigned Serial = 0;
};
