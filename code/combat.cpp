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

/* $Header: /CounterStrike/COMBAT.CPP 1     3/03/97 10:24a Joe_bostic $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : COMBAT.CPP                                                   *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : September 19, 1994                                           *
 *                                                                                             *
 *                  Last Update : July 26, 1996 [JLB]                                          *
 *                                                                                             *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#include "always.h"

#include "combat.h"

#include "_map.h"
#include "_rtti.h"
#include "_rules.h"
#include "_tactica.h"
#include "aircrafttracker.h"
#include "anim.h"
#include "building.h"
#include "builtype.h"
#include "ccrand.h"
#include "cell.h"
#include "detmath.h"
#include "foot.h"
#include "globals.h"
#include "incdec.h"
#include "inline.h"
#include "isotype.h"
#include "mouse.h"
#include "overtype.h"
#include "ovrlight.h"
#include "partsys.h"
#include "psystype.h"
#include "rules.h"
#include "scenario.h"
#include "smudtype.h"
#include "stimer.h"
#include "tactical.h"
#include "team.h"
#include "teamtype.h"
#include "tiberium.h"
#include "unittype.h"
#include "vanim.h"
#include "vein.h"
#include "warhead.h"

#include "mph.hh"

#include <algorithm>
#include <windef.h>


// How far the damage of an explosion reaches, in leptons.
static int Explosion_Range(WarheadTypeClass const * warhead)
{
	if (warhead->CellSpread < 0) {
		return(CELL_LEPTON_W + (CELL_LEPTON_W >> 1));
	}
	return(std::min<double>(warhead->CellSpread, MAP_CELL_W) * CELL_LEPTON_W);
}


// Drops evenly from the full value at the center to percent_at_max of it at the range.
static double Value_At_Distance(double value, double percent_at_max, int distance, int range)
{
	if (range <= 0) return(value);

	// Multiply first, because otherwise more results are rounded down to a point less.
	double loss = value - value * percent_at_max;
	return((value * range - loss * std::min(distance, range)) / range);
}


/***********************************************************************************************
 * Modify_Damage -- Adjusts damage to reflect the nature of the target.                        *
 *                                                                                             *
 *    This routine is the core of combat tactics. It implements the                            *
 *    affect various armor types have against various weapon types. By                         *
 *    careful exploitation of this table, tactical advantage can be                            *
 *    obtained.                                                                                *
 *                                                                                             *
 * INPUT:   damage   -- The damage points to process.                                          *
 *                                                                                             *
 *          warhead  -- The source of the damage points.                                       *
 *                                                                                             *
 *          target   -- The object defending against the damage.                               *
 *                                                                                             *
 *          distance -- The distance (in leptons) from the source of the damage.               *
 *                                                                                             *
 * OUTPUT:  Returns with the adjusted damage points to inflict upon the                        *
 *          target.                                                                            *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   04/16/1994 JLB : Created.                                                                 *
 *   04/17/1994 JLB : Always does a minimum of damage.                                         *
 *   01/01/1995 JLB : Takes into account distance from damage source.                          *
 *   04/11/1996 JLB : Changed damage fall-off formula for less damage fall-off.                *
 *=============================================================================================*/
int Modify_Damage(int damage, WarheadTypeClass const * warhead, ObjectClass const & target, int distance)
{
	/*
	**	If there is no raw damage value to start with, then
	**	there can be no modified damage either.
	*/
	if (!damage || Scen->Special.IsInert || warhead == NULL) return(0);

	/*
	**	Negative damage (i.e., heal) is always applied full strength, but only if the heal
	**	effect is close enough.
	*/
	if (damage < 0) {
		if (distance < 0x008) return(damage);
		return(0);
	}

	int min_damage = warhead->MinDamage >= 0 ? warhead->MinDamage : Rule->MinDamage;

	if (warhead->CellSpread >= 0) {
		damage = Value_At_Distance(damage, warhead->PercentAtMax, distance, Explosion_Range(warhead));
		damage = damage * warhead->Modifier_Against(target.Class_Of()->Armor) * warhead->Kind_Modifier(target.RTTI);
		damage = std::max({damage, min_damage, 0});
		return(std::min(damage, Rule->MaxDamage));
	}

	// Multiply in this order. If the two modifiers are multiplied first, the result can be a point
	// lower.
	int modified = damage * warhead->Modifier_Against(target.Class_Of()->Armor) * warhead->Kind_Modifier(target.RTTI);
	damage = (min_damage > 0) ? 1 : 0;
	if (modified) {
		damage = modified;
	}

	/*
	**	Reduce damage according to the distance from the impact point.
	*/
	if (damage) {
		if (!warhead->SpreadFactor) {
			distance /= PIXEL_LEPTON_W/4;
		} else {
			distance /= warhead->SpreadFactor * (PIXEL_LEPTON_W/3);
		}
		distance = std::clamp(distance, 0, 16);
		if (distance) {
			damage = damage / distance;
		}

		/*
		**	Allow damage to drop to zero only if the distance would have
		**	reduced damage to less than 1/4 full damage. Otherwise, ensure
		**	that at least one damage point is done.
		*/
		if (distance < 4) {
			int min_damage = warhead->MinDamage >= 0 ? warhead->MinDamage : Rule->MinDamage;
			damage = std::max(damage, min_damage);
		}
	}

	damage = std::min(damage, Rule->MaxDamage);
	return(damage);
}


