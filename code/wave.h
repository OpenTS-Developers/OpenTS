/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "facing.h"
#include "object.h"
#include "polygon.h"
#include "vector.h"

#include "wave.hh"

class WaveClass : public ObjectClass
{
		typedef ObjectClass BASECLASS;

	public:
		WaveClass(Coord const & source_coord, Coord const & target_coord, TechnoClass * source, WaveType type, TechnoClass * target);
		WaveClass(void);
		virtual ~WaveClass(void) override;

		virtual ClassID Class_ID(void) const override;

		virtual void Serialize(SaveStreamClass & stream) override;
		virtual void Post_Load(void) override;

		virtual ObjectTypeClass const * Class_Of(void) const override;
		virtual void Detach(AbstractClass const * target, bool all = true) override;

		virtual RTTIType Fetch_RTTI(void) const override;
		virtual LayerType In_Which_Layer(void) const override;

		virtual bool Limbo(void) override;
		virtual bool Unlimbo(Coord const & coord, Dir256 facing = DIR_N) override;

		virtual void Draw_It(Point2D const & point, Rect const & cliprect) const override;
		void Draw_Sonic(Point2D const & point, Rect const & cliprect);
		void Draw_Laser(Point2D const & point, Rect const & cliprect);

		virtual void AI(void) override;

		static void Init_Statics(void);

	private:
		void Set_Sonic_Pixel(int x, int xoff, int y, int yscreen, unsigned short * buffer, Rect const & cliprect) const;
		void Set_Laser_Pixel(unsigned short * buffer, int mult) const;

		void Laser_AI(void);

		void Sonic_AI(void);
		void Wave_Recalc_Affected_Cells(void);
		void Build_Wave_Shape(Coord const & coord1, Coord const & coord2);
		void Wave_Shape_AI(void);
		void Sonic_Damage(Coord const & coord);
		void Sonic_Add_Cell(Cell const & cell);

		void Init_Offset_Tables(void);

	private:
		TechnoClass * Target;

		WaveType Type;

		Coord StartCoord;

		Coord EndCoord;

		// Pixels on the screen, for the whole wave.
		Point2D WaveStartMiddle;
		Point2D WaveEndMiddle;
		Point2D WaveEndLeft;
		Point2D WaveEndRight;
		Point2D WaveStartLeft;
		Point2D WaveStartRight;

		Coord WaveEndLeftCoord;
		Coord WaveEndRightCoord;
		Coord WaveStartLeftCoord;
		Coord WaveStartRightCoord;

		// False when the wave has started to disappear.
		bool IsWaveActive;

		// Frames left for a sonic wave.
		int WaveEC;

		double WaveProgress;	// 0 to 1. How far the wave has come.
		double FadeProgress;	// 0 to 1. How much of it has disappeared again, from the start.

		PolygonShapeStruct WaveShape;

		// The part that is drawn now. These are the Vertices of WaveShape, so the names don't
		// match: the order is that of the enum in PolygonShapeStruct.
		Point2D ActiveWaveStartMiddle;
		Point2D ActiveWaveEndMiddle;
		Point2D ActiveWaveEndLeft;
		Point2D ActiveWaveEndRight;
		Point2D ActiveWaveStartLeft;
		Point2D ActiveWaveStartRight;

		mutable PolygonRasterStruct DrawData;

		int DirectionStrides[FACING_COUNT];

		// On the screen.
		FacingType Direction;

		// Brightness of a laser. It starts at 160 and drops by 6 per frame.
		int LaserEC;

		TechnoClass * Source;

		// Unused.
		FacingClass Facing;

		DynamicVectorClass<CellClass *> AffectedCells;

		// Offset in pixels of the buffer, by amplitude.
		int WaveIntensityTable[13];
};

Coord Lerp(Coord const & a, Coord const & b, float t);
Point2D Lerp(Point2D const & a, Point2D const & b, float t);
FacingType Facing_Between_Points(Point2D const & pt1, Point2D const & pt2);
