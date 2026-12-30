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

#include "bounce.h"
#include "object.h"

class VoxelAnimTypeClass;
class ParticleSystemClass;
class HouseClass;
class Coord;

class VoxelAnimClass : public ObjectClass, public BounceClass
{
		typedef ObjectClass BASECLASS;

	public:
		/*---------------------------------------------------------------------
		**	Constructors, Destructors, and overloaded operators.
		*/
		VoxelAnimClass(void);
		VoxelAnimClass(VoxelAnimTypeClass const * type, Coord const & coord, HouseClass * house = NULL);
		virtual ~VoxelAnimClass(void) override;

		virtual ClassID Class_ID(void) const override;

		virtual void Serialize(SaveStreamClass & stream) override;

		virtual RTTIType Fetch_RTTI(void) const override;
		virtual void Compute_CRC(CRCEngine & crc) const override;

		virtual bool Render(Rect &cliprect, bool forced, bool extras_only) const override;
		virtual void Draw_It(Point2D const &point, Rect const &cliprect) const override;
		virtual void AI(void) override;
		virtual LayerType In_Which_Layer(void) const override;
		virtual ObjectTypeClass const * Class_Of(void) const override;
		virtual Cell const * Occupy_List(bool placement=false) const override;

		static void Init_Clear(void);

		void Make_Invisible(void) {IsInvisible = true;}
		void Make_Visible(void) {IsInvisible = false;}

	public:

		VoxelAnimTypeClass * Class;

		ParticleSystemClass * AttachedParticleSys;

		HouseClass * House;

		bool IsToDie;

		bool IsInvisible;

		// Frames left.
		int ECCounter;
};
