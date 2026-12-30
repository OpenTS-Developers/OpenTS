/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "classids.h"
#include "coord.h"
#include "iloco.h"
#include "persist.h"

#include <memory>

class FootClass;
class SaveStreamClass;

ClassID Locomotion_Class_ID(ILocomotion * locomotion);

std::unique_ptr<ILocomotion> Create_Locomotor(ClassID const & classid);

std::unique_ptr<ILocomotion> Load_Locomotor(SaveStreamClass & stream);


class LocomotionClass : public IPersistent, public ILocomotion
{
	public:
		LocomotionClass(void);
		virtual ~LocomotionClass(void) override;

		virtual bool Load(SaveStreamClass & stream) override;
		virtual bool Save(SaveStreamClass & stream, bool cleardirty) override;

		virtual void Link_To_Object(void *object) override;
		virtual bool Is_Moving(void) override;
		virtual Coord Destination(void) override;
		virtual Coord Head_To_Coord(void) override;
		virtual MoveType Can_Enter_Cell(Cell cell) override;
		virtual bool Is_To_Have_Shadow(void) override;
		virtual Matrix3D Draw_Matrix(int *key) override;
		virtual Matrix3D Shadow_Matrix(int *key) override;
		virtual Point2D Draw_Point(void) override;
		virtual Point2D Shadow_Point(void) override;
		virtual VisualType Visual_Character(bool flag) override;
		virtual int Z_Adjust(void) override;
		virtual ZGradientType Z_Gradient(void) override;
		virtual bool Process(void) override;
		virtual void Move_To(Coord to) override;
		virtual void Stop_Moving(void) override;
		virtual void Do_Turn(DirType coord) override;
		virtual void Unlimbo(void) override;
		virtual void Tilt_Pitch_AI(void) override;
		virtual bool Power_On(void) override;
		virtual bool Power_Off(void) override;
		virtual bool Is_Powered(void) override;
		virtual bool Is_Ion_Sensitive(void) override;
		virtual bool Push(DirType dir) override;
		virtual bool Shove(DirType dir) override;
		virtual void Force_Track(int track, Coord coord) override;
		virtual void Force_Immediate_Destination(Coord coord) override;
		virtual void Force_New_Slope(int ramp) override;
		virtual bool Is_Moving_Now(void) override {return(Is_Moving());}
		virtual int Apparent_Speed(void) override;
		virtual int Drawing_Code(void) override;
		virtual FireErrorType Can_Fire(void) override;
		virtual int Get_Status() override {return(0);}
		virtual void Acquire_Hunter_Seeker_Target(void) override {}
		virtual bool Is_Surfacing() override {return(false);}
		virtual void Mark_All_Occupation_Bits(int mark) override {}
		virtual bool Is_Moving_Here(Coord to) override {return(false);}
		virtual bool Will_Jump_Tracks(void) override {return(false);}
		virtual bool Is_Really_Moving_Now(void) override {return(Is_Moving_Now());}
		virtual void Stop_Movement_Animation(void) override {}
		virtual void Lock(void) override {}
		virtual void Unlock(void) override {}
		virtual int Get_Track_Number(void) override {return(-1);}
		virtual int Get_Track_Index(void) override {return(-1);}
		virtual int Get_Speed_Accum(void) override {return(-1);}


		virtual void Serialize(SaveStreamClass & stream);

		virtual void Post_Load(void) override;

	protected:

		bool Save_Members(SaveStreamClass & stream, bool cleardirty);
		bool Load_Members(SaveStreamClass & stream);

	protected:
		FootClass *LinkedTo;

		bool IsPowered;

		bool Dirty;
};
