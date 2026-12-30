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

#include "counter.h"


int CounterClass::Increment(int index)
{
	if (Reserve(index)) {
		return(++Vector[index]);
	}
	return(0);
}


int CounterClass::Decrement(int index)
{
	if (Reserve(index)) {
		return(--Vector[index]);
	}
	return(0);
}


int CounterClass::Value(int index) const
{
	if (index >= 0 && index < VectorMax) {
		return(Vector[index]);
	}
	return(0);
}


void CounterClass::Clear(void)
{
	for (int i = 0; i < VectorMax; ++i) {
		Vector[i] = int(0);
	}
}


int CounterClass::Total(void) const
{
	int total = 0;
	if (VectorMax > 0) {
		for (int i = 0; i < VectorMax; i++) {
			total += Vector[i];
		}
	}
	return(total);
}


bool CounterClass::Reserve(int index)
{
	if (index < 0) {
		return(false);
	}

	if (index < VectorMax) {
		return(true);
	}

	int oldmax = VectorMax;
	if (Resize(index + GROWTH_STEP)) {
		for (int i = oldmax; i < VectorMax; i++) {
			Vector[i] = int(0);
		}
		return(true);
	}
	return(false);
}
