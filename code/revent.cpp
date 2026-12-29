/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "revent.h"

#include "_map.h"
#include "_rules.h"
#include "coord.h"
#include "dsurface.h"
#include "globals.h"
#include "matrix3d.h"
#include "mouse.h"
#include "rules.h"
#include "savestream.h"
#include "vector.h"

#include <algorithm>

DynamicVectorClass<RadarEventClass *> RadarEventClass::RadarEvents;

Cell LastRadarEventCell(0,0);

const char * RadarEventNames[RADAREVENT_COUNT] = {
	"Combat Event",
	"Noncombat Event",
	"DropZone Event",
	"Base Attacked Event",
	"Harvester Attacked Event",
	"Enemy Sensed Event"
};


/// <summary>
/// Returns false if there is already an event of this type nearby.
/// </summary>
bool Submit_Radar_Event(RadarEventType event, Cell cell)
{
	if (Can_Suppress_Radar_Event(event)) {
		for (int index = 0; index < RadarEventClass::RadarEvents.Count(); index++) {
			if (RadarEventClass::RadarEvents[index]->Type == event) {
				if (cell.Distance_To(RadarEventClass::RadarEvents[index]->Location) < RadarEventClass::RadarEvents[index]->Get_Suppression_Distance()) {
					return(false);
				}
			}
		}
	}
	new RadarEventClass(event, cell);
	return(true);
}


void Plot_Radar_Event_Point(Point2D const & point)
{
	Map.Radar_Pixel(point);
}


bool Can_Suppress_Radar_Event(RadarEventType event)
{
	switch (event) {
		case RADAREVENT_COMBAT:
		case RADAREVENT_HARVESTER_ATTACKED:
		case RADAREVENT_ENEMY_SENSED:
			return(true);
	}
	return(false);
}


RadarEventClass::RadarEventClass(RadarEventType type, Cell cell):
	Type(type),
	RotationAngle((float)DEG_TO_RAD(45)),
	RotationSpeed(Rule->RadarEventRotationSpeed),
	ColorFactor(0),
	ColorSpeed(Rule->RadarEventColorSpeed),
	Location(cell),
	DurationTimer(0),
	VisibilityTimer(0),
	IsRotating(true),
	IsVisible(true)
{
	Offset = Map.Cell_To_Radar_Pixel(cell).TopLeft - Map.RadarRect.TopLeft;
	Radius = std::max(Offset.X, std::max(Offset.Y, std::max(Map.RadarRect.Width - Offset.X, Map.RadarRect.Height - Offset.Y)));
	LastRadarEventCell = cell;
	RadarEvents.Add(this);
}


RadarEventClass::~RadarEventClass(void)
{
	RadarEvents.Delete(this);
}


void Process_Radar_Events(void)
{
	for (int index = 0; index < RadarEventClass::RadarEvents.Count(); index++) {
		RadarEventClass::RadarEvents[index]->Process();
	}
}


void RadarEventClass::Process(void)
{
	if (IsVisible) {
		if (!IsRotating && VisibilityTimer == 0) {
			IsVisible = false;
		}

		Plot();
		Radius = std::max<float>(Radius - Rule->RadarEventSpeed, Rule->RadarEventMinRadius);
		float normalized_angle = RotationAngle + (M_PI / 4) - (int)((RotationAngle + (M_PI / 4)) * (2 / M_PI)) * M_PI / 2;
		if (IsRotating) {
			if (fabs(Radius - Rule->RadarEventMinRadius) < 0.01) {
				// Stop when the square is upright.
				if (normalized_angle < RotationSpeed) {
					RotationAngle = normalized_angle + RotationAngle;
					IsRotating = false;
					VisibilityTimer = Get_Visibility_Duration();
					DurationTimer = Get_Duration();
				} else {
					RotationAngle += RotationSpeed;
					RotationSpeed = std::max(Rule->RadarEventRotationSpeed * (1.0f / 3.0f), RotationSpeed - Rule->RadarEventRotationSpeed * 0.02f);
				}
			} else {
				RotationAngle = RotationSpeed + RotationAngle;
			}
		}

		if (RotationAngle > DEG_TO_RAD(360)) {
			RotationAngle -= DEG_TO_RAD(360);
		}

		ColorFactor += ColorSpeed;
		if (ColorFactor < 0.0f && ColorSpeed < 0.0f) {
			ColorSpeed = -ColorSpeed;
			ColorFactor = 0.0f;
		} else if (ColorFactor > 1.0f && ColorSpeed > 0.0f) {
			ColorSpeed = -ColorSpeed;
			ColorFactor = 1.0f;
		}
	}
}