void Chain_Reaction_Damage(Cell const & cell)
{
	CellClass * cellptr = &Map[cell];
	TiberiumType tiberium = cellptr->Tiberium_Type_Here();

	TiberiumClass * tptr;
	if (tiberium != TIBERIUM_NONE) {
		tptr = Tiberiums[tiberium];
	} else {
		tptr = NULL;
	}

	OverlayTypeClass * optr;
	if (cellptr->Overlay != OVERLAY_NONE) {
		optr = OverlayTypes[cellptr->Overlay];
	} else {
		optr = NULL;
	}

	if (tptr != NULL && optr != NULL && optr->IsChainReaction && cellptr->OverlayData > 1) {

		Coord coord = cellptr->Cell_Coord();
		if (Percent_Chance(5 * cellptr->OverlayData > 0 ? 5 * cellptr->OverlayData : 0)) {
			int amount = cellptr->OverlayData / 2;
			int damage = amount * tptr->Power;
			bool grow = false;
			if (cellptr->OverlayData >= OVERLAYDATA_TIBERIUM_MAX) {
				grow = true;
			}
			cellptr->OverlayData -= amount;
			cellptr->Register_For_Redraw();

			AnimTypeClass const * anim = Combat_Anim(4 * damage, Rule->C4Warhead, cellptr->Land_Type(), coord);
			if (anim != NULL) {
				new AnimClass(anim, coord);
			}
			Explosion_Damage(coord, damage, 0, Rule->C4Warhead, false);

			for (FacingType dir = FACING_FIRST; dir < FACING_COUNT; dir++){

				Coord adjacent = Adjacent_Coord_With_Height(coord, dir);
				adjacent.Z = Map[adjacent].Get_Height();

				CellClass * adjacent_ptr = &Map[adjacent];
				if (adjacent_ptr->Tiberium_Type_Here() != TIBERIUM_NONE && adjacent_ptr->OverlayData > 2 && Percent_Chance(80)) {
					// INVISO is invisible. It does its damage after the delay and sets off the next
					// cell.
					AnimType type = AnimTypeClass::From_Name("INVISO");
					if (type != ANIM_NONE) {
						new AnimClass(AnimTypes[type], adjacent, Random_Pick(TICKS_PER_SECOND, 8 * TICKS_PER_SECOND));
					}
				}
			}

			if (grow) {
				tptr->Queue_Growth(cell);
			}
		}
	}
}


// Ignores height differences of less than one level.
inline static int Explosion_Distance(Coord const & coord1, Coord const & coord2)
{
	int z1 = coord1.Z;
	int z2 = coord2.Z;
	if (abs(z2 - z1) < LEVEL_LEPTON_H) {
		z2 = coord1.Z;
	}
	return(Coord(coord1.X - coord2.X, coord1.Y - coord2.Y, z1 - z2).Length());
}


// An explosion up to two levels above the cell is a direct hit.
static int Distance_To_Building_Cell(Coord const & coord, BuildingClass const * building, Cell const & cell)
{
	int height = building->PositionCoord.Z;
	if (cell == coord.As_Cell()) {
		return(std::max(coord.Z - height - 2 * LEVEL_LEPTON_H, 0));
	}
	return(Explosion_Distance(coord, cell.As_Coord(height)));
}


// For buildings, to their closest cell.
static int Distance_To_Object(Coord const & coord, ObjectClass const * object)
{
	if (object->RTTI != RTTI_BUILDING) {
		return(Explosion_Distance(coord, object->Target_Coord()));
	}

	BuildingClass const * building = (BuildingClass const *)object;
	int closest = INT_MAX;

	for (Cell const * offset = building->Occupy_List(); *offset != REFRESH_EOL; offset++) {
		closest = std::min(closest, Distance_To_Building_Cell(coord, building, building->PositionCell + *offset));
	}
	return(closest);
}


static void Add_Explosion_Target(ObjectClass * object, DynamicVectorClass<ObjectClass *> & objects)
{
	// Buildings are in more than one cell. Keep only the last entry.
	if (object->IsToDamage) {
		objects.Delete(object);
	}
	object->IsToDamage = true;
	objects.Add(object);
}


static void Add_Cell_Occupiers(CellClass const & cell, bool isbridge, TechnoClass const * source, DynamicVectorClass<ObjectClass *> & objects)
{
	/*
	**	Add all objects in this cell to the list of objects to possibly apply
	**	damage to. The list stops building when the object pointer list becomes
	**	full.  Do not include overlapping objects; selection state can affect
	**	the overlappers, and this causes multiplayer games to go out of sync.
	*/
	ObjectClass * object = cell.Cell_Occupier(isbridge);
	while (object) {
		if (object != source) {
			if (object->RTTI != RTTI_UNIT || !Scen->Special.IsHarvesterImmune || !Rule->HarvesterUnit.Is_In_List((UnitTypeClass *)object->Class_Of())) {
				Add_Explosion_Target(object, objects);
			}
		}
		object = object->Next;
	}
}


