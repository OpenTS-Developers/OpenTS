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

#include <optional>
#include <string>


namespace Launch
{
	struct SetupType {
		Launch::Game Game;
		Launch::Machine Machine;
	};

	extern std::optional<SetupType> Setup;

	Game::LimitsType Limits(void);

	bool Wire_Network(Machine const & machine, std::string & fault);

	bool Apply(Game const & game, Machine const & machine, std::string & fault);

	bool Can_Resume_Save(Message::Load const & request, std::string & fault, FaultSite * site = nullptr);
	bool Apply_Load(Message::Load const & request, bool & gameloaded, std::string & fault);
}
