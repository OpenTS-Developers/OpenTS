/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "launch/gamelaunch.h"
#include "launch/launchmessages.h"

#include <cstdint>


namespace Launch
{
	std::uint64_t Elapsed_Micros(void);
	Message::Statistics Get_Statistics(ScenarioEnd end, bool every_type);
}