// Collects everything near the explosion, even if it is out of range.
static void Find_Explosion_Targets(Coord const & coord, TechnoClass const * source, WarheadTypeClass const * warhead, bool isbridge, DynamicVectorClass<ObjectClass *> & objects)
{
	Cell cell = coord.As_Cell();
	CellClass * cptr = &Map[cell];
	bool cell_spread = warhead->CellSpread >= 0;
	int radius = cell_spread ? (Explosion_Range(warhead) + CELL_LEPTON_W - 1) / CELL_LEPTON_W : 1;

	// Flying units aren't in the lists of the cells, so look for them here.
	int ground = cell_spread ? Map.Get_Height_GL(coord) : Map.Get_Height_GL(cell);
	if (warhead->IsVolumetric || ground < coord.Z) {
		for (FootClass * foot : AircraftTracker.Units_Near(cell, radius)) {
			if (foot != source && foot->IsActive && foot->IsDown && foot->Strength > 0
				&& (cell_spread || coord.Distance_To(foot->PositionCoord) < CELL_LEPTON_W)) {

				Add_Explosion_Target(foot, objects);
			}
		}
	}

	if (cell_spread) {
		for (int y = -radius; y <= radius; y++) {
			for (int x = -radius; x <= radius; x++) {
				Cell newcell = cell + Cell(x, y);
				if (!Map.Is_Valid(newcell)) continue;

				// Look for a bridge in every cell, so that an explosion on a bridge reaches the banks.
				cptr = &Map[newcell];
				isbridge = cptr->IsUnderBridge && coord.Z > Map.Get_Height_GL(newcell) + BRIDGE_LEPTON_HEIGHT / 2;
				Add_Cell_Occupiers(*cptr, isbridge, source, objects);

				if (cptr->Overlay != OVERLAY_NONE && OverlayTypes[cptr->Overlay]->IsVeinholeMonster) {
					VeinholeMonsterClass * veinhole = VeinholeMonsterClass::Get_Monster_At(newcell);
					if (veinhole != NULL) {
						Add_Explosion_Target(veinhole, objects);
					}
				}
			}
		}
		return;
	}

	/*
	**	Fill the list of unit IDs that will have damage
	**	assessed upon them. The units can be lifted from
	**	the cell data directly.
	*/
	for (FacingType i = FACING_NONE; i < FACING_COUNT; i++) {

		/*
		**	Fetch a pointer to the cell to examine. This is either
		**	an adjacent cell or the center cell. Damage never spills
		**	further than one cell away.
		*/
		if (i != FACING_NONE) {
			cptr = &Map[cell].Adjacent_Cell(i);
		}

		Add_Cell_Occupiers(*cptr, isbridge, source, objects);

		if (cptr->Overlay != OVERLAY_NONE) {
			if (OverlayTypes[cptr->Overlay]->IsVeinholeMonster) {
				VeinholeMonsterClass * veinhole = VeinholeMonsterClass::Get_Monster_At(cell);
				if (veinhole != NULL) {
					objects.Add(veinhole);
				}
			}
		}
	}
}


static void Damage_Building_Cells(Coord const & coord, int strength, TechnoClass * source, WarheadTypeClass const * warhead, Coord const * other, BuildingClass * building)
{
	int range = Explosion_Range(warhead);

	for (Cell const * offset = building->Occupy_List(); *offset != REFRESH_EOL; offset++) {
		// The damage to an earlier cell can destroy the building.
		if (!building->IsActive || building->Strength <= 0 || !building->IsDown || building->IsInLimbo) return;

		Cell cell = building->PositionCell + *offset;
		int distance = Distance_To_Building_Cell(coord, building, cell);
		if (other != NULL) {
			distance = std::min(distance, Distance_To_Building_Cell(*other, building, cell));
		}
		if (distance <= range) {
			int damage = strength;
			building->Take_Damage(damage, distance, warhead, source);
		}
	}
}


static void Damage_Objects(Coord const & coord, int strength, TechnoClass * source, WarheadTypeClass const * warhead, bool isbridge, Coord const * other)
{
	ObjectClass *						object;		// Working object pointer.
	DynamicVectorClass<ObjectClass *>	objects;	// Maximum number of objects that can be damaged.
	int									distance;	// Distance to unit.
	int									range;		// Damage effect radius.

	range = Explosion_Range(warhead);

	// Find the object at the center.
	ObjectClass const * impacto = Map[coord.As_Cell()].Cell_Occupier(isbridge);

	Find_Explosion_Targets(coord, source, warhead, isbridge, objects);
	if (other != NULL) {
		Find_Explosion_Targets(*other, source, warhead, isbridge, objects);
	}

	// Do this before anything is damaged, because that can cause more explosions.
	for (int index = 0; index < objects.Count(); index++) {
		objects[index]->IsToDamage = false;
	}

	/*
	**	Sweep through the units to be damaged and damage them. When damaging
	**	buildings, consider a hit on any cell the building occupies as if it
	**	were a direct hit on the building's center.
	*/
	for (int index = 0; index < objects.Count(); index++) {
		object = objects[index];

		if (object->IsActive && (object->RTTI != RTTI_BUILDING || !((BuildingClass *)object)->Class->IsInvisibleInGame)) {
			if (object->RTTI == RTTI_BUILDING && warhead->CellSpread >= 0 && warhead->IsBuildingDamagePerCell.value_or(Rule->IsBuildingDamagePerCell)) {
				Damage_Building_Cells(coord, strength, source, warhead, other, (BuildingClass *)object);
				continue;
			}

			if (warhead->CellSpread >= 0) {
				distance = Distance_To_Object(coord, object);
				if (other != NULL) {
					distance = std::min(distance, Distance_To_Object(*other, object));
				}
			} else if (object->RTTI == RTTI_BUILDING && impacto == object) {
				distance = 0;
			} else {
				distance = Explosion_Distance(coord, object->Target_Coord());
			}
			if (object->Strength > 0 && object->IsDown && !object->IsInLimbo && distance <= range) {
				int damage = strength;
				// This only affects the damage, not the range.
				if (object->RTTI == RTTI_AIRCRAFT && object->In_Air()) {
					distance /= 2;
				}
				if (warhead != Rule->IonStormWarhead || !object->Is_Foot() || ((FootClass *)object)->Team == NULL || !((FootClass *)object)->Team->Class->IsIonImmune) {
					object->Take_Damage(damage, distance, warhead, source);
				}
			}
		}
	}
}


