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

#include "abstract.h"
#include "rect.h"


class ShapeSet;
template<class T> class DynamicVectorClass;


class AlphaShapeClass : public AbstractClass
{
		typedef AbstractClass BASECLASS;

	public:

		/*---------------------------------------------------------------------
		**	Constructors, Destructors, and overloaded operators.
		*/
		AlphaShapeClass(ObjectClass * owner, int x, int y);
		AlphaShapeClass(void);
		~AlphaShapeClass(void) override;

		virtual ClassID Class_ID(void) const override;

		virtual void Serialize(SaveStreamClass & stream) override;

		virtual RTTIType Fetch_RTTI(void) const override;
		virtual void Compute_CRC(CRCEngine &) const override;
		virtual void Detach(AbstractClass const * target, bool all = true) override;

		static void Update_All(void);
		static void Draw_In_Area(Point2D const & point, Rect const & cliprect);
		static void Draw_All(Rect const & rect);
		static void Calculate_Brightness_Table(void);

	public:
		ObjectClass * Owner;

		// In pixels, relative to the top left of the map.
		Rect DrawRect;

		ShapeSet const * ImageData;

		bool IsToDelete;

	private:
		static unsigned char BrightnessTable[256][256];
};

extern DynamicVectorClass<AlphaShapeClass *> AlphaShapes;
