/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "coord.h"
#include "face.h"
#include "matrix3d.h"
#include "point.h"

#include "fire.hh"
#include "layer.hh"
#include "move.hh"
#include "visual.hh"
#include "zgrad.hh"



struct ILocomotion
{
	virtual ~ILocomotion(void) {}

	virtual void Link_To_Object(void *pointer) = 0;

	virtual bool Is_Moving(void) = 0;

	// The final destination.
	virtual Coord Destination(void) = 0;

	// The next cell on the way, or the current position if the unit stands still.
	virtual Coord Head_To_Coord(void) = 0;

	virtual MoveType Can_Enter_Cell(Cell cell) = 0;

	virtual bool Is_To_Have_Shadow(void) = 0;

	// The key of the image in the voxel cache. If it is set to -1, the image isn't cached.
	virtual Matrix3D Draw_Matrix(int *key) = 0;

	virtual Matrix3D Shadow_Matrix(int *key) = 0;

	virtual Point2D Draw_Point(void) = 0;

	virtual Point2D Shadow_Point(void) = 0;

	virtual VisualType Visual_Character(bool flag) = 0;

	virtual int Z_Adjust(void) = 0;

	virtual ZGradientType Z_Gradient(void) = 0;

	virtual bool Process(void) = 0;

	virtual void Move_To(Coord to) = 0;

	virtual void Stop_Moving(void) = 0;

	virtual void Do_Turn(DirType coord) = 0;

	virtual void Unlimbo(void) = 0;

	virtual void Tilt_Pitch_AI(void) = 0;

	virtual bool Power_On(void) = 0;

	virtual bool Power_Off(void) = 0;

	virtual bool Is_Powered(void) = 0;

	virtual bool Is_Ion_Sensitive(void) = 0;

	// Moves the unit to the next cell in this direction. Only hover units can be pushed.
	virtual bool Push(DirType dir) = 0;

	// Like Push, but the unit spins too.
	virtual bool Shove(DirType dir) = 0;

	virtual void Force_Track(int track, Coord coord) = 0;

	virtual LayerType In_Which_Layer(void) = 0;

	virtual void Force_Immediate_Destination(Coord coord) = 0;

	virtual void Force_New_Slope(int ramp) = 0;

	// Is_Moving is true as long as there is a destination, even if the unit is blocked.
	virtual bool Is_Moving_Now(void) = 0;

	// In leptons per frame.
	virtual int Apparent_Speed(void) = 0;

	virtual int Drawing_Code(void) = 0;

	virtual FireErrorType Can_Fire(void) = 0;

	// For aircraft: 0 is taking off, 1 landing, 2 moving and 3 none of these. Others return 0.
	virtual int Get_Status(void) = 0;

	virtual void Acquire_Hunter_Seeker_Target(void) = 0;

	virtual bool Is_Surfacing(void) = 0;

	// Pass a MarkType.
	virtual void Mark_All_Occupation_Bits(int mark) = 0;

	virtual bool Is_Moving_Here(Coord to) = 0;

	virtual bool Will_Jump_Tracks(void) = 0;

	virtual bool Is_Really_Moving_Now(void) = 0;

	virtual void Stop_Movement_Animation(void) = 0;

	// While it is locked, a vehicle doesn't return to the locomotor that it had before.
	virtual void Lock(void) = 0;

	virtual void Unlock(void) = 0;

	// These three are only used in sync reports.
	virtual int Get_Track_Number(void) = 0;

	virtual int Get_Track_Index(void) = 0;

	virtual int Get_Speed_Accum(void) = 0;
};