static void Rock_Vehicles(Coord const & coord, double rocking_force, TechnoClass const * source, bool isbridge)
{
	Cell cell = coord.As_Cell();
	ObjectClass * object;

	for (int x = cell.X - 3; x <= cell.X + 3; x++) {
		for (int y = cell.Y - 3; y <= cell.Y + 3; y++) {
			object = isbridge ? Map[Cell(x, y)].Cell_Occupier(true) : Map[Cell(x, y)].Cell_Occupier(false);

			while (object) {
				TechnoClass * techno = Dynamic_Cast<TechnoClass *>(object);
				if (techno != NULL) {
					if (Cell(x, y) == cell && source) {
						Coord tcoord = techno->PositionCoord;

						Coord scoord = source->PositionCoord;
						TPoint3D<float> rockdirf((float)(scoord.X - tcoord.X), (float)(scoord.Y - tcoord.Y), (float)(scoord.Z - tcoord.Z));
						rockdirf = rockdirf.Normalize() * 10;

						tcoord += Coord(rockdirf.X, rockdirf.Y, rockdirf.Z);
						techno->Rock(tcoord, rocking_force);
					} else {
						techno->Rock(coord, rocking_force);
					}
				}
				object = object->Next;
			}
		}
	}
}


static void Damage_Overlay(Cell const & cell, int strength, WarheadTypeClass const * warhead, bool dochainreaction)
{
	/*
	**	If there is a wall present at this location, it may be destroyed. Check to
	**	make sure that the warhead is of the kind that can destroy walls.
	*/
	CellClass * cellptr = &Map[cell];
	if (cellptr->Overlay != OVERLAY_NONE) {
		OverlayTypeClass const * optr = OverlayTypes[cellptr->Overlay];

		if (optr->IsChainReaction && (!optr->IsTiberium || warhead->IsTiberiumDestroyer) && dochainreaction) {
			Chain_Reaction_Damage(cell);
			cellptr->Reduce_Tiberium(strength / 10);
		}

		if (optr->IsWall && (warhead->IsWallDestroyer || (warhead->IsWoodDestroyer && optr->Armor == ARMOR_WOOD))) {
			cellptr->Reduce_Wall(strength);
		}

		if (cellptr->Overlay == OVERLAY_NONE) {
			TechnoClass::Remove_Target(cellptr);
		}
	}
}


static void Add_Cell_Effects(Cell const & cell, WarheadTypeClass const * warhead, int distance, int range)
{
	Coord coord = cell.As_Coord(Map.Get_Height_GL(cell));

	// Without a chance, this doesn't use up a random number.
	auto happens = [&](double chance, double percent_at_max) {
		chance = Value_At_Distance(chance, percent_at_max, distance, range);
		return(chance > 0 && Probability_Of(chance));
	};

	if (happens(warhead->ScorchChance, warhead->ScorchPercentAtMax)) {
		SmudgeTypeClass::Scorch_The_Ground(coord, 100, 100);
	} else if (happens(warhead->CraterChance, warhead->CraterPercentAtMax)) {
		SmudgeTypeClass::Crater_The_Ground(coord, 100, 100);
	}

	if (happens(warhead->CellAnimChance, warhead->CellAnimPercentAtMax)) {
		TypeList<AnimTypeClass const *> const & anims = warhead->CellAnim.Count() > 0 ? warhead->CellAnim : Rule->OnFire;
		if (anims.Count() > 0) {
			new AnimClass(anims[Random_Pick(0, anims.Count() - 1)], coord);
		}
	}
}


