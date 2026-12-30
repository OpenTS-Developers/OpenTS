/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once


enum NativeWindowType
{
	NATIVE_WINDOW_DEFAULT,
	NATIVE_WINDOW_WAYLAND,
};


struct NativeWindow
{
	NativeWindowType Type;
	void * Display;	// NULL on Windows.
	void * Handle;
};
