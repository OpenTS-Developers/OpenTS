/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "vanim.h"

#include "_convert.h"
#include "_rect.h"
#include "_rules.h"
#include "_surface.h"
#include "_tactica.h"
#include "_vanim.h"
#include "anim.h"
#include "cell.h"
#include "combat.h"
#include "crc.h"
#include "draw.h"
#include "house.h"
#include "inline.h"
#include "lightcon.h"
#include "overlay.h"
#include "overtype.h"
#include "partsys.h"
#include "rect.h"
#include "rules.h"
#include "savestream.h"
#include "scheme.h"
#include "sun.h"
#include "tactical.h"
#include "techno.h"
#include "tiberium.h"
#include "tracker.h"
#include "vanimtype.h"
#include "voc.h"
#include "voxdrsys.h"

VoxelAnimClass::VoxelAnimClass(VoxelAnimTypeClass const * type, Coord const & coord, HouseClass * house) :
	BASECLASS(),
	Class((VoxelAnimTypeClass *)type),
	AttachedParticleSys(NULL),
	House(house),
	IsToDie(false),
	IsInvisible(false),
	ECCounter(0)
{
	Create_ID();
	ECCounter = Class->Duration;
	VoxelAnims.Add(this);

	if (!Class->IsMeteor) {
		Unlimbo(coord);
		Coord center = Center_Coord() + Coord(0, 0, 10);
		int r1 = Scen->RandomNumber;
		int r2 = Scen->RandomNumber;
		int r3 = Scen->RandomNumber;
		int r4 = Scen->RandomNumber;
		float y = (abs(r3) % int(Class->MaxXYVel + Class->MaxXYVel)) - Class->MaxXYVel;
		float z = (abs(r2) % int(Class->MaxZVel - Class->MinZVel + 1.0)) + Class->MinZVel;
		float x = (abs(r4) % int(Class->MaxXYVel + Class->MaxXYVel)) - Class->MaxXYVel;

		Vector3 velocity(x, y, z);
		double rotation = (abs(r1) % int(Class->MaxAngularVelocity - Class->MinAngularVelocity + 1.0)) + Class->MinAngularVelocity;
		BounceClass::Init(center, Class->Elasticity, 1.4f, 0.0, velocity, rotation);

	} else {
		Vector3 velocity((abs(Scen->RandomNumber) % int(Class->MaxXYVel + Class->MaxXYVel)) - Class->MaxXYVel,
						 (abs(Scen->RandomNumber) % int(Class->MaxXYVel + Class->MaxXYVel)) - Class->MaxXYVel, Class->MinZVel);

		if (velocity.X < -velocity.Y) {
			velocity.X = -velocity.X;
			velocity.Y = -velocity.Y;
		}

		// Meteors start ECCounter frames away, so that they hit the coordinate when it reaches 0.
		ECCounter -= abs(Scen->RandomNumber % 20);
		int x = coord.X - ECCounter * velocity.X;
		int y = coord.Y - ECCounter * velocity.Y;
		int z = coord.Z - ECCounter * velocity.Z;
		Coord ucoord(x, y, z);
		Unlimbo(ucoord);
		int rnd = Scen->RandomNumber;
		BounceClass::Init(Center_Coord(), Class->Elasticity, 1.4f, 0.0, velocity, (abs(rnd) % int(Class->MaxAngularVelocity - Class->MinAngularVelocity + 1.0)) + Class->MinAngularVelocity);
	}

	if (Class->StartSound != VOC_NONE) {
		Sound_Effect(Class->StartSound, coord);
	}

	if (Class->AttachedSystem) {
		AttachedParticleSys = new ParticleSystemClass(Class->AttachedSystem, coord, &Map[coord], this);
	}
}


VoxelAnimClass::VoxelAnimClass(void) :
	BASECLASS(),
	Class(NULL),
	AttachedParticleSys(NULL),
	House(NULL),
	IsToDie(false),
	IsInvisible(false),
	ECCounter(0)
{
	Create_ID();
	VoxelAnims.Add(this);
}


VoxelAnimClass::~VoxelAnimClass(void)
{
	Detach_This_From_All(this);
	VoxelAnims.Delete(this);
	if (AttachedParticleSys != NULL) {
		AttachedParticleSys->Delete_Me();
		AttachedParticleSys = NULL;
	}
	if (GameActive) {
		Limbo();
	}
	AbstractTypePtrTracker.Delete(this);
	Class = NULL;
}


