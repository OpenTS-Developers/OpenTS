/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "ionblast.h"

#include "_rect.h"
#include "_rules.h"
#include "_surface.h"
#include "_tactica.h"
#include "_zbuffer.h"
#include "anim.h"
#include "bsurface.h"
#include "building.h"
#include "cell.h"
#include "combat.h"
#include "detmath.h"
#include "foot.h"
#include "globals.h"
#include "goptions.h"
#include "infantry.h"
#include "rules.h"
#include "savestream.h"
#include "tactical.h"
#include "unit.h"
#include "vector.h"
#include "vector3.h"
#include "warhead.h"
#include "zbuffer.h"

#include <algorithm>

// Where the pixels of the wave come from, for each index in BlastSurfaces.
int SpiralIndexToSurfaceLUT[289];
Point2D SpiralIndexToScreenLUT[289];
int BlastSurfaceStride = 0;

// One image per frame. A pixel is -1 outside the wave and an index into the tables above inside.
BSurface * BlastSurfaces[80];

// Distances are in pixels.
const double WaveStartDistance = 0.0;
const double WaveBandWidth = 57.0;
const double WaveFrequency = 0.11;
const double WaveAmplitudeFalloff = 25.0;
const double WaveRockScale = DEG_TO_RAD(360);
const double WaveSpeedScale = 0.0125;

double WaveSpeed = ((256.0 - WaveStartDistance) + WaveBandWidth) * WaveSpeedScale;
double WavePhaseSpeed = WaveSpeed;

DynamicVectorClass<IonBlastClass *> IonBlastClass::IonBlasts;

int Point_To_Spiral_Index(Point2D point);
void Calculate_Index_To_Surface_LUT(int stride);
Point2D Spiral_Index_To_Point(int index);


IonBlastClass::IonBlastClass(Coord coord) :
	Lifetime(0),
	Position(coord)
{
	IonBlasts.Add(this);
}


IonBlastClass::~IonBlastClass(void)
{
	IonBlasts.Delete(this);
}


