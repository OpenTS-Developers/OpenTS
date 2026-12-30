/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "loco.h"

#include "_map.h"
#include "_tactica.h"
#include "cell.h"
#include "classfactory.h"
#include "coord.h"
#include "foot.h"
#include "globals.h"
#include "map.h"
#include "saveload.h"
#include "savestream.h"
#include "swizzle.h"
#include "tactical.h"

#include "fire.hh"
#include "move.hh"
#include "visual.hh"
#include "zgrad.hh"

#include <cassert>
#include <typeinfo>



LocomotionClass::LocomotionClass(void) :
	LinkedTo(NULL),
	IsPowered(true),
	Dirty(true)
{
}


LocomotionClass::~LocomotionClass(void)
{
	LinkedTo = NULL;
}


void LocomotionClass::Link_To_Object(void *pointer)
{
	LinkedTo = (FootClass *)pointer;
}


Matrix3D LocomotionClass::Draw_Matrix(int *key)
{
	Matrix3D draw_matrix(true);

	draw_matrix.Rotate_Z(LinkedTo->PrimaryFacing.Current().As_Radian32());

	if (key && *key != -1) {
		// The key gets 5 bits for the direction.
		*key *= 32;
		*key |= LinkedTo->PrimaryFacing.Current().As_Dir32();
	}
	return(draw_matrix);
}


Matrix3D LocomotionClass::Shadow_Matrix(int *key)
{
	int ramp = Map[LinkedTo->Get_Coord()].Ramp;

	Matrix3D draw_matrix(Get_Slope_Matrix(ramp));
	draw_matrix.Rotate_Z(LinkedTo->PrimaryFacing.Current().As_Radian32());

	if (key && *key != -1) {
		*key = 32 * (ramp + (*key << 6));
		*key |= LinkedTo->PrimaryFacing.Current().As_Dir32();
	}
	return(draw_matrix);
}


// The shadow stays on the ground.
Point2D LocomotionClass::Shadow_Point(void)
{
	Point2D pt;

	pt.X = 0;
	pt.Y = TacticalMap->Z_Lepton_To_Pixel(LinkedTo->HeightAGL);

	return(pt);
}


bool LocomotionClass::Power_On(void)
{
	IsPowered = true;
	// Derived classes can have more conditions.
	return(Is_Powered());
}


bool LocomotionClass::Power_Off(void)
{
	IsPowered = false;
	return(Is_Powered());
}


bool LocomotionClass::Is_Powered(void)
{
	return(IsPowered);
}


bool LocomotionClass::Is_Ion_Sensitive(void)
{
	return(false);
}


/// <summary>
/// Returns null if the class isn't a locomotor. Call Link_To_Object before you use it.
/// </summary>
std::unique_ptr<ILocomotion> Create_Locomotor(ClassID const & classid)
{
	std::unique_ptr<IPersistent> object = Create_Object(classid);
	ILocomotion * const locomotion = dynamic_cast<ILocomotion *>(object.get());
	if (locomotion != nullptr) {
		object.release();
	}
	return(std::unique_ptr<ILocomotion>(locomotion));
}


std::unique_ptr<ILocomotion> Load_Locomotor(SaveStreamClass & stream)
{
	return(Load_Object_As<ILocomotion>(stream));
}


ClassID Locomotion_Class_ID(ILocomotion * locomotion)
{
	IPersistent const * const persist = dynamic_cast<IPersistent const *>(locomotion);
	return(persist != nullptr ? persist->Class_ID() : ClassID());
}


bool LocomotionClass::Save(SaveStreamClass & stream, bool cleardirty)
{
	return(Save_Members(stream, cleardirty));
}


bool LocomotionClass::Load(SaveStreamClass & stream)
{
	return(Load_Members(stream));
}


bool LocomotionClass::Save_Members(SaveStreamClass & stream, bool cleardirty)
{
	SwizzleIDType id = Swizzler.ID_Of(this);
	stream.Serialize(id);
	Serialize(stream);
	if (!stream.Was_Error() && cleardirty) {
		Dirty = false;
	}
	return(!stream.Was_Error());
}


bool LocomotionClass::Load_Members(SaveStreamClass & stream)
{
	SwizzleIDType id = 0;
	stream.Serialize(id);
	if (stream.Was_Error()) {
		return(false);
	}
	assert(id != 0);
	Swizzle_Here_I_Am(id, this);

	char const * const outertype = stream.Context_Type();
	SwizzleIDType const outerid = stream.Context_ID();
	stream.Set_Context(typeid(*this).name(), id);
	Serialize(stream);
	stream.Set_Context(outertype, outerid);

	return(!stream.Was_Error());
}


void LocomotionClass::Serialize(SaveStreamClass & stream)
{
	stream.Serialize(LinkedTo);
	stream.Serialize(IsPowered);
	stream.Serialize(Dirty);
}


void LocomotionClass::Post_Load(void)
{
}


bool LocomotionClass::Push(DirType dir)
{
	return(false);
}


bool LocomotionClass::Shove(DirType dir)
{
	return(false);
}


void LocomotionClass::Tilt_Pitch_AI(void)
{
}


int LocomotionClass::Z_Adjust(void)
{
	return(0);
}


ZGradientType LocomotionClass::Z_Gradient(void)
{
	return(ZGRAD_90DEG);
}


VisualType LocomotionClass::Visual_Character(bool flag)
{
	return(VISUAL_NORMAL);
}


Point2D LocomotionClass::Draw_Point(void)
{
	Point2D pt;
	pt.X = 0;
	pt.Y = 0;
	return(pt);
}


bool LocomotionClass::Is_To_Have_Shadow(void)
{
	return(true);
}


MoveType LocomotionClass::Can_Enter_Cell(Cell cell)
{
	return(MOVE_OK);
}


void LocomotionClass::Force_Immediate_Destination(Coord coord)
{
}


void LocomotionClass::Force_Track(int track, Coord coord)
{
}


void LocomotionClass::Unlimbo(void)
{
}


void LocomotionClass::Do_Turn(DirType coord)
{
}


void LocomotionClass::Stop_Moving(void)
{
}


void LocomotionClass::Move_To(Coord to)
{
}


bool LocomotionClass::Process(void)
{
	return(true);
}


Coord LocomotionClass::Destination(void)
{
	Coord coord;
	coord.X = COORD_NONE.X;
	coord.Y = COORD_NONE.Y;
	coord.Z = COORD_NONE.Z;
	return(coord);
}


Coord LocomotionClass::Head_To_Coord(void)
{
	return(LinkedTo->PositionCoord);
}


bool LocomotionClass::Is_Moving(void)
{
	return(false);
}


void LocomotionClass::Force_New_Slope(int ramp)
{
}


int LocomotionClass::Drawing_Code(void)
{
	return(0);
}


FireErrorType LocomotionClass::Can_Fire(void)
{
	return(FIRE_OK);
}


int LocomotionClass::Apparent_Speed(void)
{
	return(LinkedTo->Current_Speed());
}