// Damages walls and Tiberium, and adds the scorch marks, craters and animations of the warhead.
// Without CellSpread, only in the cell of the explosion.
static void Damage_Ground(Coord const & coord, int strength, WarheadTypeClass const * warhead, bool dochainreaction, bool leavemarks)
{
	Cell cell = coord.As_Cell();
	bool near_ground = abs(coord.Z - Map.Get_Height_GL(coord)) < LEVEL_LEPTON_H;

	if (warhead->CellSpread < 0) {
		Damage_Overlay(cell, strength, warhead, dochainreaction);
		if (leavemarks && near_ground && Map.In_Radar(cell)) {
			Add_Cell_Effects(cell, warhead, 0, 0);
		}
		return;
	}

	if (!near_ground) return;

	int range = Explosion_Range(warhead);
	int radius = (range + CELL_LEPTON_W - 1) / CELL_LEPTON_W;
	Coord center = cell.As_Coord(Map.Get_Height_GL(cell));

	for (int y = -radius; y <= radius; y++) {
		for (int x = -radius; x <= radius; x++) {
			Cell newcell = cell + Cell(x, y);
			if (!Map.In_Radar(newcell)) continue;

			int distance = Explosion_Distance(center, newcell.As_Coord(Map.Get_Height_GL(newcell)));
			if (distance <= range) {
				Damage_Overlay(newcell, strength, warhead, dochainreaction);
				if (leavemarks) {
					Add_Cell_Effects(newcell, warhead, distance, range);
				}
			}
		}
	}
}


static void Damage_Bridges(Coord const & coord, int strength, WarheadTypeClass const * warhead)
{
	Cell cell = coord.As_Cell();
	CellClass * cellptr = &Map[cell];
	bool ion_cannon = warhead == Rule->IonCannonWarhead;

	IsometricTileType ittype1 = IsometricTileType(cellptr->ITType - IsometricTileTypeClass::BridgeSet + 1);
	CellClass * bridge_deck = cellptr->Get_Bridge_Deck_CellClass();

	if (bridge_deck && bridge_deck->Is_Overlay_Bridge() ||
		ittype1 == IsometricTileTypeClass::BridgeMiddle1 + 0 || ittype1 == IsometricTileTypeClass::BridgeMiddle1 + 1 ||
		ittype1 == IsometricTileTypeClass::BridgeMiddle1 + 2 || ittype1 == IsometricTileTypeClass::BridgeMiddle1 + 3 ||
		ittype1 == IsometricTileTypeClass::BridgeMiddle2 + 0 || ittype1 == IsometricTileTypeClass::BridgeMiddle2 + 1 ||
		ittype1 == IsometricTileTypeClass::BridgeMiddle2 + 2 || ittype1 == IsometricTileTypeClass::BridgeMiddle2 + 3) {
		if (!cellptr->IsUnderBridge || coord.Z <= BRIDGE_LEPTON_HEIGHT + LEVEL_LEPTON_H * (cellptr->Height + 1) && coord.Z > BRIDGE_LEPTON_HEIGHT + LEVEL_LEPTON_H * (cellptr->Height - 2)) {
			if (warhead->IsWallDestroyer && (warhead == Rule->IonCannonWarhead || Random_Pick(1, Rule->BridgeStrength) < strength)) {
				bool bridge_damaged = false;
				int tries=4;
				do {
					bridge_damaged = Map.Damage_Bridge(cell);
					tries--;
					if (bridge_damaged) {
						break;
					}
				// The ion cannon tries up to four times.
				} while (ion_cannon && tries > 0);

				if (bridge_damaged) {
					TechnoClass::Remove_Target(cellptr);
				}
				Point2D point;
				TacticalMap->Coord_To_Pixel(coord, point);
				TacticalMap->Register_Dirty_Area(Rect(point.X - 128, point.Y - 128, 256, 256), false);
			}
		}
	}

	IsometricTileType ittype2 = IsometricTileType(cellptr->ITType - IsometricTileTypeClass::TrainBridgeSet + 1);

	if (bridge_deck && bridge_deck->Is_Overlay_Rail_Bridge() ||
		ittype2 == IsometricTileTypeClass::BridgeMiddle1 + 0 || ittype2 == IsometricTileTypeClass::BridgeMiddle1 + 1 ||
		ittype2 == IsometricTileTypeClass::BridgeMiddle1 + 2 || ittype2 == IsometricTileTypeClass::BridgeMiddle1 + 3 ||
		ittype2 == IsometricTileTypeClass::BridgeMiddle2 + 0 || ittype2 == IsometricTileTypeClass::BridgeMiddle2 + 1 ||
		ittype2 == IsometricTileTypeClass::BridgeMiddle2 + 2 || ittype2 == IsometricTileTypeClass::BridgeMiddle2 + 3) {
		if (!cellptr->IsUnderBridge || coord.Z <= BRIDGE_LEPTON_HEIGHT + LEVEL_LEPTON_H * (cellptr->Height + 1) && coord.Z > BRIDGE_LEPTON_HEIGHT + LEVEL_LEPTON_H * (cellptr->Height - 2)) {
			if (warhead->IsWallDestroyer && (warhead == Rule->IonCannonWarhead || Random_Pick(1, Rule->BridgeStrength) < strength)) {
				bool bridge_damaged = false;
				int tries=4;
				do {
					bridge_damaged = Map.Damage_Bridge(cell);
					tries--;
					if (bridge_damaged) {
						break;
					}
				} while (ion_cannon && tries > 0);

				if (bridge_damaged) {
					TechnoClass::Remove_Target(cellptr);
				}
				Point2D point;
				TacticalMap->Coord_To_Pixel(coord, point);
				TacticalMap->Register_Dirty_Area(Rect(point.X - 96, point.Y - 96, 192, 192), false);
			}
		}
	}

	if (cellptr->Overlay >= OVERLAY_LOWBRIDGE_01 && cellptr->Overlay <= OVERLAY_LOWBRIDGE_26) {
		if (warhead == Rule->IonCannonWarhead || Random_Pick(1, Rule->BridgeStrength) < strength) {
			bool destroyed = Map.Damage_Low_Bridge(cell);
			Map.Damage_Low_Bridge(cell);
			if (destroyed) {
				TechnoClass::Remove_Target(cellptr);
			}
		}
	}
}