bool VoxelAnimClass::Render(Rect &cliprect, bool forced, bool extras_only) const
{
	if (Map[Center_Coord()].IsVisible[PlayerPtr]) {
		IsToDisplay = true;
	}
	return(BASECLASS::Render(cliprect, forced, false));
}


void VoxelAnimClass::Draw_It(Point2D const & xpoint, Rect const & cliprect) const
{
	if (!Scen->Special.IsFogOfWar || !Map.Is_Fogged(Coord(Position))) {
		Point2D point = xpoint;
		Coord pos = Position;
		pos.Z = Map.Get_Height_GL(pos);

		Point2D pixel;
		int z;

		{
			Coord coord;
			if (Map[pos].IsUnderBridge && (coord = Position).Z >= pos.Z + BRIDGE_LEPTON_HEIGHT) {
				z = pos.Z + BRIDGE_LEPTON_HEIGHT;
				coord = pos + Coord(0, 0, BRIDGE_LEPTON_HEIGHT + 1);
				TacticalMap->Coord_To_Pixel(coord, pixel);
			} else {
				z = pos.Z;
				TacticalMap->Coord_To_Pixel(pos, pixel);
			}
		}

		if (!IsInvisible) {
			VoxelLibrary * voxlib = Class->Voxel.VoxLib;
			if (voxlib != NULL) {

				// Draw the shadow.
				Matrix3D matrix;
				Rect fromrect;
				int x, y;

				matrix = BounceClass::Get_Matrix();
				VoxelDrawSystem::Reset();
				VoxelDrawSystem::Prep_For_Shadow(voxlib, Class->VoxelIndex, 0, VoxelCameraMatrix, matrix, VoxelShadowLightVector);

				VoxelDrawSystem::Render(fromrect, x, y);

				{
					Point2D drawpoint;
					drawpoint.X = pixel.X + x;
					drawpoint.Y = y + pixel.Y;

					Blit_Block(*LogicalSurface, *VoxelDrawer, *VoxelDrawSystem::Get_Surface(), fromrect, drawpoint, cliprect, 0, VoxelDrawer->Blitter_From_Flags(ShapeFlags_Type(SHAPE_DARKEN|SHAPE_ZGRAD)), -4 - TacticalMap->Z_Lepton_To_Pixel(z));
				}

				// Draw the object.
				matrix = BounceClass::Get_Matrix();
				VoxelDrawSystem::Precalculate_Light(voxlib, 0, 0, matrix, VoxelLightSource);
				VoxelDrawSystem::Reset();
				VoxelDrawSystem::Prep_For_Object(voxlib, Class->VoxelIndex, 0, VoxelCameraMatrix * matrix);

				VoxelDrawSystem::Render(fromrect, x, y);

				ShapeFlags_Type flags = ShapeFlags_Type(SHAPE_ALPHA|SHAPE_ZGRAD);
				if (Class->IsTranslucent) {
					flags = ShapeFlags_Type(SHAPE_TRANSLUCENT50|SHAPE_ALPHA|SHAPE_ZGRAD);
				}

				int brightness = Map[Coord(Position)].Brightness;

				ConvertClass * drawer;
				if (House != NULL) {
					drawer = ColorSchemes[House->Scheme]->Converter;
				} else if (Class->IsTiberium) {
					drawer = TiberiumDrawer;
				} else {
					drawer = VoxelDrawer;
					brightness = NORMAL_LIGHT;
				}

				{
					Point2D drawpoint;
					drawpoint.X = x + point.X;
					drawpoint.Y = y + point.Y;

					Blit_Block(*LogicalSurface, *drawer, *VoxelDrawSystem::Get_Surface(), fromrect, drawpoint, cliprect, 0, drawer->Blitter_From_Flags(flags), -2 - TacticalMap->Z_Lepton_To_Pixel(Height), ZGRAD_GROUND, brightness);
				}
			}
		}
	}
}


void VoxelAnimClass::Init_Clear(void)
{
	while (VoxelAnims.Count()) {
		delete VoxelAnims[0];
	}
}


