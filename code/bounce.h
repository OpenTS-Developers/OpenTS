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
#include "matrix3d.h"
#include "quat.h"
#include "vector3.h"


enum BounceResultType {
	BOUNCE_MOVING,
	BOUNCE_IMPACT,
	BOUNCE_SETTLED,
};


class BounceClass
{
	public:
		BounceClass(void) :
			Elasticity(0),
			Gravity(0),
			MaxVelocity(0),
			MyCoord(0, 0, 0),
			Velocity(0, 0, 0),
			Rotation(0.0, 0.0, 0.0, 1.0),
			AngularVelocity(0.0, 0.0, 0.0, 1.0)
		{

		}

		void Init(Coord const & coord, double elasticity, double, double min_speed, double max_speed);
		void Init(Coord const & coord, double elasticity, double gravity, double max_velocity, Vector3 const & velocity, double rotation);

		Coord Get_Bounce_Coord(void) const;
		Matrix3D Get_Matrix(void) const;
		double Get_Remaining_Motion(void) const;
		BounceResultType AI(void);

		template<typename S>
		void Serialize(S & stream)
		{
			stream.Serialize(Elasticity);
			stream.Serialize(Gravity);
			stream.Serialize(MaxVelocity);
			stream.Serialize(MyCoord);
			stream.Serialize(Velocity);
			stream.Serialize(Rotation);
			stream.Serialize(AngularVelocity);
		}

	public:
		// The share of the speed that is left after an impact.
		double Elasticity;

		// In leptons per frame, each frame.
		double Gravity;

		double MaxVelocity;

		Vector3 MyCoord;

		Vector3 Velocity;

		Quaternion Rotation;

		// The rotation per frame.
		Quaternion AngularVelocity;
};
