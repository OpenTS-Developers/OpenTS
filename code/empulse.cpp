/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "empulse.h"

#include "_map.h"
#include "_rules.h"
#include "aircraft.h"
#include "airctype.h"
#include "anim.h"
#include "building.h"
#include "ccrand.h"
#include "cell.h"
#include "crc.h"
#include "globals.h"
#include "house.h"
#include "infantry.h"
#include "infatype.h"
#include "mouse.h"
#include "rules.h"
#include "savestream.h"
#include "sun.h"
#include "tag.h"
#include "tracker.h"
#include "unit.h"
#include "unittype.h"

DynamicVectorClass<EMPulseClass *> EMPulseClass::EMPulses;


/// <summary>
/// The EMP takes effect immediately.
/// </summary>
/// <param name="spread">Cells.</param>
/// <param name="duration">Frames.</param>
EMPulseClass::EMPulseClass(Cell cell, int spread, int duration, TechnoClass * source) :
	BASECLASS(),
	CellID(cell),
	Spread(spread),
	CreationFrame(Frame),
	Duration(duration)
{
	Create_ID();
	EMPulses.Add(this);
	Create(source);
}


EMPulseClass::EMPulseClass(void) :
	BASECLASS(),
	CellID(CELL_NONE),
	Spread(0),
	CreationFrame(0),
	Duration(0)
{
	EMPulses.Add(this);
}


EMPulseClass::~EMPulseClass(void)
{
	if (GameActive) {
		Destroy();
	}
	Detach_This_From_All(this, true);
	EMPulses.Delete(this);
}


void EMPulseClass::Reset(void)
{
	while (EMPulses.Count()) {
		delete EMPulses[0];
	}
}


void EMPulseClass::Update_All(void)
{
	for (int i = EMPulses.Count() - 1; i >= 0; i--) {
		EMPulseClass * pulse = EMPulses[i];
		if (Frame >= pulse->CreationFrame + pulse->Duration) {
			delete pulse;
		}
	}
}