// Blows up the barrel in this cell and sets fire to the ones next to it.
static void Explode_Barrel(Coord const & coord)
{
	CellClass * cellptr = &Map[coord.As_Cell()];

	cellptr->Register_For_Redraw();
	cellptr->Overlay = OVERLAY_NONE;
	cellptr->Recalc_Attributes();
	Map.Update_Cell_Zone(cellptr->CellID);
	Map.Update_Cell_Subzones(cellptr->CellID);
	TechnoClass::Remove_Target(cellptr);

	if (Rule->BarrelExplode != NULL) {
		new AnimClass(Rule->BarrelExplode, coord);
	}
	Explosion_Damage(coord, Rule->AmmoCrateDamage, NULL, Rule->C4Warhead, true);
	for (int i = 0; i < Rule->BarrelDebris.Count(); i++) {
		if (Percent_Chance(15)) {
			new VoxelAnimClass(Rule->BarrelDebris[i], coord);
			break;
		}
	}
	if (Percent_Chance(25)) {
		ParticleSystemClass * psys = new ParticleSystemClass(Rule->BarrelParticle, coord);
		psys->Spawn_Held_Particle(coord, coord);
	}

	static FacingType _part_facings[] = { FACING_N, FACING_E, FACING_S, FACING_W };

	for (int f = 0; f < ARRAY_SIZE(_part_facings); f++) {
		Coord adjacent = Adjacent_Coord_With_Height(coord, _part_facings[f]);
		if (Map[adjacent].Overlay != OVERLAY_NONE && OverlayTypes[Map[adjacent].Overlay]->IsExplosive) {
			AnimType type = AnimTypeClass::From_Name("FIRE3");
			if (type != ANIM_NONE) {
				new AnimClass(AnimTypes[type], adjacent, Random_Pick(1, 3) + 3);
			}
		}
	}
}


/***********************************************************************************************
 * Explosion_Damage -- Inflict an explosion damage affect.                                     *
 *                                                                                             *
 *    Processes the collateral damage affects typically caused by an                           *
 *    explosion.                                                                               *
 *                                                                                             *
 * INPUT:   coord    -- The coordinate of ground zero.                                         *
 *                                                                                             *
 *          strength -- Raw damage points at ground zero.                                      *
 *                                                                                             *
 *          source   -- Source of the explosion (who is responsible).                          *
 *                                                                                             *
 *          warhead  -- The kind of explosion to process.                                      *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   This routine can consume some time and will affect the AI                       *
 *             of nearby enemy units (possibly).                                               *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   08/16/1991 JLB : Created.                                                                 *
 *   11/30/1991 JLB : Uses coordinate system.                                                  *
 *   12/27/1991 JLB : Radius of explosion damage effect.                                       *
 *   04/13/1994 JLB : Streamlined.                                                             *
 *   04/16/1994 JLB : Warhead damage type modifier.                                            *
 *   04/17/1994 JLB : Cleaned up.                                                              *
 *   06/20/1994 JLB : Uses object pointers to distribute damage.                               *
 *   06/20/1994 JLB : Source is a pointer.                                                     *
 *   06/18/1996 JLB : Strength could be negative for healing effects.                          *
 *=============================================================================================*/