void IonBlastClass::AI(void)
{
	if (Lifetime >= 79) {
		delete this;
		return;
	}

	Point2D point;
	if (TacticalMap->Coord_To_Pixel(Position, point)) {
		if (Lifetime == 0) {
			// Shake the screen.
			Map.ScreenY = 10;
		}
	}

	if (Lifetime == 0) {
		Coord coord;

		if (Map[Position].Land_Type() == LAND_WATER) {
			if (Rule->SplashList.Count() > 0) {
				new AnimClass(Rule->SplashList[Rule->SplashList.Count() - 1], Position + Coord(0,0,5), 0, 1, (ShapeFlags_Type)(SHAPE_CENTER|SHAPE_WIN_REL), 0);
			}
		} else {
			if (Rule->IonBlast != NULL) {
				new AnimClass(Rule->IonBlast, Position + Coord(0,0,5), 0, 1, (ShapeFlags_Type)(SHAPE_CENTER|SHAPE_WIN_REL), 0);
			}
		}
		if (Rule->IonBeam != NULL) {
			new AnimClass(Rule->IonBeam, Position + Coord(0,0,5), 0, 1, (ShapeFlags_Type)(SHAPE_CENTER|SHAPE_WIN_REL), 0);
		}

		bool isbridge = Map[Position].IsUnderBridge;
		bool cell_spread = Rule->IonCannonWarhead != NULL && Rule->IonCannonWarhead->CellSpread >= 0;
		coord = Position + Coord(0, 0, BRIDGE_LEPTON_HEIGHT);

		if (isbridge && cell_spread) {
			Explosion_Damage(Position, Rule->IonCannonDamage, NULL, Rule->IonCannonWarhead, true, &coord);
			Explosion_Damage(coord, Rule->IonCannonDamage, NULL, Rule->IonCannonWarhead, true, &Position);
		} else {
			if (isbridge) {
				Explosion_Damage(coord, Rule->IonCannonDamage, NULL, Rule->IonCannonWarhead, true);
			}
			Explosion_Damage(Position, Rule->IonCannonDamage, NULL, Rule->IonCannonWarhead, true);
		}
		Combat_Lighting(Position, Rule->IonCannonDamage, Rule->IonCannonWarhead, false);
	}

	Cell center(Position);

	// Stop, lift and tilt the units on the wave.
	for (int x_offset = -3; x_offset < 4; x_offset++) {
		for (int y_offset = -3; y_offset < 4; y_offset++) {

			FootClass * occupier = (FootClass *)Map[center + Cell(x_offset, y_offset)].Cell_Occupier();

			while (occupier != NULL) {

				if (dynamic_cast<InfantryClass *>((ObjectClass *)occupier) != NULL || dynamic_cast<UnitClass *>((ObjectClass *)occupier) != NULL) {

					Point2D occupier_point;
					TacticalMap->Coord_To_Pixel(occupier->Get_Coord(), occupier_point);

					Point2D diff = occupier_point - point;
					int screen_dist = diff.Length() + 8;

					if (screen_dist < 128) {

						char * displacement = (char *)BlastSurfaces[Lifetime]->Lock(Point2D(screen_dist + 128, 64));

						if (*displacement > 0) {

							// Don't stop units that are leaving a war factory.
							bool stop = true;
							if (occupier->Contact_With_Whom() != NULL) {
								if (occupier->Contact_With_Whom()->Fetch_RTTI() == RTTI_BUILDING) {
									if (((BuildingClass *)occupier->Contact_With_Whom())->Class->IsWeaponsFactory) {
										stop = false;
									}
								}
							}

							bool on_exit_cell = false;
							BuildingClass * building = Map[occupier->Get_Coord()].Cell_Building();
							if (building != NULL && building->Class->IsWeaponsFactory) {

								Cell building_cell(building->Get_Coord());
								Cell occupier_cell(occupier->Get_Coord());

								short cell_dx = occupier_cell.X - building_cell.X;
								short cell_dy = occupier_cell.Y - building_cell.Y;

								if (cell_dx == 0) {
									if (cell_dy == 1) {
										on_exit_cell = true;
									}
								} else if (cell_dx == 2) {
									if (cell_dy == 1) {
										on_exit_cell = true;
									}
								} else if (cell_dx == 3) {
									if (cell_dy == 1) {
										on_exit_cell = true;
									}
								}
							}

							if (!on_exit_cell && stop) {
								occupier->Set_Speed(0.0);
							}

							int draw_offset = Spiral_Index_To_Point(*displacement).Y;
							occupier->IonBlastYDrawOffset = 2 * draw_offset;
						}

						if (occupier->Techno_Type_Class()->Voxel.VoxLib != NULL
							&& !occupier->Techno_Type_Class()->Voxel.VoxLib->Load_Failed()
							&& *displacement >= 0) {

							Coord blast_coord = Position;
							Coord occupier_coord = occupier->Get_Coord();

							Vector3 to_blast((float)(blast_coord.X - occupier_coord.X), (float)(occupier_coord.Y - blast_coord.Y), (float)(blast_coord.Z - occupier_coord.Z));
							Vector3 flat = to_blast;

							// Tilt voxels.
							double facing_rad = occupier->PrimaryFacing.Current().As_Radian();
							float facing_sin = (float)DetMath::sin(facing_rad);
							float facing_cos = (float)DetMath::cos(facing_rad);

							float blast_dist = to_blast.Length();

							if (fabs(blast_dist) > 0.00002) {

								flat.Z = 0.0;

								double flat_len = std::sqrt(flat.Y * flat.Y + flat.X * flat.X);

								Vector3 normal;
								if (flat_len != 0.0) {
									normal = flat / flat_len;
								} else {
									normal = flat;
								}

								float forwards = normal.X * facing_cos + normal.Y * facing_sin;
								float sideways_zsin = -(normal.Z * facing_sin);
								double sideways_zcos = normal.Z * facing_cos;
								double sideways_y = normal.X * facing_sin - normal.Y * facing_cos;
								float sideways = (float)std::sqrt(sideways_zsin * sideways_zsin + sideways_zcos * sideways_zcos + sideways_y * sideways_y);

								if (fabs(facing_cos * forwards - facing_sin * sideways - normal.X) > 0.0002
									|| fabs(facing_cos * sideways + facing_sin * forwards - normal.Y) > 0.0002) {
									sideways = -sideways;
								}

								double decay = blast_dist + WaveAmplitudeFalloff;
								double height = (DetMath::sin((blast_dist - (double)Lifetime * WavePhaseSpeed + 38.0) * WaveFrequency) * 3.5 + 3.0) * WaveAmplitudeFalloff;
								double phase_cos = DetMath::cos((blast_dist - (double)Lifetime * WavePhaseSpeed + 38.0) * WaveFrequency);
								double slope = ((phase_cos * WaveFrequency * WaveAmplitudeFalloff * 3.5) * decay - height) / (decay * decay);

								occupier->AngleRotatedSideways = (float)(sideways * slope * WaveRockScale);
								occupier->AngleRotatedForwards = (float)(-(forwards * slope * WaveRockScale));
							}
						}
					}
				}

				occupier = (FootClass *)occupier->Next;
			}
		}
	}

	Lifetime++;
}


