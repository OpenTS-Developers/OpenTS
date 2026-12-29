/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

// The columns of MZonePassability have this order.
enum PassabilityType {
	PASSABLE_LAND,
	PASSABLE_CRUSH,				// A crushable overlay.
	PASSABLE_BLOCKED,			// A wall, or terrain that fills the cell.
	PASSABLE_BEACH,
	PASSABLE_WATER,
	PASSABLE_PARTIALLY_BLOCKED,	// Terrain that leaves room for infantry.
	PASSABLE_NO,				// Rock, an active firestorm wall or a laser fence.
	PASSABLE_OUTSIDE,			// Outside the playable area.
	PASSABLE_COUNT
};


enum TraversalType {
	TRAVERSAL_PASSABLE = 1,
	TRAVERSAL_IMPASSABLE = 2,
	TRAVERSAL_ILLEGAL = 3
};