/// <param name="other">Only for warheads with CellSpread: the center of a second explosion above or below this one. It needs a call of its own, and a unit is only damaged by the closer one.</param>
void Explosion_Damage(Coord const & coord, int strength, TechnoClass * source, WarheadTypeClass const * warhead, bool dochainreaction, Coord const * other, bool leavemarks)
{
	if (Scen->Special.IsInert || warhead == NULL) return;

	if (!strength && !warhead->IsWebby) return;

	Cell cell = coord.As_Cell();		// Cell number under explosion.
	bool isbridge = Map[cell].IsUnderBridge && coord.Z > Map.Get_Height_GL(coord) + BRIDGE_LEPTON_HEIGHT / 2;

	Coord center = coord;
	if (warhead->IsSnapToCellCenter) {
		// Keep the height above the ground, also on slopes.
		center = Coord_Snap(coord);
		center.Z += Map.Get_Height_GL(center) - Map.Get_Height_GL(coord);
	}

	// The lower of two explosions damages the units for both, so that none is damaged twice.
	if (other == NULL || coord.Z < other->Z) {
		Damage_Objects(center, strength, source, warhead, isbridge, other);
	}

	double rocking_force = std::min(strength * 0.01, 4.0);
	// Rock the vehicles nearby.
	if (warhead->IsRocker && rocking_force > 0.3) {
		Rock_Vehicles(coord, rocking_force, source, isbridge);
	}

	Damage_Ground(coord, strength, warhead, dochainreaction, leavemarks);

	/*
	**	If there is a bridge at this location, then it may be destroyed by the
	**	combat damage.
	*/
	if (Scen->Special.IsDestroyBridges && warhead->IsWallDestroyer) {
		Damage_Bridges(coord, strength, warhead);
	}

	CellClass * cellptr = &Map[cell];
	if (cellptr->Overlay != OVERLAY_NONE && OverlayTypes[cellptr->Overlay]->IsExplosive) {
		Explode_Barrel(coord);
	}

	// Deform the ground and collapse cliffs.
	if (strength > warhead->DeformThreshhold) {
		if (Percent_Chance((strength * 0.01) * warhead->Deform * 100.0) && !(Map[coord].IsUnderBridge && coord.Z >= BRIDGE_LEPTON_HEIGHT + Map.Get_Height_GL(coord))) {
			Map.Deform_Terrain(coord.As_Cell(), false);
		}
	}

	if (cellptr->Is_Tile_Destroyable_Cliff()) {
		if (Percent_Chance(Rule->CollapseChance)) {
			Map.Collapse_Cliff(cellptr);
		}
	}

	if (warhead->Particle) {
		ParticleSystemClass * psys;
		if (warhead->Particle->BehavesLike == PSYS_BEHAVIOR_GAS) {
			psys = GasSystem;
		} else {
			psys = new ParticleSystemClass(warhead->Particle, coord);
		}
		psys->Spawn_Held_Particle(coord, coord);
	}

	// Crack the ice.
	if ((warhead->IsWallDestroyer || warhead->IsFire) && !(Map[coord].IsUnderBridge && coord.Z >= BRIDGE_LEPTON_HEIGHT + Map.Get_Height_GL(coord))) {
		Map.DirtyIceCells.Clear();
		if (Map.Crack_Ice(cellptr, NULL)) {
			Map.Recalc_Ice_Cells();
		}
	}
}


/***********************************************************************************************
 * Combat_Anim -- Determines explosion animation to play.                                      *
 *                                                                                             *
 *    This routine is called when a projectile impacts. This routine will determine what       *
 *    animation should be played.                                                              *
 *                                                                                             *
 * INPUT:   damage   -- The amount of damage this warhead possess (warhead size).              *
 *                                                                                             *
 *          warhead  -- The type of warhead.                                                   *
 *                                                                                             *
 *          land     -- The land type that this explosion is over. Sometimes, this makes       *
 *                      a difference (especially over water).                                  *
 *                                                                                             *
 * OUTPUT:  Returns with the animation to play. If no animation is to be played, then          *
 *          ANIM_NONE is returned.                                                             *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/19/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
AnimTypeClass const * Combat_Anim(int damage, WarheadTypeClass const * warhead, LandType land, Coord const & coord)
{
	enum {
		DAMAGE_PER_SPLASH_ANIM = 35,
		DAMAGE_PER_EXPLOSION_ANIM = 25
	};

	/*
	**	For cases of no damage or invalid warhead, don't have any
	**	animation effect at all.
	*/
	if (damage == 0 || warhead == NULL) {
		return(NULL);
	}

	if (land == LAND_WATER && warhead->IsConventional && !(Map[coord].IsUnderBridge && coord.Z >= BRIDGE_LEPTON_HEIGHT + Map.Get_Height_GL(coord))) {
		if (Rule->SplashList.Count()) {
			int val = std::min(damage, DAMAGE_PER_SPLASH_ANIM * Rule->SplashList.Count() - 1);
			return(Rule->SplashList[val / DAMAGE_PER_SPLASH_ANIM]);
		}
		return(NULL);
	}

	if (warhead->ExplosionSet.Count()) {
		if (warhead->IsEMEffect) {
			return(warhead->ExplosionSet[Random_Pick(0, warhead->ExplosionSet.Count() - 1)]);
		}
		int val = std::min(damage, DAMAGE_PER_EXPLOSION_ANIM * warhead->ExplosionSet.Count() - 1);
		return(warhead->ExplosionSet[val / DAMAGE_PER_EXPLOSION_ANIM]);
	}

	return(NULL);
}


void Combat_Lighting(Coord coord, int damage, WarheadTypeClass const * warhead, bool forced)
{
	// The size of the light is a quarter of the damage, but between 21 and 63.
	if (forced || warhead != NULL && warhead->IsBright) {
		damage *= 64;
		int size = damage >> 8;
		if (size >= 63) {
			size = 63;
		} else if (size <= 21) {
			size = 21;
		}

		new SpotLightClass(coord, size);
	}
}


