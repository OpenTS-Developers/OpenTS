/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "bounce.h"

#include "_map.h"
#include "_tactica.h"
#include "building.h"
#include "builtype.h"
#include "ccrand.h"
#include "cell.h"
#include "detmath.h"
#include "map.h"
#include "tactical.h"
#include "vector3.h"

/// <summary>
/// Throws the object up in a random direction.
/// </summary>
void BounceClass::Init(Coord const & coord, double elasticity, double, double min_speed, double max_speed)
{
	Vector3 launch_velocity;

	double launch_speed = Random_Double(min_speed,max_speed) * 3.0;
	double azimuth = Random_Double(0.0, 1.0) * DEG_TO_RAD(360);
	double elevation = Random_Double(1.0, 2.0) * DEG_TO_RAD(45);

	launch_velocity.X = DetMath::cos(elevation) * DetMath::cos(azimuth) * launch_speed;
	launch_velocity.Y = DetMath::cos(elevation) * DetMath::sin(azimuth) * launch_speed;
	launch_velocity.Z = DetMath::sin(elevation) * launch_speed;

	Init(coord, elasticity, 3.0, 0.0, launch_velocity, 0.0);
}


/// <param name="velocity">In leptons per frame.</param>
/// <param name="rotation">In radians per frame, around a random axis.</param>
void BounceClass::Init(Coord const & coord, double elasticity, double gravity, double max_velocity, Vector3 const & velocity, double rotation)
{
	Elasticity = elasticity;
	Gravity = gravity;
	MaxVelocity = max_velocity;
	MyCoord.X = coord.X;
	MyCoord.Y = coord.Y;
	MyCoord.Z = coord.Z;
	Velocity = velocity;

	Vector3 rotation_axis(
		Random_Pick(-65535, 65535) * (1.0f / 65535.0f),
		Random_Pick(-65535, 65535) * (1.0f / 65535.0f),
		Random_Pick(-65535, 65535) * (1.0f / 65535.0f)
	);

	rotation_axis = Normalize(rotation_axis);
	AngularVelocity = Axis_To_Quat(rotation_axis, rotation);
	Matrix3D identity_matrix;
	identity_matrix.Make_Identity();
	Rotation = Build_Quaternion(identity_matrix);
}


Coord BounceClass::Get_Bounce_Coord(void) const
{
	return(Coord(MyCoord.X, MyCoord.Y, MyCoord.Z));
}


Matrix3D BounceClass::Get_Matrix(void) const
{
	return(Build_Matrix3D(Rotation));
}


double BounceClass::Get_Remaining_Motion(void) const
{
	Coord coord(MyCoord.X, MyCoord.Y, MyCoord.Z);

	int height = MyCoord.Z - Map.Get_Height_GL(coord);
	if (Map[coord].IsUnderBridge && height >= BRIDGE_LEPTON_HEIGHT) {
		height -= BRIDGE_LEPTON_HEIGHT;
	}
	return(Point3D(Velocity.X, Velocity.Y, height * Gravity + Velocity.Z).Length());
}


