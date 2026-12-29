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

/***************************************************************************
 **   C O N F I D E N T I A L --- W E S T W O O D   A S S O C I A T E S   **
 ***************************************************************************
 *                                                                         *
 *                 Project Name : LIBRARY                                  *
 *                                                                         *
 *                    File Name : DELAY.C                                  *
 *                                                                         *
 *                   Programmer : Christopher Yates                        *
 *                                                                         *
 *                  Last Update : 27 March, 1991   [CY]                    *
 *                                                                         *
 *-------------------------------------------------------------------------*
 * Functions:                                                              *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#include "always.h"

#include "delay.h"

#include "stimer.h"
#include "timer.h"


/// <summary>
/// Blocks the game for a time in ticks of the system timer (1/60 second).
/// </summary>
void Delay(int duration)
{
	CDTimerClass<SystemTimerClass> timer(duration);

	while (timer() != 0) {
		;
	}

#if (FALSE)
	while (duration--)
		Wait_Vert_Blank(VertBlank);
#endif
}

#if (FALSE)
void Vsync(void)
{
	Wait_Vert_Blank(VertBlank);
}
#endif


DelayTimerClass::DelayTimerClass(void) :
	Timer(0),
	IsActive(false),
	IsToCountUp(false)
{
}


bool DelayTimerClass::Is_Count_Up_Active(void) const
{
	if (IsActive && IsToCountUp) {
		return(true);
	}
	return(false);
}


bool DelayTimerClass::Is_Count_Down_Active(void) const
{
	if (IsActive && !IsToCountUp) {
		return(true);
	}
	return(false);
}


bool DelayTimerClass::Has_Ended(void) const
{
	if (!IsActive || Timer.Has_Completed()) {
		return(true);
	}

	return(false);
}


/// <summary>
/// For a door, true means that it is open. It stays true until Count_Down is called.
/// </summary>
bool DelayTimerClass::Is_Count_Up_Complete(void) const
{
	if (!IsActive && IsToCountUp == true) {
		return(true);
	}
	return(false);
}


/// <summary>
/// For a door, true means that it is closed. This is true for a new timer.
/// </summary>
bool DelayTimerClass::Is_Count_Down_Complete(void) const
{
	if (!IsActive && !IsToCountUp) {
		return(true);
	}
	return(false);
}


/// <summary>
/// Does nothing if the timer has already counted up. Starts again if it is still counting. Use
/// Reverse to change the direction halfway.
/// </summary>
/// <param name="duration">In minutes of game time.</param>
void DelayTimerClass::Count_Up(double duration)
{
	if (IsActive || IsToCountUp != true) {
		IsActive = true;
		Duration = duration * TICKS_PER_MINUTE;
		Timer = Duration;
		IsToCountUp = true;
	}
}


/// <summary>
/// Does nothing if the timer has already counted down. Starts again if it is still counting.
/// </summary>
/// <param name="duration">In minutes of game time.</param>
void DelayTimerClass::Count_Down(double duration)
{
	if (IsActive || IsToCountUp) {
		IsActive = true;
		Duration = duration * TICKS_PER_MINUTE;
		Timer = Duration;
		IsToCountUp = false;
	}
}


void DelayTimerClass::Reverse(void)
{
	if (IsActive) {
		Timer.Reverse();
		IsToCountUp = !IsToCountUp;
	}
}


void DelayTimerClass::End_Count_Up(void)
{
	IsActive = false;
	IsToCountUp = true;
}


void DelayTimerClass::End_Count_Down(void)
{
	IsActive = false;
	IsToCountUp = false;
}


/// <summary>
/// From 0 to 1, in the current direction. 1 if the timer isn't counting.
/// </summary>
double DelayTimerClass::Percent_Complete(void) const
{
	if (IsActive) {
		return(Timer.Progress());
	}
	return(1.0);
}


void DelayTimerClass::End_Count(void)
{
	if (Is_Count_Up_Active()) {
		End_Count_Up();
	}

	if (Is_Count_Down_Active()) {
		End_Count_Down();
	}
}
