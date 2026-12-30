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

#include "diff.hh"


class SaveStreamClass;

// What is taken from one mission of a campaign into the next.
class EnvironmentClass
{
	public:
		EnvironmentClass(void);
		~EnvironmentClass(void);

		void Store(void);
		void Restore(void);

		bool Load(SaveStreamClass & stream);
		bool Save(SaveStreamClass & stream);

		void Serialize(SaveStreamClass & stream);

	//private:
	public:
		bool Globals[50];

		int CarryOverMoney;

		int MissionTimer;

		// Restore doesn't use this.
		DiffType Difficulty;

		unsigned short Stage;
};

extern EnvironmentClass Environment;
