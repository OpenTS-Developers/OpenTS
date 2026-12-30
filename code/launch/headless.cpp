/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/


#include "always.h"

#include "launch/headless.h"

#include "dbgprint.h"
#include "except.h"
#include "sdl/sdlwindow.h"
#include "win.h"

#include <cstdarg>
#include <cstdio>


namespace Headless
{
	namespace {

		bool IsActive = false;
		bool IsConsoleAttached = false;

	}


	/// <summary>
	/// Errors before this call still open a dialog.
	/// </summary>
	void Enter(void)
	{
		if (IsActive) {
			return;
		}
		IsActive = true;

		Exception_Set_Unattended(true);
		Main_Window_Set_Unattended(true);

		if (AttachConsole(ATTACH_PARENT_PROCESS)) {
			FILE * stream = NULL;
			IsConsoleAttached = freopen_s(&stream, "CONOUT$", "w", stderr) == 0;
		}
	}


	bool Is_Active(void)
	{
		return(IsActive);
	}


	/// <summary>
	/// Writes to the log file, and to the console if the game was started from one.
	/// </summary>
	void Report(char const * format, ...)
	{
		char text[_MAX_PATH + 256];

		va_list args;
		va_start(args, format);
		std::vsnprintf(text, sizeof(text), format, args);
		va_end(args);

		DebugString("%s\n", text);

		if (IsConsoleAttached) {
			std::fprintf(stderr, "%s\n", text);
			std::fflush(stderr);
		}
	}
}
