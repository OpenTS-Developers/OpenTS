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

#include "object.h"
#include "rgb.h"
#include "vector3.h"


class ParticleTypeClass;
class ParticleSystemClass;


class ParticleClass : public ObjectClass
{
		typedef ObjectClass BASECLASS;

	public:
		ParticleClass(void);
		ParticleClass(ParticleTypeClass const * type, Coord const & origin, Coord const & target = COORD_NONE, ParticleSystemClass * partsys = NULL);
		virtual ~ParticleClass(void) override;

		virtual ClassID Class_ID(void) const override;

		virtual void Serialize(SaveStreamClass & stream) override;

		virtual RTTIType Fetch_RTTI(void) const override;

		virtual LayerType In_Which_Layer(void) const override;
		virtual ObjectTypeClass const * Class_Of(void) const override;
		virtual Cell const * Occupy_List(bool placement=false) const override;
		virtual void Draw_It(Point2D const & point, Rect const & cliprect) const override;
		virtual bool Mark(MarkType=MARK_CHANGE) override;

		virtual int Shape_Number(void) const;

		void Gas_Behavior_AI(void);
		void Railgun_Behavior_AI(void);
		void Smoke_Behavior_AI(void);
		void Spark_Behavior_AI(void);
		void Fire_Behavior_AI(void);
		void Web_Behavior_AI(void);
		void Behavior_AI(void);

		void Smoke_Motion_AI(void);
		void Gas_Motion_AI(void);
		void Fire_Motion_AI(void);
		void Motion_AI(void);

	public:
		ParticleTypeClass const * Class;

		RGBClass Color;
		int ColorIndex;
		// 0 to 1, from the color at ColorIndex to the next one.
		double ColorAccum;

		// In leptons per frame.
		Coord GasDrift;
		Vector3 GasVelocity;

		float Speed;

		// Fire uses the direction between these two on the screen to choose its frames.
		Coord FireTarget;
		Coord FireOrigin;
		Coord FireMoveDelta;

		// Has a length of 1, except for sparks. Theirs is the speed in leptons per frame.
		Vector3 MovementDirection;

		/*
		**	Particle position as a float vector, used by railgun
		**	for extra precision.
		*/
		Vector3 PrecisePosition;

		ParticleSystemClass * System;

		// Frames left.
		unsigned short RemainingEC;
		// Frames until the next damage.
		unsigned short RemainingDC;
		// Game frames per frame of the animation.
		char StateAIAdvance;
		// Unused.
		bool IsFireBelowGround;
		// Frame of the animation.
		char StateAI;

		// 0, 25, 50 or 75.
		signed char Translucency;

		bool IsToDie;

	private:
		// In leptons, by wind direction.
		static LEPTON SmokeWindX[FACING_COUNT];
		static LEPTON SmokeWindY[FACING_COUNT];

		static LEPTON GasWindX[FACING_COUNT];
		static LEPTON GasWindY[FACING_COUNT];
};