void IonBlastClass::Update_All(void)
{
	for (int i = IonBlasts.Count() - 1; i >= 0; i--) {
		IonBlasts[i]->AI();
	}
}


void IonBlastClass::One_Time(void)
{
	static bool one_time = false;
	if (one_time) {
		return;
	}

	double min_dist = WaveStartDistance - WaveBandWidth;
	double max_dist = WaveStartDistance;

	for (int frame = 0; frame < ARRAY_SIZE(BlastSurfaces); frame++) {
		BlastSurfaces[frame] = new BSurface(256, 128, 1);
		BlastSurfaces[frame]->Fill(-1);

		// The center of the image.
		char * center = (char *)BlastSurfaces[frame]->Lock() + 0x4080;
		for (int y = 63; y >= 0; y--) {
			int y_dist_sq = y * y * 4;
			for (int x = 127; x >= 0; x--) {
				double dist = std::sqrt(x * x + y_dist_sq);
				if (dist >= min_dist && dist <= max_dist) {
					double wave_height = (DetMath::sin((dist - frame * WavePhaseSpeed + 38.0) * WaveFrequency) * 3.5 + 3.0) / (dist / WaveAmplitudeFalloff + 1.0) + 0.5;
					char spiral_index = Point_To_Spiral_Index(Point2D(0, wave_height));
					int row = y << 8;
					center[row + x] = spiral_index;
					center[row - x] = spiral_index;
					char * mirror = center - row;
					mirror[x] = spiral_index;
					mirror[-x] = spiral_index;
				}
			}
		}

		if (128.0 - WaveSpeed > max_dist) {
			max_dist += WaveSpeed;
		}

		min_dist = WaveSpeed * 1.2 + min_dist;

		if (min_dist > max_dist) {
			min_dist = max_dist;
		}
	}

	one_time = true;
}


void IonBlastClass::Clear_All(void)
{
	for (int i = 0; i < ARRAY_SIZE(BlastSurfaces); i++) {
		delete BlastSurfaces[i];
		BlastSurfaces[i] = NULL;
	}
}


void IonBlastClass::Delete_All(void)
{
	while (IonBlasts.Count()) {
		delete IonBlasts[0];
	}
}


void IonBlastClass::Serialize(SaveStreamClass & stream)
{
	int count = IonBlasts.Count();
	stream.Serialize(count);

	for (int i = 0; i < count && !stream.Was_Error(); i++) {
		if (stream.Is_Loading()) {
			// The constructor adds it to IonBlasts.
			new IonBlastClass(COORD_NONE);
		}
		stream.Serialize(IonBlasts[i]->Position);
		stream.Serialize(IonBlasts[i]->Lifetime);
	}
}


static bool Fetch_In_View(int x, int y, int index)
{
	Point2D const & offset = SpiralIndexToScreenLUT[index];
	return(Rect(0, 0, TacticalRect.Width, TacticalRect.Height).Is_Point_Within(Point2D(x + offset.X, y + offset.Y)));
}


