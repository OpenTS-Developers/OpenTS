/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "milsectmr.h"

#include "dbgprint.h"
#include "getcpu.h"
#include "mpu.h"
#include "win.h"

#define PERIOD_RESOLUTION 1 // Use 1-millisecond target resolution.

#define ULi2Double(x) ((double)((x).u.HighPart) * 4.294967296E9 + (double)((x).u.LowPart))
#define Li2Double(x) ((double)((x).HighPart) * 4.294967296E9 + (double)((x).LowPart))

#define LI_TO_DBL(dh, dl) ((double)((double)dh * 4.294967296E9 + (double)dl))


MillisecondTimerClass::MillisecondTimerClass(void)
{
	unsigned int high = 0;
	Frequency = 1.0;
	unsigned int low = Get_CPU_Rate(high);

	if (low == 0 && high == 0) {
		timeBeginPeriod(PERIOD_RESOLUTION);

	} else {
		double dl = low;
		double dh = high;

		DebugString("MillisecondTimerClass low = %u, high = %u\n", low, high);

		Frequency = LI_TO_DBL(dh, dl) / 1000;

	}
}


MillisecondTimerClass::~MillisecondTimerClass(void)
{
	if (Frequency != 1.0) {
		timeEndPeriod(PERIOD_RESOLUTION);
	}
}


MillisecondTimerClass::operator double () const
{
	static int cpu_type = -1;

	if (cpu_type == -1) {
		Get_CPU_Type(cpu_type, NULL, 0);
	}
	if (Frequency != 1.0 && cpu_type > 4) {
		unsigned int high;
		unsigned int low;

		low = Get_CPU_Clock(high);
		double dl = low;
		double dh = high;

		return(LI_TO_DBL(dh, dl) / Frequency);
	}

	return(timeGetTime());
}
