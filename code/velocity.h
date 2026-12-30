/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "detmath.h"
#include "face.h"

#include <cmath>


template <typename T>
class TVelocity2D
{
	public:
		TVelocity2D(void) = default;
		TVelocity2D(T x, T y)
		{
			X = x;
			Y = y;
		}

		T Speed(void) const
		{
			return(std::sqrt(X * X + Y * Y));
		}

		void Set_Yaw(DirType const & yaw)
		{
			Nonzero_Check();
			T horizontal_speed = Speed();
			X = horizontal_speed * DetMath::cos(yaw.As_Radian());
			// Y goes down on the map, but angles go up.
			Y = -horizontal_speed * DetMath::sin(yaw.As_Radian());
		}

		void Yaw(TVelocity2D const & towards, DirType const & rate)
		{
			DirType current_yaw = Get_Yaw();
			DirType desired_yaw = towards.Get_Yaw();
			current_yaw.Turn(desired_yaw, rate);
			Set_Yaw(current_yaw);
		}

		DirType Get_Yaw(void) const
		{
			return(DetMath::atan2((double)-Y, (double)X));
		}

		// Without a speed there is no direction to change.
		void Nonzero_Check(void)
		{
			if (X == 0 && Y == 0) {
				X = 100;
			}
		}

		template<typename S>
		void Serialize(S & stream)
		{
			stream.Serialize(X);
			stream.Serialize(Y);
		}

	public:
		T X = T(0);
		T Y = T(0);
};


template <typename T>
class TVelocity3D : public TVelocity2D<T>
{
		typedef TVelocity2D<T> BASECLASS;

	public:
		using BASECLASS::X;
		using BASECLASS::Y;

		TVelocity3D(void) = default;
		TVelocity3D(const TVelocity3D & velocity) : BASECLASS(velocity), Z(velocity.Z) {}
		// Careful: the pitch comes first here, but second in the next one. Both turn the yaw the
		// other way around than Set_Yaw.
		TVelocity3D(Dir256 pitch, Dir256 yaw, T magnitude);
		TVelocity3D(DirType const & yaw, DirType const & pitch, T magnitude);
		TVelocity3D(double angle, T magnitude);
		TVelocity3D(T x, T y, T z) : BASECLASS(TVelocity2D<T>(x, y)), Z(z) {}

		void Set(T x, T y, T z)
		{
			X = x;
			Y = y;
			Z = z;
		}

		T Horizontal_Speed(void) const { return(std::sqrt(X * X + Y * Y)); }

		T Speed(void) const { return(std::sqrt(X * X + Y * Y + Z * Z)); }

		// DIR_E is level, DIR_N straight up and DIR_S straight down.
		void Set_Pitch(DirType const & pitch)
		{
			double current_pitch = Get_Pitch().As_Radian();
			T speed = Speed();
			if (current_pitch != 0) {
				X /= DetMath::cos(current_pitch);
				Y /= DetMath::cos(current_pitch);
			}
			X *= DetMath::cos(pitch.As_Radian());
			Y *= DetMath::cos(pitch.As_Radian());
			Z = speed * DetMath::sin(pitch.As_Radian());
		}

		void Pitch(DirType const & towards, DirType const & rate)
		{
			DirType current_pitch = Get_Pitch();
			current_pitch.Turn(towards, rate);
			Set_Pitch(current_pitch);
		}

		void Set_Speed(T speed)
		{
			Nonzero_Check();
			T speed_ratio = speed / Speed();
			X *= speed_ratio;
			Y *= speed_ratio;
			Z *= speed_ratio;
		}

		DirType Get_Pitch(void) const
		{
			return(DetMath::atan2((double)Z, Horizontal_Speed()));
		}

		void Nonzero_Check(void)
		{
			if (X == 0 && Y == 0 && Z == 0) {
				X = 100;
			}
		}

		TVelocity3D & operator += (const TVelocity3D & velocity)
		{
			X += velocity.X;
			Y += velocity.Y;
			Z += velocity.Z;
			return(*this);
		}

		TVelocity3D & operator *= (double scale)
		{
			X *= scale;
			Y *= scale;
			Z *= scale;
			return(*this);
		}

		template<typename S>
		void Serialize(S & stream)
		{
			BASECLASS::Serialize(stream);
			stream.Serialize(Z);
		}

	public:
		T Z = T(0);
};


template <typename T>
TVelocity3D<T>::TVelocity3D(Dir256 pitch, Dir256 yaw, T magnitude)
	: BASECLASS(
		TVelocity2D<T>(
			DetMath::cos(DirType(pitch).As_Radian()) * DetMath::cos(DirType(yaw).As_Radian()) * magnitude,
			DetMath::cos(DirType(pitch).As_Radian()) * DetMath::sin(DirType(yaw).As_Radian()) * magnitude)),
		Z(DetMath::sin(DirType(pitch).As_Radian()) * magnitude)
{
}


template <typename T>
TVelocity3D<T>::TVelocity3D(DirType const & yaw, DirType const & pitch, T magnitude)
	: BASECLASS(
		TVelocity2D<T>(
			DetMath::cos(yaw.As_Radian()) * DetMath::cos(pitch.As_Radian()) * magnitude,
			DetMath::sin(yaw.As_Radian()) * DetMath::cos(pitch.As_Radian()) * magnitude)),
		Z(DetMath::sin(pitch.As_Radian()) * magnitude)
{
}


template <typename T>
TVelocity3D<T>::TVelocity3D(double angle, T magnitude)
{
	X = magnitude * DetMath::cos(angle);
	Y = -(magnitude * DetMath::sin(angle));
	Z = 0;
}
