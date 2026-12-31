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

#include "enviro.h"

#include "globals.h"
#include "house.h"
#include "savestream.h"
#include "scenario.h"

#include <algorithm>

EnvironmentClass Environment;


EnvironmentClass::EnvironmentClass(void):
	CarryOverMoney(0),
	MissionTimer(0),
	Difficulty(DIFF_NORMAL),
	Stage(0)
{
	for (int i = 0; i < 50; i++) {
		Globals[i] = false;
	}
}


EnvironmentClass::~EnvironmentClass(void)
{

}


void EnvironmentClass::Store(void)
{
	for (int i = 0; i < 50; i++) {
		Globals[i] = Scen->GlobalFlags[i].Value;
	}

	CarryOverMoney = PlayerPtr->Available_Money();
	MissionTimer = Scen->MissionTimer;
	Difficulty = PlayerPtr->Difficulty;
	Stage = Scen->Stage;
}


void EnvironmentClass::Restore(void)
{
	for (int i = 0; i < 50; i++) {
		Scen->Set_Global_To(i, Globals[i]);
	}

	int cap = Scen->CarryOverCap;
	double money = (double)CarryOverMoney * Scen->CarryOverPercent;

	// -1 means no limit.
	if (cap != -1) {
		money = std::min<double>(money, cap);
	}

	PlayerPtr->Refund_Money((int)money, INCOME_STARTING_CARRY_OVER);
	PlayerPtr->Control.InitialCredits += (int)money;

	if (Scen->IsInheritTimer) {
		if (MissionTimer > 0) {
			Scen->MissionTimer = MissionTimer;
			Scen->MissionTimer.Start();
		}
	}

	Scen->Stage = Stage;
}


bool EnvironmentClass::Load(SaveStreamClass & stream)
{
	stream.Set_Context("EnvironmentClass");
	Serialize(stream);
	return(!stream.Was_Error());
}


bool EnvironmentClass::Save(SaveStreamClass & stream)
{
	Serialize(stream);
	return(!stream.Was_Error());
}


void EnvironmentClass::Serialize(SaveStreamClass & stream)
{
	stream.Serialize(Globals);
	stream.Serialize(CarryOverMoney);
	stream.Serialize(MissionTimer);
	stream.Serialize(Difficulty);
	stream.Serialize(Stage);
}