void VoxelAnimClass::AI(void)
{
	if (IsToDie) {
		Delete_Me();
		return;
	}

	if (ECCounter) {
		ECCounter--;
	}

	if (ECCounter <= 0) {
		// Play the effects at the end.
		Coord coord = Position;
		bool is_water = (Map[coord].Land_Type() == LAND_WATER);
		coord = Position;
		bool is_above_bridge = (Position.Z >= Map.Get_Height_GL(coord) + BRIDGE_LEPTON_HEIGHT);

		if (!is_water || is_above_bridge) {
			if (Class->ExpireAnim != NULL) {
				new AnimClass(Class->ExpireAnim, Coord(MyCoord.X, MyCoord.Y, MyCoord.Z), 0, 1, ShapeFlags_Type(SHAPE_ZGRAD|SHAPE_WIN_REL|SHAPE_CENTER), -30);
				Explosion_Damage(Get_Bounce_Coord(), Class->Damage, 0, Class->Warhead, 1);
				Combat_Lighting(Get_Bounce_Coord(), Class->Damage, Class->Warhead, 0);
			}
			if (Class->ExpireSound != VOC_NONE) {
				Sound_Effect(Class->ExpireSound, Coord(Position.X, Position.Y, Position.Z));
			}

		} else if (Class->IsMeteor) {
			if (Rule->SplashList.Count() > 0) {
				new AnimClass(*(&Rule->SplashList[0] + Rule->SplashList.Count() - 1), Coord(Position) + Coord(0, 0, 5), 0, 1, ShapeFlags_Type(SHAPE_WIN_REL|SHAPE_CENTER), 0);
			}
		} else {
			if (Rule->Wake != NULL) {
				new AnimClass(Rule->Wake, Coord(Position), 0, 1, ShapeFlags_Type(SHAPE_WIN_REL|SHAPE_CENTER), 0);
			}
			if (Rule->SplashList.Count() > 0) {
				new AnimClass(Rule->SplashList[0], Position + Coord(0, 0, 10), 0, 1, ShapeFlags_Type(SHAPE_WIN_REL|SHAPE_CENTER), 0);
			}
		}

		if (!is_water || is_above_bridge) {

			Rect dirty(0, 0, 0, 0);

			if (Class->IsMeteor) {
				Coord impact = Get_Bounce_Coord();

				// Throw out more debris.
				if (Class->Spawns != NULL) {
					int maxspawn = Class->SpawnCount;
					if (maxspawn > 0) {
						int count = Scen->RandomNumber(0, maxspawn) + Scen->RandomNumber(0, maxspawn);
						while (count > 0) {
							new VoxelAnimClass(Class->Spawns, impact, NULL);
							count--;
						}
					}
				}

				// Leave craters. Level 2 adds the diagonal cells, level 3 all cells around, and
				// level 4 lowers the center again.
				if (Rule->CraterLevel) {
					if (!is_above_bridge) {
						Map.Deform_Terrain(impact.As_Cell(), false);
						if (Rule->CraterLevel > 1) {
							for (int i = 0; i < FACING_COUNT; i++) {
								if (i % (FACING_COUNT / 4) || Rule->CraterLevel > 2) {
									Map.Deform_Terrain(Adjacent_Cell(impact.As_Cell(), (FacingType)i), false);
								}
							}
							if (Rule->CraterLevel > 3) {
								Map.Deform_Terrain(impact.As_Cell(), false);
							}
						}
					}
				}

				// Plant Tiberium in the cells around.
				if (Class->IsTiberium && !is_above_bridge) {
					int i = FACING_FIRST;
					do {
						Cell cell = Adjacent_Cell(impact.As_Cell(), (FacingType)i);
						CellClass * cellptr = &Map[cell];
						if (cellptr->Can_Tiberium_Germinate(NULL)) {
							TiberiumClass * tiberium = Tiberiums[Which_Tiberium_Type(OVERLAY_TIBERIUM2_01)];
							int overlay = tiberium->Overlay->HeapID;
							if (cellptr->Ramp) {
								overlay += tiberium->Variety + 2 * cellptr->Ramp - 2 + Scen->RandomNumber(0, 1);
							} else {
								overlay += Scen->RandomNumber(0, 11);
							}
							new OverlayClass(OverlayTypes[overlay], cellptr->CellID, HOUSE_NONE);
							tiberium->Queue_Growth(cellptr->CellID);
							cellptr->OverlayData = 0;

							Rect render = cellptr->Overlay_Render_Rect();
							render.Y -= TacticalRect.Y;
							dirty = Union(dirty, render);
							Map.Radar_Background(cellptr->CellID);
						}
						i++;
					} while (i < FACING_COUNT);

					TacticalMap->Register_Dirty_Area(dirty, false);
					Delete_Me();
					return;
				}

			// Plant Tiberium in this cell.
			} else if (Class->IsTiberium && !is_above_bridge) {
				CellClass * cellptr = &Map[Get_Bounce_Coord()];
				if (cellptr->Can_Tiberium_Germinate(NULL)) {
					TiberiumClass * tiberium = Tiberiums[Which_Tiberium_Type(OVERLAY_TIBERIUM2_01)];
					int overlay = tiberium->Overlay->HeapID;
					if (cellptr->Ramp) {
						overlay += tiberium->Variety + 2 * cellptr->Ramp - 2 + Scen->RandomNumber(0, 1);
					} else {
						overlay += Scen->RandomNumber(0, 11);
					}
					new OverlayClass(OverlayTypes[overlay], cellptr->CellID, HOUSE_NONE);
					tiberium->Queue_Growth(cellptr->CellID);
					cellptr->OverlayData = 0;
					cellptr->Overlay_Render_Rect();
					Map.Radar_Background(cellptr->CellID);
				}
			}
		}
		Delete_Me();
		return;
	}

	if (Class->TrailerAnim != NULL) {
		if ((Frame % 2) == 0) {
			new AnimClass(Class->TrailerAnim, Coord(MyCoord.X, MyCoord.Y, (MyCoord.Z * CELL_LEPTON_DIAG / (ISO_TILE_PIXEL_W * 0.8660254037844) + 0.5)), 1, 1, ShapeFlags_Type(SHAPE_WIN_REL|SHAPE_CENTER), 0);
		}
	}

	// Move and bounce.
	BounceResultType bounce_result = BounceClass::AI();
	if (Class->IsMeteor) {
		// Meteors fall at a constant speed.
		Velocity.Z = Velocity.Z + Gravity;
	}

	switch (bounce_result) {
		case BOUNCE_IMPACT: {

			Coord coord = Position;
			if (Map[coord].Land_Type() == LAND_WATER) {
				ECCounter = 0;
			} else {
				if (Class->BounceAnim != NULL) {
					new AnimClass(Class->BounceAnim, Coord(Position), 0, 1, ShapeFlags_Type(SHAPE_WIN_REL|SHAPE_CENTER), 0);
				}
				if ((unsigned char)Class->BounceSound != (unsigned char)VOC_NONE) {
					Sound_Effect(Class->BounceSound, Coord(Position.X, Position.Y, Position.Z));
				}
				if (Class->Warhead != NULL) {
					for (ObjectClass * occupier = Map[Get_Bounce_Coord()].Cell_Occupier(); occupier != NULL; occupier = occupier->Next) {
						Coord occoord = occupier->PositionCoord;
						Coord mycoord = Get_Bounce_Coord();
						int lepton = abs(mycoord.X - occoord.X) + abs(mycoord.Y - occoord.Y);
						if (lepton <= Class->DamageRadius) {
							int damage = Class->Damage;
							occupier->Take_Damage(damage, Tactical::Z_Lepton_To_Pixel(lepton), Class->Warhead, 0, 0, 0);
						}
					}
				}
			}
			break;
		}

		case BOUNCE_SETTLED:
			ECCounter = 0;
			break;
	}

	PositionCoord = Get_Bounce_Coord();
}