BounceResultType BounceClass::AI(void)
{
	BounceResultType bounce_result = BOUNCE_MOVING;

	Vector3 & position = MyCoord;
	Vector3 & velocity = Velocity;
	Vector3 old_position = position;
	Vector3 old_velocity = velocity;
	double elasticity = Elasticity;
	double max_velocity = MaxVelocity;

	velocity.Z = Velocity.Z - Gravity;

	if (max_velocity > 0.0) {
		double speed = velocity.Length();
		if (speed > max_velocity) {
			velocity *= (float)(speed / speed);
		}
	}

	Point3D previous_coord(position.X, position.Y, position.Z);
	position += velocity;
	Coord current_coord(position.X, position.Y, position.Z);

	int ground_height = Map.Get_Height_GL(current_coord);
	int bridge_height = BRIDGE_LEPTON_HEIGHT + ground_height;
	CellClass * cellptr = &Map[current_coord];

	bool hit_bridge_top = false;
	bool hit_bridge_bottom = false;
	// Check if the object has hit a bridge from above or below.
	if (cellptr->IsUnderBridge || Map[(Coord const &)previous_coord].IsUnderBridge) {
		if (current_coord.Z >= bridge_height) {
			if (previous_coord.Z < bridge_height) {
				hit_bridge_bottom = true;
			}
		} else if (previous_coord.Z >= bridge_height) {
			hit_bridge_top = true;
		}
	}

	bool hit_obstacle = false;
	if (!hit_bridge_top && !hit_bridge_bottom) {
		// Buildings and walls count as 150 leptons high.
		if (ground_height <= position.Z && position.Z - 150.0f < ground_height) {
			BuildingClass * building = cellptr->Cell_Building();
			if (building == NULL && !cellptr->Has_Wall_Or_Gate(OVERLAY_NONE, FACING_NONE)) {
				hit_obstacle = false;
			} else {
				hit_obstacle = true;
				if (building != NULL) {
					if (building->Class->IsLaserFence && building->LaserFenceFrame >= 8) {
						hit_obstacle = false;
					}
					if (building->Considered_Vehicle()) {
						hit_obstacle = false;
					}
				}
			}

		}
	}

	float ground_z = (float)ground_height;
	bool has_impact = true;
	if (position.Z >= ground_z) {
		if (!hit_bridge_top && !hit_bridge_bottom && !hit_obstacle) {
			has_impact = false;
		}
	}
	if (has_impact) {
		if (hit_bridge_top) {
			position.Z = (float)bridge_height;
		} else if (hit_bridge_bottom) {
			position.Z = (float)(bridge_height - 20);	// A bridge is 20 leptons thick.
		} else {
			if ((ground_height - 100) < position.Z) {
				position.Z = ground_z;
			}
		}

		{
			Matrix3D slope_matrix;
			Matrix3D inverse_slope_matrix = Matrix3D::Orthogonal_Inverse(
				slope_matrix = Get_Slope_Matrix(TacticalMap->Get_Cell_Ramp(current_coord)));
			// The matrix has the Y axis in the other direction.
			Vector3 bounce_velocity(velocity.X, -velocity.Y, velocity.Z);
			bounce_velocity = inverse_slope_matrix.Rotate_Vector(bounce_velocity);
			bounce_velocity *= (float)elasticity;
			bounce_velocity.Z = -bounce_velocity.Z;
			bounce_velocity = slope_matrix.Rotate_Vector(bounce_velocity);
			velocity.X = bounce_velocity.X;
			velocity.Y = -bounce_velocity.Y;
			velocity.Z = bounce_velocity.Z;
		}

		AngularVelocity[0] = -AngularVelocity[0];
		AngularVelocity[1] = -AngularVelocity[1];
		AngularVelocity[2] = -AngularVelocity[2];

		{
			Coord impact_coord(MyCoord.X, MyCoord.Y, MyCoord.Z);
			Coord previous_impact_coord(old_position.X, old_position.Y, old_position.Z);
			int previous_cell_height = Map[(Coord const &)previous_impact_coord].Height;
			// A cliff of 2 or more levels: bounce back from it.
			if (Map[(Coord const &)impact_coord].Height - previous_cell_height >= 2) {
				if (old_velocity.Z < -0.0002 && MyCoord.Z > old_position.Z
					|| old_velocity.Z >= -0.0003 && (old_velocity.Z + old_position.Z + 1.0f < MyCoord.Z)) {

					position = old_position;
					velocity = old_velocity;

					FacingType bounce_facing = Map[(Coord const &)impact_coord].Bounce_Direction((Coord const &)previous_impact_coord);
					if (bounce_facing != FACING_NONE) {
						Matrix3D bounce_matrix = Get_Bounce_Matrix(bounce_facing);
						velocity = bounce_matrix * velocity;
						velocity *= Elasticity;
					}
				}
			}
		}

		bounce_result = BOUNCE_IMPACT;
	}

	Rotation = Rotation * AngularVelocity;

	double remaining_motion = Get_Remaining_Motion();
	if (remaining_motion < 2.5) {
		bounce_result = BOUNCE_SETTLED;
	}
	return(bounce_result);
}
