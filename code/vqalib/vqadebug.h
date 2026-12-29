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

#ifndef VQADEBUG_H
#define VQADEBUG_H

// The same as in dbgprint.h. This library does not include the headers of the game.
extern void __cdecl DebugString(char const * string, ...);
extern void __cdecl DebugStringNoPrefix(char const * string, ...);

#endif /* VQADEBUG_H */