void RadarEventClass::Draw_Events(void)
{
	for (int index = 0; index < RadarEvents.Count(); index++) {
		RadarEventClass * event = RadarEvents[index];
		if (event->VisibilityTimer > 0 || event->IsRotating) {
			event->Draw();
		}
	}
}


void RadarEventClass::Draw(void)
{
	Point2D event_rect[4];
	int i;

	Get_Event_Rect(event_rect);

	for (i = 0; i < ARRAY_SIZE(event_rect); i++) {
		event_rect[i] += Offset;
	}

	float color_factor = ColorFactor;

	int dy = abs(event_rect[0].Y - event_rect[1].Y);
	int dx = abs(event_rect[0].X - event_rect[1].X);
	int maxdist = std::max(dx, dy);

	float rate = (Radius * 2) * M_SQRT_2 / (float)maxdist * ColorSpeed;

	RGBClass color1 = Get_Max_Color();
	RGBClass color2 = Get_Min_Color();

	for (i = 0; i < ARRAY_SIZE(event_rect); i++) {
		Map.RadarSurface->Draw_Ping_Pong_Gradient_Line(Map.RadarSurface->Get_Rect(), event_rect[i], event_rect[(i + 1) % 4], color1, color2, rate, color_factor);
	}

	for (i = 0; i < ARRAY_SIZE(event_rect); i++) {
		Clip_Line_To_Rect(event_rect[i], event_rect[(i + 1) % 4], Map.RadarSurface->Get_Rect());
	}

	if (Map.RadarMode == RadarClass::RMODE_TACTICAL && Map.RadarState == RadarClass::RSTATE_ACTIVE) {
		for (i = 0; i < ARRAY_SIZE(event_rect); i++) {
			Map.LastDrawRect = Intersect(Union(Map.LastDrawRect, Rect(event_rect[i].X, event_rect[i].Y, 1, 1) + Map.RadarRect.TopLeft), Map.RadarRect);
		}
	}
}


void RadarEventClass::Remove_Finished(void)
{
	for (int index = RadarEvents.Count() - 1; index >= 0; index--) {
		if (RadarEventClass::RadarEvents[index]->DurationTimer == 0 && !RadarEvents[index]->IsRotating) {
			delete RadarEventClass::RadarEvents[index];
		}
	}
}


/// <summary>
/// Only checks whether there is already an event of this type nearby.
/// </summary>
bool Try_Suppress_Radar_Event(RadarEventType event, int, Cell cell)
{
	if (Can_Suppress_Radar_Event(event)) {
		for (int index = 0; index < RadarEventClass::RadarEvents.Count(); index++) {
			if (RadarEventClass::RadarEvents[index]->Type == event) {
				if (cell.Distance_To(RadarEventClass::RadarEvents[index]->Location) < RadarEventClass::RadarEvents[index]->Get_Suppression_Distance()) {
					return(true);
				}
			}
		}
	}
	return(false);
}


bool No_Radar_Events_Submitted(void)
{
	if (RadarEventClass::RadarEvents.Count() == 0) {
		return(true);
	}
	return(false);
}


void RadarEventClass::Plot(void)
{
	Point2D event_rect[4];
	int i;

	Get_Event_Rect(event_rect);

	for (i = 0; i < ARRAY_SIZE(event_rect); i++) {
		event_rect[i] += Offset;
	}

	for (i = 0; i < ARRAY_SIZE(event_rect); i++) {
		Map.RadarSurface->Plot_Line(Map.RadarSurface->Get_Rect(), event_rect[i], event_rect[(i + 1) % 4], Plot_Radar_Event_Point);
	}

	for (i = 0; i < ARRAY_SIZE(event_rect); i++) {
		Clip_Line_To_Rect(event_rect[i], event_rect[(i + 1) % 4], Map.RadarSurface->Get_Rect());
	}

	if (Map.RadarMode == RadarClass::RMODE_TACTICAL && Map.RadarState == RadarClass::RSTATE_ACTIVE) {
		for (i = 0; i < ARRAY_SIZE(event_rect); i++) {
			Map.LastDrawRect = Intersect(Union(Map.LastDrawRect, Rect(event_rect[i].X, event_rect[i].Y, 1, 1) + Map.RadarRect.TopLeft), Map.RadarRect);
		}
	}
}


