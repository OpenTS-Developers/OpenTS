/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "laser.h"

#include "_map.h"
#include "_rect.h"
#include "_surface.h"
#include "_tactica.h"
#include "ccrand.h"
#include "coord.h"
#include "dsurface.h"
#include "globals.h"
#include "goptions.h"
#include "inline.h"
#include "mouse.h"
#include "rgb.h"
#include "scenario.h"
#include "tactical.h"

#include <algorithm>

DynamicVectorClass<LaserDrawClass *> LaserDrawClass::LaserDraws;


LaserDrawClass::LaserDrawClass(Coord start, Coord end, int zadjust, RGBClass inner_color, RGBClass outer_color, RGBClass outer_spread, int duration, bool blinks, bool fades, float start_intensity, float end_intensity) :
	StageClass(),
	Start(start),
	End(end),
	ZAdjust(zadjust),
	InnerColor(),
	OuterColor(),
	OuterSpread(),
	Duration(duration),
	Blinks(blinks),
	BlinkState(false),
	Fades(fades),
	StartIntensity(start_intensity),
	EndIntensity(end_intensity)
{
	Set_Stage(0);
	Set_Rate(1);

	InnerColor = inner_color;
	OuterColor = outer_color;
	OuterSpread = outer_spread;

	LaserDraws.Add(this);
}


LaserDrawClass::~LaserDrawClass(void)
{
	LaserDraws.Delete(this);
}


void LaserDrawClass::All_Clear(void)
{
	while (LaserDraws.Count()) {
		delete LaserDraws[0];
	}
}


void LaserDrawClass::AI(void)
{
	Graphic_Logic();
	if (Blinks) {
		BlinkState = BlinkState == false;
	}

	if (Fetch_Stage() >= Duration) {
		delete this;
	}
}


void LaserDrawClass::Update_All(void)
{
	for (int i = LaserDraws.Count() - 1; i >= 0; i--) {
		LaserDraws[i]->AI();
	}
}


void LaserDrawClass::Draw_All(void)
{
	for (int i = LaserDraws.Count() - 1; i >= 0; i--) {
		LaserDraws[i]->Draw_It();
	}
}


