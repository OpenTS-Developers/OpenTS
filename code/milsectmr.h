/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

class MillisecondTimerClass
{
	public:
		MillisecondTimerClass(void);
		~MillisecondTimerClass(void);

		operator double () const;

	private:
		double Frequency;	// Clock ticks per millisecond. If this is 1, timeGetTime is used.
};