void RadarEventClass::Get_Event_Rect(Point2D (& event_rect)[4]) const
{
	Matrix3D matrix;
	matrix.Make_Identity();
	matrix.Rotate_Z(RotationAngle);

	Vector3 vector(Radius, 0, 0);
	vector = matrix * vector;
	int x_radius = vector.X;
	int y_radius = vector.Y;

	event_rect[0] = Point2D(x_radius, y_radius);
	event_rect[1] = Point2D(-y_radius, x_radius);
	event_rect[2] = Point2D(-x_radius, -y_radius);
	event_rect[3] = Point2D(y_radius, -x_radius);
}


bool RadarEventClass::Save(SaveStreamClass & stream)
{

	int count = RadarEvents.Count();
	stream.Serialize(count);

	for (int index = 0; index < count; index++) {
		RadarEvents[index]->Serialize(stream);
	}

	stream.Serialize(LastRadarEventCell);

	return(!stream.Was_Error());
}


bool RadarEventClass::Load(SaveStreamClass & stream)
{
	for (int i = RadarEvents.Count() - 1; i >= 0; i--) {
		delete RadarEvents[i];
	}

	stream.Set_Context("RadarEventClass");

	int count = 0;
	stream.Serialize(count);
	if (!stream.Fits(count, 1)) {
		return(false);
	}

	for (int index = 0; index < count && !stream.Was_Error(); index++) {
		RadarEventClass * event = new RadarEventClass(RADAREVENT_NONE, Cell(0, 0));
		event->Serialize(stream);
	}

	stream.Serialize(LastRadarEventCell);

	return(!stream.Was_Error());
}


void RadarEventClass::Serialize(SaveStreamClass & stream)
{
	stream.Serialize(Type);
	stream.Serialize(Offset);
	stream.Serialize(Radius);
	stream.Serialize(RotationAngle);
	stream.Serialize(RotationSpeed);
	stream.Serialize(ColorFactor);
	stream.Serialize(ColorSpeed);
	stream.Serialize(Location);
	stream.Serialize(DurationTimer);
	stream.Serialize(VisibilityTimer);
	stream.Serialize(IsRotating);
	stream.Serialize(IsVisible);

}


RGBClass RadarEventClass::Get_Max_Color(void) const
{
	switch (Type) {
		case RADAREVENT_COMBAT:
		case RADAREVENT_BASE_ATTACKED:
		case RADAREVENT_HARVESTER_ATTACKED:
			return(RGBClass(255,128,0));

		case RADAREVENT_NONCOMBAT:
		case RADAREVENT_DROPZONE:
			return(RGBClass(0,255,0));

		default:
			return(RGBClass(255,255,0));
	}
}


RGBClass RadarEventClass::Get_Min_Color(void) const
{
	switch (Type) {
		case RADAREVENT_COMBAT:
		case RADAREVENT_BASE_ATTACKED:
		case RADAREVENT_HARVESTER_ATTACKED:
			return(RGBClass(128,0,0));

		case RADAREVENT_NONCOMBAT:
		case RADAREVENT_DROPZONE:
			return(RGBClass(0,128,0));

		default:
			return(RGBClass(128,128,0));
	}
}


int RadarEventClass::Get_Visibility_Duration(void)
{
	return(Rule->RadarEventVisibilityDurations[Type]);
}


int RadarEventClass::Get_Duration(void)
{
	return(Rule->RadarEventDurations[Type]);
}


int RadarEventClass::Get_Suppression_Distance(void)
{
	return(Rule->RadarEventSuppressionDistances[Type]);
}


void RadarEventClass::Clear(void)
{
	for (int i = RadarEvents.Count() - 1; i >= 0; i--) {
		delete RadarEvents[i];
	}
}