void EMPulseClass::Create(TechnoClass * source)
{
	if (Duration + CreationFrame > Frame) {
		int spread_sq = Spread * Spread;

		// Aircraft on the ground.
		for (int i = 0; i < Aircraft.Count(); i++) {
			AircraftClass * aircraft = Aircraft[i];
			if (aircraft->IsDown && !aircraft->IsInLimbo && !aircraft->In_Air() && aircraft->Strength > 0) {
				if (aircraft->Center_Coord().Distance_To(CellID.As_Coord()) < Spread * CELL_LEPTON) {
					aircraft->Spring_Tag(TEVENT_PARALYZED, aircraft, CELL_NONE, false, source);
					if (!aircraft->Class->Is_Immune_To_EMP()) {
						aircraft->Crash(source);
					}
				}
			}
		}

		// Units underground.
		for (int j = 0; j < DisplayClass::Layer[LAYER_UNDERGROUND].Count(); j++) {
			FootClass * foot = (FootClass *)DisplayClass::Layer[LAYER_UNDERGROUND][j];
			Cell center = foot->PositionCoord;
			int x = center.X - CellID.X;
			int y = center.Y - CellID.Y;
			if (x * x + y * y < spread_sq) {
				if (!foot->TClass->Is_Immune_To_EMP()) {
					foot->Locomotion->Power_Off();
					if (foot->Locomotion->Is_Moving()) {
						foot->Locomotion->Stop_Moving();
					}
					foot->StunDuration = Duration;
					AnimClass * sparks = Rule->EMPulseSparkles != NULL ? new AnimClass(Rule->EMPulseSparkles, foot->Center_Coord(), Random_Pick(0, 25)) : NULL;
					if (sparks != NULL) {
						sparks->Attach_To(foot);
					}
				}
				foot->Spring_Tag(TEVENT_PARALYZED, foot, CELL_NONE, false, source);
			}
		}

		// Buildings and units in the cells.
		for (int y = -Spread; y <= Spread; y++) {
			for (int x = -Spread; x <= Spread; x++) {
				Cell cell = Cell(x, y) + CellID;
				if (cell.X >= 0 && cell.X < MAP_CELL_W && cell.Y >= 0 && cell.Y < MAP_CELL_H) {
					if (Map.Is_Valid(cell)) {
						int dx = cell.X - CellID.X;
						int dy = cell.Y - CellID.Y;
						if (dx * dx + dy * dy <= spread_sq) {
							CellClass & cellptr = Map[cell];

							BuildingClass * building = cellptr.Cell_Building();
							if (building != NULL) {
								// Buildings cover several cells, so only disable them at their
								// center.
								if (building->Center_Coord().As_Cell() == cell) {
									if (!building->Class->IsInvisibleInGame) {
										if (!building->Class->Is_Immune_To_EMP()) {
											if (building->Class->IsLimpetMine == true) {
												building->Do_Destruction(NULL, source, true, building->Occupy_List());
											} else {
												building->Power_Off();
												building->StunDuration = Duration;
												if (building->Class->IsRadar) {
													building->House->RecalcRadar = true;
												}
												if (building->Class->Is_Mobile_Deployer()) {
													Coord coord = building->Center_Coord();
													coord.X += CELL_LEPTON_W / 4;
													coord.Y += CELL_LEPTON_H / 4;
													coord.Z += LEVEL_LEPTON_H / 2;
													AnimClass * sparks = Rule->EMPulseSparkles != NULL ? new AnimClass(Rule->EMPulseSparkles, coord, Random_Pick(0, 25)) : NULL;
													if (sparks != NULL) {
														sparks->Attach_To(building);
													}
												}
											}
										}
										building->Spring_Tag(TEVENT_PARALYZED, building, CELL_NONE, false, source);
									}
								}
							} else {
								TechnoClass * techno = cellptr.Cell_Techno();
								while (techno != NULL) {
									bool immune = techno->TClass->Is_Immune_To_EMP();

									bool caught = false;
									if ((techno->RTTI == RTTI_UNIT || techno->RTTI == RTTI_AIRCRAFT) && techno->Is_Foot()) {
										if (((FootClass *)techno)->Locomotion != NULL) {
											// A unit doesn't disable itself with its EMP.
											caught = immune || techno != source;
										}
									}
									if (techno->RTTI == RTTI_INFANTRY && ((InfantryClass *)techno)->Class->IsCyborg) {
										caught = true;
									}

									if (caught) {
										if (immune) {
											techno->Spring_Tag(TEVENT_PARALYZED, techno, CELL_NONE, false, source);
										} else if (techno->RTTI != RTTI_UNIT || (!((UnitClass *)techno)->Class->IsLargeVisceroid && !((UnitClass *)techno)->Class->IsSmallVisceroid)) {
											FootClass * foot = ((FootClass *) techno);
											foot->Locomotion->Power_Off();
											if (foot->Locomotion->Is_Moving()) {
												foot->Locomotion->Stop_Moving();
											}
											foot->StunDuration = Duration;
											AnimClass * sparks = Rule->EMPulseSparkles != NULL ? new AnimClass(Rule->EMPulseSparkles, foot->Center_Coord(), Random_Pick(0, 25)) : NULL;
											if (sparks != NULL) {
												sparks->Attach_To(foot);
											}
											foot->Spring_Tag(TEVENT_PARALYZED, foot, CELL_NONE, false, source);
										}
									}
									if (techno->Next == NULL || !techno->Next->Is_Techno()) break;
									techno = (TechnoClass *)techno->Next;
								}
							}
						}
					}
				}
			}
		}
	}
}


void EMPulseClass::Destroy(void)
{
	int spread_sq = Spread * Spread;
	for (int y = -Spread; y <= Spread; y++) {
		for (int x = -Spread; x <= Spread; x++) {
			Cell cell = Cell(x, y) + CellID;
			if (cell.X >= 0 && cell.X < MAP_CELL_W && cell.Y >= 0 && cell.Y < MAP_CELL_H) {
				if (Map.Is_Valid(cell)) {
					int dx = cell.X - CellID.X;
					int dy = cell.Y - CellID.Y;
					if (dx * dx + dy * dy <= spread_sq) {
						CellClass & cellptr = Map[cell];
						cellptr.IsAffectedByEMP = false;
					}
				}
			}
		}
	}
}


void EMPulseClass::Compute_CRC(CRCEngine &crc) const
{
	BASECLASS::Compute_CRC(crc);
	crc(CellID.X);
	crc(CellID.Y);
	crc(Spread);
	crc(CreationFrame);
	crc(Duration);
}


ClassID EMPulseClass::Class_ID(void) const
{
	return(ClassID_EMPulseClass);
}


void EMPulseClass::Serialize(SaveStreamClass & stream)
{
	BASECLASS::Serialize(stream);

	stream.Serialize(CellID);
	stream.Serialize(Spread);
	stream.Serialize(CreationFrame);
	stream.Serialize(Duration);
}
