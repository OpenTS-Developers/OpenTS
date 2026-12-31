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

#pragma once

#include "ftimer.h"
#include "timer.h"

class DelayTimerClass
{
	public:
		DelayTimerClass(void);

		bool Is_Count_Up_Active(void) const;
		bool Is_Count_Down_Active(void) const;

		bool Has_Ended(void) const;

		bool Is_Count_Up_Complete(void) const;
		bool Is_Count_Down_Complete(void) const;

		void Count_Up(double rate);
		void Count_Down(double rate);

		void Reverse(void);

		void End_Count_Up(void);
		void End_Count_Down(void);

		double Percent_Complete(void) const;

		void End_Count(void);

		void AI(void) {if (Has_Ended()) {End_Count();}}
		bool Is_Door_Opening(void) const {return(Is_Count_Up_Active());};
		bool Is_Door_Closing(void) const {return(Is_Count_Down_Active());};
		void Open_Door(double const & rate) {Count_Up(rate);}
		void Close_Door(double const & rate) {Count_Down(rate);}
		bool Is_Door_Open(void) const {return(Is_Count_Up_Complete());};
		bool Is_Door_Closed(void) const {return(Is_Count_Down_Complete());};
		bool Is_Ready_To_Open(void) const {return(!Is_Count_Up_Active() && !Is_Count_Down_Active() && !Is_Count_Up_Complete());}
		// Always false.
		bool Is_Ready_To_Close(void) const {return(!Is_Count_Up_Active() && !Is_Count_Down_Active() && !Is_Count_Up_Complete() && !Is_Count_Down_Complete());}

		template<typename S>
		void Serialize(S & stream)
		{
			stream.Serialize(Duration);
			stream.Serialize(Timer);
			stream.Serialize(IsActive);
			stream.Serialize(IsToCountUp);
		}

	private:
		double Duration = 0.0;	// In frames.

		ProgressTimerClass<FrameTimerClass> Timer;

		bool IsActive;

		// After the end, the direction of the last count.
		bool IsToCountUp;
};