/***********************************************************************************************
 * Wide_Area_Damage -- Apply wide area damage to the map.                                      *
 *                                                                                             *
 *    This routine will apply damage to a very wide area on the map. The damage will be        *
 *    spread out from the coordinate specified by the radius specified. The amount of damage   *
 *    will attenuate according to the distance from center.                                    *
 *                                                                                             *
 * INPUT:   coord    -- The coordinate that the explosion damage will center about.            *
 *                                                                                             *
 *          radius   -- The radius of the explosion.                                           *
 *                                                                                             *
 *          damage   -- The amount of damage to apply at the center location.                  *
 *                                                                                             *
 *          source   -- Pointer to the purpetrator of the damage (if any).                     *
 *                                                                                             *
 *          warhead  -- The type of warhead that is causing the damage.                        *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/26/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
void Wide_Area_Damage(Coord const & coord, LEPTON radius, int rawdamage, TechnoClass * source, WarheadTypeClass const * warhead)
{
	if (warhead == NULL) return;

	// With CellSpread, one explosion already reaches the whole area.
	if (warhead->CellSpread >= 0) {
		// The coordinate of the nuke has no height.
		Coord center = coord;
		center.Z = std::max(center.Z, Map.Get_Height_GL(center));
		Explosion_Damage(center, rawdamage, source, warhead);
		return;
	}

	int cell_radius = (radius + CELL_LEPTON_W-1) / CELL_LEPTON_W;
	Cell cell = coord.As_Cell();

	if (rawdamage > warhead->DeformThreshhold) {
		if (Percent_Chance((rawdamage * 0.01) * warhead->Deform * 100.0)) {
			Map.Deform_Terrain(coord.As_Cell(), false);
		}
	}

	for (int x = -cell_radius; x <= cell_radius; x++) {
		for (int y = -cell_radius; y <= cell_radius; y++) {
			int xpos = cell.X + x;
			int ypos = cell.Y + y;

			/*
			**	If the potential damage cell is outside of the map bounds,
			**	then don't process it. This unusual check method ensures that
			**	damage won't wrap from one side of the map to the other.
			*/
			if ((unsigned)xpos > MAP_CELL_W) {
				continue;
			}
			if ((unsigned)ypos > MAP_CELL_H) {
				continue;
			}
			Cell tcell = Cell(xpos, ypos);
			if (!Map.In_Radar(tcell)) continue;

			int dist_from_center = Distance(Coord(x+cell_radius, y+cell_radius), Coord(cell_radius, cell_radius));
			double damagemod = 1;
			if (dist_from_center > 0) {
				damagemod = 1.0 / ((double)cell_radius / dist_from_center);
			}
			Coord tcoord = tcell.As_Coord();
			tcoord.Z = Map.Get_Height_GL(tcoord.As_Cell());
			Explosion_Damage(tcoord, rawdamage * damagemod, source, warhead);
		}
	}
}


// acos can't return a negative angle. If the angle gets smaller for a longer distance, aim
// downwards.
bool Calculate_Projectile_Pitch(bool high_arc, int speed, int distance, int height, double gravity, DirType & pitch)
{
	double angle;
	if (Calculate_Projectile_Angle(high_arc, speed, distance, height, gravity, angle)) {

		if (high_arc) {
			pitch = DirType(angle);
			return(true);
		}

		// This fails if the target is at the very end of the range.
		double test;
		if (Calculate_Projectile_Angle(false, speed, distance + 1, height, gravity, test) && test < angle) {
			pitch = DirType(-angle);
		} else {
			pitch = DirType(angle);
		}
		return(true);
	}
	return(false);
}


/// <summary>
/// Returns false if the projectile can't reach the target.
/// </summary>
bool Calculate_Projectile_Angle(bool high_arc, int speed, int distance, int height, double gravity, double & angle)
{
	if ((double)distance == 0.0) {
		distance = 0;
	}

	double dx = (double)distance;
	double dy = (double)height;
	double v = (double)speed;

	double dy2 = dy * dy;
	double vsq = v * v;
	double base = vsq - (dy * gravity);
	double g2 = gravity * gravity;
	double dx2 = dx * dx;

	double value = (v * v * vsq)
				 - (2 * vsq * dy * gravity)
				 - (g2 * dx2);

	double denominator = ((dy2 / dx2) + 1.0) * 2;

	if (value < 0.0 || denominator == 0.0) {
		return(false); // No valid trajectory
	}

	double numerator = !high_arc ? base + std::sqrt(value)
								  : base - std::sqrt(value);

	value = numerator / denominator;

	if (value >= 0.0) {
		angle = DetMath::acos(std::sqrt(value) / v);
		return(true);
	}
	return(false);
}


MPHType Calculate_Projectile_Speed(int range, double gravity)
{
	// Enough for 1.2 times the range on level ground.
	return((MPHType)(int)std::sqrt((double)range * gravity * 1.2));
}


bool Is_Projectile_Trajectory_Valid(int speed, int distance, int height, double gravity)
{
	double v = (double)speed;
	double dx = (double)distance;
	if (dx == 0.0) dx = 0.001; // Avoid division by zero
	double dy = (double)height;

	double y2 = dy * dy;
	double vsq = v * v;
	double g2 = gravity * gravity;
	double x2 = dx * dx;

	double discriminant = (v * v * vsq)
						- (2 * vsq * dy * gravity)
						- (g2 * x2);

	if (discriminant < 0.0) {
		return(false);
	}

	double denominator = 2 * ((y2 / x2) + 1.0);
	if (denominator == 0.0) {
		return(false); // No valid trajectory
	}

	double base = vsq - (dy * gravity);

	if (((base + std::sqrt(discriminant)) / denominator) >= 0.0 ||
		((base - std::sqrt(discriminant)) / denominator) >= 0.0) {
		return(true); // Valid trajectory exists
	}
	return(false); // No valid trajectory
}


int Get_Explosion_Z(Coord coord)
{
	return(-15);
}


double Get_Floater_Gravity(void)
{
	return(Rule->Gravity * 0.5);
}