void LaserDrawClass::Draw_It(void)
{
	if (!Scen->Special.IsFogOfWar || !Map.Is_Fogged(Start) || !Map.Is_Fogged(End)) {
		// Two per direction, in pixels, for the outer lines on both sides.
		static Point2D _glow_offsets[16] = {
			Point2D(0, -1),
			Point2D(1, 0),
			Point2D(0, -1),
			Point2D(0, 1),
			Point2D(1, 0),
			Point2D(0, 1),
			Point2D(-1, 0),
			Point2D(1, 0),
			Point2D(-1, 0),
			Point2D(0, 1),
			Point2D(0, -1),
			Point2D(1, 0),
			Point2D(0, -1),
			Point2D(-1, 0),
			Point2D(-1, 0),
			Point2D(1, 0)
		};

		if (!BlinkState) {
			DirType dir = Direction(Start, End);
			FacingType facing = dir.As_Facing();

			Point2D start_pixel;
			TacticalMap->Coord_To_Pixel(Start, start_pixel);
			Point2D end_pixel;
			TacticalMap->Coord_To_Pixel(End, end_pixel);

			int start_z = ZAdjust - TacticalMap->Z_Lepton_To_Pixel(Start.Z) - 2;
			int end_z = -TacticalMap->Z_Lepton_To_Pixel(End.Z) - 2;

			RGBClass outer_color;
			int outer_hicolor = 0;
			bool has_outer_glow = true;

			if (OuterColor == RGBClass(0, 0, 0)) {
				has_outer_glow = false;
			} else {
				// Don't use the synchronized random numbers for drawing.
				int red = Sim_Random_Pick(-OuterSpread.Get_Red(), OuterSpread.Get_Red());
				int green = Sim_Random_Pick(-OuterSpread.Get_Green(), OuterSpread.Get_Green());
				int blue = Sim_Random_Pick(-OuterSpread.Get_Blue(), OuterSpread.Get_Blue());

				red += OuterColor.Get_Red();
				red = std::max(0, red);
				red = std::min(255, red);

				green += OuterColor.Get_Green();
				green = std::max(0, green);
				green = std::min(255, green);

				blue += OuterColor.Get_Blue();
				blue = std::max(0, blue);
				blue = std::min(255, blue);

				outer_hicolor = DSurface::Build_Hicolor_Pixel(red, green, blue);
				outer_color.Set_Red(red);
				outer_color.Set_Green(green);
				outer_color.Set_Blue(blue);
			}

			float current_intensity = 1.0;

			bool has_r = InnerColor.Get_Red() > 0;
			bool has_g = InnerColor.Get_Green() > 0;
			bool has_b = InnerColor.Get_Blue() > 0;

			bool has_outer_r = OuterColor.Get_Red() > 0;
			bool has_outer_g = OuterColor.Get_Green() > 0;
			bool has_outer_b = OuterColor.Get_Blue() > 0;

			if (Fades) {
				current_intensity = (StartIntensity - EndIntensity) * (Duration - Fetch_Stage()) / Duration + EndIntensity;
			}

			if (Options.DetailLevel != 0) {
				if (Blinks) {
					LogicalSurface->Draw_Depth_Antialiased_Line(TacticalRect, start_pixel, end_pixel, InnerColor, start_z, end_z, false, true, true, true, current_intensity);
					if (has_outer_glow) {
						LogicalSurface->Draw_Depth_Antialiased_Line(
							TacticalRect,
							start_pixel + _glow_offsets[2 * facing],
							end_pixel + _glow_offsets[2 * facing],
							outer_color,
							start_z, end_z, false, true, true, true, 1.0
						);

						LogicalSurface->Draw_Depth_Antialiased_Line(
							TacticalRect,
							start_pixel + _glow_offsets[2 * facing + 1],
							end_pixel + _glow_offsets[2 * facing + 1],
							outer_color,
							start_z, end_z, false, true, true, true, 1.0
						);
					}
				} else {
					LogicalSurface->Draw_Depth_Antialiased_Line(TacticalRect, start_pixel, end_pixel, InnerColor, start_z, end_z, false, has_r, has_g, has_b, current_intensity);
					if (has_outer_glow) {
						LogicalSurface->Draw_Depth_Antialiased_Line(
							TacticalRect,
							start_pixel + _glow_offsets[2 * facing],
							end_pixel + _glow_offsets[2 * facing],
							outer_color,
							start_z, end_z, false, has_outer_r, has_outer_g, has_outer_b, 1.0
						);

						LogicalSurface->Draw_Depth_Antialiased_Line(
							TacticalRect,
							start_pixel + _glow_offsets[2 * facing + 1],
							end_pixel + _glow_offsets[2 * facing + 1],
							outer_color,
							start_z, end_z, false, has_outer_r, has_outer_g, has_outer_b, 1.0
						);
					}
				}
			} else {
				LogicalSurface->Draw_Depth_Shaded_Line(TacticalRect, start_pixel, end_pixel,
					DSurface::Build_Hicolor_Pixel(InnerColor.Get_Red(), InnerColor.Get_Green(), InnerColor.Get_Blue()),
					start_z, end_z, false
				);

				if (has_outer_glow) {
					LogicalSurface->Draw_Depth_Shaded_Line(
						TacticalRect,
						start_pixel + _glow_offsets[2 * facing],
						end_pixel + _glow_offsets[2 * facing],
						outer_hicolor,
						start_z, end_z
					);

					LogicalSurface->Draw_Depth_Shaded_Line(
						TacticalRect,
						start_pixel + _glow_offsets[2 * facing + 1],
						end_pixel + _glow_offsets[2 * facing + 1],
						outer_hicolor,
						start_z, end_z
					);
				}
			}
		}
	}
}
