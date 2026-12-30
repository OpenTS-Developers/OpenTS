/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "_rules.h"
#include "coord.h"
#include "ftimer.h"
#include "rgb.h"
#include "timer.h"
#include "win.h"

#include "revent.hh"

class SaveStreamClass;
template<class T> class DynamicVectorClass;

class RadarEventClass
{
	public:
		static bool Save(SaveStreamClass & stream);
		static bool Load(SaveStreamClass & stream);

	public:
		RadarEventClass(RadarEventType event, Cell cell);
		~RadarEventClass(void);

		void Serialize(SaveStreamClass & stream);

		void Process(void);
		void Draw(void);
		void Plot(void);
		int Get_Visibility_Duration(void);
		int Get_Duration(void);
		int Get_Suppression_Distance(void);
		RGBClass Get_Max_Color(void) const;
		RGBClass Get_Min_Color(void) const;
		void Get_Event_Rect(Point2D (& event_rect)[4]) const;

		static void Draw_Events(void);
		static void Remove_Finished(void);
		static void Clear(void);

	public:
		RadarEventType Type;

		Point2D Offset;	// Pixels from the top left corner of the radar.

		float Radius;	// Pixels from the center to a corner.

		float RotationAngle;	// Radians.

		float RotationSpeed;	// Radians per frame.

		float ColorFactor;	// 0 to 1.

		float ColorSpeed;	// Per frame.

		Cell Location;

		CDTimerClass<FrameTimerClass> DurationTimer;

		CDTimerClass<FrameTimerClass> VisibilityTimer;

		bool IsRotating;

		bool IsVisible;

		static DynamicVectorClass<RadarEventClass *> RadarEvents;
};


void Process_Radar_Events(void);
bool Submit_Radar_Event(RadarEventType event, Cell cell);
bool Can_Suppress_Radar_Event(RadarEventType event);
bool Try_Suppress_Radar_Event(RadarEventType event, int, Cell cell);
bool No_Radar_Events_Submitted(void);

extern Cell LastRadarEventCell;
