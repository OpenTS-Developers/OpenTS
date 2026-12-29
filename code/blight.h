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

#include "blight.hh"

class BuildingLightClass : public ObjectClass
{
		typedef ObjectClass BASECLASS;

	public:
		BuildingLightClass(TechnoClass * owner = NULL);
		virtual ~BuildingLightClass(void) override;

		virtual ClassID Class_ID(void) const override;

		virtual void Serialize(SaveStreamClass & stream) override;

		/*---------------------------------------------------------------------
		**	Member function prototypes.
		*/
		virtual ObjectTypeClass const * Class_Of(void) const override;
		virtual void Compute_CRC(CRCEngine & crc) const override;
		virtual void Detach(AbstractClass const * target, bool all = true) override;
		virtual RTTIType Fetch_RTTI(void) const override {return(RTTI_LIGHT);}
		virtual LayerType In_Which_Layer(void) const override;

		/*
		**	Object entry and exit from the game system.
		*/
		virtual bool Limbo(void) override;
		virtual bool Unlimbo(Coord const & , Dir256 facing=DIR_N) override;

		/*
		**	Display and rendering support functionality. Supports imagery and how
		**	object interacts with the map and thus indirectly controls rendering.
		*/
		virtual void Draw_It(Point2D const & point, Rect const & cliprect) const override;

		/*
		**	AI.
		*/
		virtual void AI(void) override;

		void Init_Rotation_Arc(TechnoClass * obj);
		void Set_Behavior_Type(LightBehaviorType type);
		int Detection_Radius(void) const;
		int Sweep_Stage(void) const;

	public:
		// Current angle in radians, despite the name.
		double Speed;

		// LIGHT_BEHAVIOR_SWEEP turns RotationTarget around this point.
		Coord RotationPivot;

		// Position of the light at angle 0.
		Coord RotationTarget;

		// Change of the angle per game frame, despite the name.
		double Acceleration;

		// True while the angle grows.
		bool IsOppositeDirection;

		// A LightBehaviorType.
		int Behavior;

		// Only for LIGHT_BEHAVIOR_FOLLOW.
		TechnoClass * Target;

		TechnoClass * Owner;
};
