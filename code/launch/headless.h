/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/


#pragma once

#include <sal.h>


// For runs without a visible window, dialogs or sound, such as map pictures.
namespace Headless
{
	void Enter(void);
	bool Is_Active(void);
	void Report(_Printf_format_string_ char const * format, ...);
}
