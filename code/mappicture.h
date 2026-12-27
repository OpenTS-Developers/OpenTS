/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/


#pragma once

#include "launch/launchmessages.h"

#include <string>


namespace MapPicture
{
	bool Read_Map_Kind(std::string const & map, bool & campaign, std::string & fault);
	bool Draw(Launch::Message::Picture const & picture, std::string & fault);
}
