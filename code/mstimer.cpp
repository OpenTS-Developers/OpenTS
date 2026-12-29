/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "mstimer.h"

#include "win.h"


// Missing in the SDKs for Windows 10.
#ifndef PROCESS_POWER_THROTTLING_IGNORE_TIMER_RESOLUTION
#define PROCESS_POWER_THROTTLING_IGNORE_TIMER_RESOLUTION 0x4
#endif


static struct MillisecondResolutionClass
{
	MillisecondResolutionClass(void)
	{
		// Windows 11 ignores timeBeginPeriod while the window is minimized. Turn that off. Windows
		// 7 doesn't have this function.
		using SetProcessInformationType = BOOL (WINAPI *)(HANDLE, PROCESS_INFORMATION_CLASS, LPVOID, DWORD);
		auto set_process_information = reinterpret_cast<SetProcessInformationType>(
			GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "SetProcessInformation"));
		if (set_process_information != NULL) {
			PROCESS_POWER_THROTTLING_STATE state = {};
			state.Version = PROCESS_POWER_THROTTLING_CURRENT_VERSION;
			state.ControlMask = PROCESS_POWER_THROTTLING_IGNORE_TIMER_RESOLUTION;
			state.StateMask = 0;
			set_process_information(GetCurrentProcess(), ProcessPowerThrottling, &state, sizeof(state));
		}
		timeBeginPeriod(1);
	}
	~MillisecondResolutionClass(void) { timeEndPeriod(1); }
} MillisecondResolution;


int MillisecondSystemTimerClass::operator () (void) const
{
	return(timeGetTime());
}


MillisecondSystemTimerClass::operator int (void) const
{
	return(timeGetTime());
}
