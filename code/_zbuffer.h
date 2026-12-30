/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "zgrad.hh"

class ZBuffer;

extern ZBuffer *DepthBuffer;

struct ZGradStruct {
	int BaseIncrement;	// Unused.
	int LineIncrement;	// Only used to round the depth.
	// The depth changes by WrapIncrement every StepNumerator / StepDenominator rows.
	int StepDenominator;
	int StepNumerator;
	int WrapIncrement;
	bool IsTopDown;        // False for upright objects, whose depth is taken at the bottom row.
};

extern ZGradStruct ZGradients[ZGRAD_COUNT];