LayerType VoxelAnimClass::In_Which_Layer(void) const
{
	return(LAYER_AIR);
}


void VoxelAnimClass::Serialize(SaveStreamClass & stream)
{
	BASECLASS::Serialize(stream);
	BounceClass::Serialize(stream);

	stream.Serialize(Class);
	stream.Serialize(AttachedParticleSys);
	stream.Serialize(House);
	stream.Serialize(IsToDie);
	stream.Serialize(IsInvisible);
	stream.Serialize(ECCounter);
}


void VoxelAnimClass::Compute_CRC(CRCEngine & crc) const
{
	BASECLASS::Compute_CRC(crc);
	crc(Class->Fetch_ID());
	if (AttachedParticleSys != NULL) {
		crc(AttachedParticleSys->Fetch_ID());
	}
	if (House != NULL) {
		crc(House->Fetch_ID());
	}
	crc(IsToDie);
	crc(IsInvisible);
	crc(ECCounter);

	crc(Elasticity);
	crc(Gravity);
	crc(MaxVelocity);
	crc(MyCoord.X);
	crc(MyCoord.Y);
	crc(MyCoord.Z);
	crc(Velocity.X);
	crc(Velocity.Y);
	crc(Velocity.Z);
}


ClassID VoxelAnimClass::Class_ID(void) const
{
	return(ClassID_VoxelAnimClass);
}


RTTIType VoxelAnimClass::Fetch_RTTI(void) const
{
	return(RTTI_VOXELANIM);
}


ObjectTypeClass const * VoxelAnimClass::Class_Of(void) const
{
	return(Class);
}


Cell const * VoxelAnimClass::Occupy_List(bool placement) const
{
	return(NULL);
}