void IonBlastClass::Draw_It(void)
{
	Point2D point;
	if (Options.DetailLevel == 2 && TacticalMap->Coord_To_Pixel(Position, point)) {
		Surface * dest_surface = LogicalSurface;
		Rect dcliprect = TacticalRect;
		Surface * source_surface = BlastSurfaces[Lifetime];
		int stride = LogicalSurface->Stride();
		Rect srect(0, 0, 256, 128);
		Rect drect(point.X - 128, point.Y - 64, 256, 128);
		Rect scliprect(0, 0, 256, 128);
		bool overlapped = false;
		short * dbuffer;
		char * sbuffer;

		if (XSurface::Prep_For_Blit(*dest_surface, dcliprect, drect, *source_surface, scliprect, srect, overlapped, (void*&)dbuffer, (void*&)sbuffer)) {
			char * sptr = sbuffer;
			short * dest_row = dbuffer;
			char * source_row = sbuffer;

			int depth_z = TacticalMap->Z_Lepton_To_Pixel(Position.Z);
			short base_z = (short)DepthBuffer->Get_Scroll() - depth_z;
			unsigned short draw_z = base_z - drect.Y - 3;

			unsigned short * zbuffer_base = DepthBuffer->Get_Buffer_Offset(Point2D(0, drect.Y));
			int height = srect.Height + 1;
			int surface_width = LogicalSurface->Get_Width();
			int buffer_width = DepthBuffer->Get_Buffer_Width();

			if (zbuffer_base + surface_width + height * buffer_width < DepthBuffer->Get_Buffer_End()) {
				unsigned short * zptr = zbuffer_base + drect.X;
				int x;
				for (int y = 0; y < srect.Height; ++y) {
					short * dptr = dest_row;
					for (x = 0; x < srect.Width; ++x) {
						int index = *sptr++;
						if (index > 0 && *zptr > draw_z && Fetch_In_View(drect.X + x, drect.Y + y, index)) {
							*dptr = dptr[SpiralIndexToSurfaceLUT[index]];
						}
						dptr++;
						zptr++;
					}
					dest_row = (short *)((char *)dest_row + stride);
					source_row += 256;
					draw_z--;
					sptr = source_row;
					zptr += buffer_width - x;
				}
			} else {
				// The area goes past the end of the depth buffer, so get the address for each
				// pixel.
				for (int y = 0; y < srect.Height; ++y) {
					short * dptr = dest_row;
					for (int x = 0; x < srect.Width; ++x) {
						int index = *sptr++;
						if (index > 0 && *DepthBuffer->Get_Buffer_Offset(Point2D(drect.X + x, drect.Y + y)) > draw_z && Fetch_In_View(drect.X + x, drect.Y + y, index)) {
							*dptr = dptr[SpiralIndexToSurfaceLUT[index]];
						}
						dptr++;
					}
					dest_row = (short *)((char *)dest_row + stride);
					source_row += 256;
					draw_z--;
					sptr = source_row;
				}
			}

			dest_surface->Unlock();
			source_surface->Unlock();
		}
	}
}


void IonBlastClass::Draw_All(void)
{
	if (LogicalSurface->Stride() != BlastSurfaceStride) {
		Calculate_Index_To_Surface_LUT(LogicalSurface->Stride());
	}
	for (int i = IonBlasts.Count() - 1; i >= 0; i--) {
		IonBlasts[i]->Draw_It();
	}
}


Point2D Spiral_Index_To_Point(int index)
{
	index--; // 0 is the center.

	int layer = 1;

	if (index >= 8) {
		for (int i = 8; index >= i; i += 8) {
			index -= i;
			layer++;
		}
	}

	if (index < 2 * layer + 1) {
		return(Point2D(layer, index - layer)); // Right edge
	} else if (index < 4 * layer + 1) {
		return(Point2D(3 * layer - index, layer)); // Top edge
	} else if (index < 6 * layer + 1) {
		return(Point2D(-layer, 5 * layer - index)); // Left edge
	} else {
		return(Point2D(index - 7 * layer, -layer)); // Bottom edge
	}
}


int Point_To_Spiral_Index(Point2D point)
{
	if (point == Point2D(0,0)) {
		return(0);
	}

	int layer = std::max(abs(point.X), abs(point.Y));

	int index = 1;

	for (int i = 1; i < layer; i++) {
		index += 8 * i;
	}

	if (point.X == layer) {
		// Right edge
		index += 1 * layer + point.Y;
	} else if (point.Y == layer) {
		// Top edge
		index += 3 * layer - point.X;
	} else if (point.X == -layer) {
		// Left edge
		index += 5 * layer - point.Y;
	} else {
		// Bottom edge
		index += 7 * layer + point.X;
	}

	return(index);
}


void Calculate_Index_To_Surface_LUT(int stride)
{
	SpiralIndexToSurfaceLUT[0] = 0;
	SpiralIndexToScreenLUT[0] = Point2D(0, 0);

	BlastSurfaceStride = stride;

	for (int index = 1; index < ARRAY_SIZE(SpiralIndexToSurfaceLUT); index++) {
		Point2D point = Spiral_Index_To_Point(index);
		// The stride is in bytes, but Draw_It counts in 16-bit pixels, so each Y moves two rows.
		SpiralIndexToSurfaceLUT[index] = point.X + point.Y * stride;

		SpiralIndexToScreenLUT[index] = Point2D(point.X, 2 * point.Y);
	}
}
