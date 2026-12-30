/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/


#include "always.h"

#include "headless.h"

#include "dbgprint.h"
#include "except.h"
#include "sdl/sdlwindow.h"
#include "win.h"

#include <cstdarg>
#include <cstdio>
#include <cstdlib>


namespace Headless
{
	namespace {

		Task Requested = {};
		bool IsRequested = false;
		char const * ConflictingTask = nullptr;
		bool IsConsoleAttached = false;
		int ExitCode = EXIT_FAILURE;
		char FailureText[_MAX_PATH + 256] = "";


		// No message box may appear, because nobody would close it.
		void Enter_Unattended(void)
		{
			Exception_Set_Unattended(true);
			Main_Window_Set_Unattended(true);

			if (AttachConsole(ATTACH_PARENT_PROCESS)) {
				FILE * stream = NULL;
				IsConsoleAttached = freopen_s(&stream, "CONOUT$", "w", stderr) == 0;
			}
		}
	}


	/// <summary>
	/// Call this while the command line is read. If two different tasks are requested,
	/// Check_Request fails.
	/// </summary>
	void Request(Task const & task)
	{
		if (!IsRequested) {
			Requested = task;
			IsRequested = true;
			Enter_Unattended();
		} else if (task.Run != Requested.Run) {
			ConflictingTask = task.Name;
		}
	}


	bool Is_Active(void)
	{
		return(IsRequested);
	}


	/// <summary>
	/// False if the options of the task are wrong. True without a task.
	/// </summary>
	bool Check_Request(void)
	{
		if (!IsRequested) {
			return(true);
		}

		if (ConflictingTask != nullptr) {
			Fail("%s and %s cannot run together.", Requested.Name, ConflictingTask);
			return(false);
		}

		return(Requested.Check());
	}


	void Run(void)
	{
		ExitCode = Requested.Run() ? EXIT_SUCCESS : EXIT_FAILURE;
	}


	/// <summary>
	/// Reports an error of the task. The task has to return false too.
	/// </summary>
	void Fail(char const * format, ...)
	{
		char text[_MAX_PATH + 256];

		va_list args;
		va_start(args, format);
		std::vsnprintf(text, sizeof(text), format, args);
		va_end(args);

		ExitCode = EXIT_FAILURE;
		std::snprintf(FailureText, sizeof(FailureText), "%s", text);
		DebugString("%s: %s\n", Requested.Name != nullptr ? Requested.Name : "Headless", text);

		if (IsConsoleAttached) {
			std::fprintf(stderr, "%s\n", text);
			std::fflush(stderr);
		}
	}


	int Exit_Code(void)
	{
		return(ExitCode);
	}


	char const * Failure(void)
	{
		return(FailureText);
	}
}
