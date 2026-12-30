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

#include "classid.h"

class SaveStreamClass;

struct IPersistent
{
	virtual ~IPersistent(void) {}

	virtual ClassID Class_ID(void) const = 0;
	virtual bool Load(SaveStreamClass & stream) = 0;
	// Called when the object has been read. Its pointers to other objects aren't valid yet.
	virtual void Post_Load(void) {}
	virtual bool Save(SaveStreamClass & stream, bool cleardirty) = 0;
};
