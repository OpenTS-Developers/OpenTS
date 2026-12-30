/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "ion.h"

#include "_convert.h"
#include "_map.h"
#include "_mixfile.h"
#include "_rect.h"
#include "_rules.h"
#include "_surface.h"
#include "aircraft.h"
#include "anim.h"
#include "audio/audioengine.h"
#include "building.h"
#include "ccrand.h"
#include "cell.h"
#include "combat.h"
#include "convert.h"
#include "data.h"
#include "draw.h"
#include "foot.h"
#include "globals.h"
#include "gscreen.h"
#include "house.h"
#include "language/language.h"
#include "laser.h"
#include "lightcon.h"
#include "mixfile.h"
#include "mouse.h"
#include "rules.h"
#include "savestream.h"
#include "scenario.h"
#include "scheme.h"
#include "session.h"
#include "sun.h"
#include "theme.h"
#include "voc.h"
#include "vox.h"

#include "color.hh"

#define STATIC_SHAPE_NAME		"STATIC.SHP"
#define STATIC_SHAPE_WIDTH		56
#define STATIC_SHAPE_HEIGHT		48
#define STATIC_DELAY			7


bool IonStormClass::IsActive = false;
int IonStormClass::StartFrame = -1;
int IonStormClass::Duration = -1;
int IonStormClass::Deferment = 0;
ShapeSet const * IonStormClass::StaticShape = NULL;
namespace {

char const * const STORM_SOUND_NAME = "IONSTORM";
char const * const STORM_THEME_NAME = "IONSTORM";

bool Storm_Sound_Present(VocClass const * sound)
{
	if (sound == NULL || !sound->Can_Play()) {
		return(false);
	}
	AudioEventTypeClass const & type = sound->Type_Data();
	for (unsigned i = 0; i < type.SoundCount; i++) {
		char filename[64];
		if (AudioEngineClass::Find_Named_File(type.Sounds[i], filename, sizeof(filename))) {
			return(true);
		}
	}
	return(false);
}

}

AudioHandle IonStormClass::StormSound;
bool IonStormClass::UsesStormSound = false;


void IonStormClass::Init(void)
{
	Stop_Audio();
	Theme.End_Interruption();
	IsActive = false;
	StartFrame = -1;
	Duration = -1;
	Deferment = 0;
}


bool IonStormClass::Save(SaveStreamClass & stream)
{
	Serialize(stream);
	return(!stream.Was_Error());
}


bool IonStormClass::Load(SaveStreamClass & stream)
{
	stream.Set_Context("IonStormClass");
	Serialize(stream);
	return(!stream.Was_Error());
}


void IonStormClass::Serialize(SaveStreamClass & stream)
{
	stream.Serialize(IsActive);
	stream.Serialize(StartFrame);
	stream.Serialize(Duration);
	stream.Serialize(Deferment);
}


void IonStormClass::Do_Screen_Static(int shapenum)
{
	if (!ScenarioInit) {
		static int removed_count = -1;
		if (removed_count != MFCD::RemovedCount) {
			removed_count = MFCD::RemovedCount;
			StaticShape = (ShapeSet const *)MFCD::Retrieve(STATIC_SHAPE_NAME);
		}
		for (int x = 0; x < TacticalRect.Width; x += STATIC_SHAPE_WIDTH) {
			for (int y = TacticalRect.Y; y < TacticalRect.Y + TacticalRect.Height; y += STATIC_SHAPE_HEIGHT) {
				Draw_Shape(*CompositeSurface, *NormalDrawer, StaticShape, shapenum, Point2D(x, y), Rect(0, 0, TacticalRect.Width, TacticalRect.Y + TacticalRect.Height));
			}
		}
		Update_Visible_Surface(CompositeSurface);
	}
}


void IonStormClass::Set_Ion_Storm_Active(bool active)
{
	IsActive = active;
}


/// <summary>
/// Does nothing during a storm.
/// </summary>
/// <param name="duration">In game frames, or -1.</param>
/// <param name="warning">Game frames until the storm starts. Can't delay a storm that is already
/// coming.</param>
void IonStormClass::Ion_Storm_Begin(int duration, int warning)
{
	int i;
	static int static_frame = 0;

	if (!Is_Ion_Storm_Active()) {
		if (warning != 0) {
			if (Deferment == 0 || Deferment >= warning) {
				Deferment = warning;
			}
			Duration = duration;

		} else {

			Duration = duration;
			StartFrame = Frame;

			// Turn off the units that can't move in an ion storm.
			for (i = Feet.Count() - 1; i >= 0; i--) {
				FootClass * foot = Feet[i];
				if (!foot->IsInLimbo && foot->Locomotion != NULL && foot->Locomotion->Is_Ion_Sensitive()) {
					foot->Locomotion->Power_Off();
					if (foot->RTTI == RTTI_AIRCRAFT) {
						((AircraftClass *)foot)->Crash(NULL);
					}
				}
				// A crash can remove other units from the list.
				if (i > Feet.Count()) {
					i = Feet.Count();
				}
			}

			Scen->DesiredAmbientLight = Scen->IonAmbientLight;
			Set_Ion_Storm_Active(true);
			PlayerPtr->RecalcRadar = true;
			Start_Audio(false);

			CDTimerClass<SystemTimerClass> static_timer;

			// Change the lighting.
			int red = NORMAL_LIGHT * Scen->IonRedTint / 100;
			int green = NORMAL_LIGHT * Scen->IonGreenTint / 100;
			int blue = NORMAL_LIGHT * Scen->IonBlueTint / 100;

			for (i = 0; i < TileDrawers.Count(); i++) {
				TileDrawers[i]->Apply_Tint(red, green, blue, true);
				if (static_timer == 0) {
					Do_Screen_Static(static_frame++);
					if (static_frame >= 30) {
						static_frame = 0;
					}
					static_timer = STATIC_DELAY;
				}
			}

			for (i = 0; i < ColorSchemes.Count(); i++) {
				ColorScheme * scheme = ColorSchemes[i];
				if (scheme->IntensityLevels > 1) {
					scheme->Converter->Apply_Tint(red, green, blue, true);
					if (static_timer == 0) {
						Do_Screen_Static(static_frame++);
						if (static_frame >= 30) {
							static_frame = 0;
						}
						static_timer = STATIC_DELAY;
					}
				}
			}

			Map.Update_Cell_Colors();
			Session.Messages.Add_Message(NULL, 0, Fetch_String(TXT_ION_STORM), GREEN, TextPrintType(TPF_USE_GRAD_PAL|TPF_FULLSHADOW|TPF_LED|TPF_8POINT), TICKS_PER_SECOND * 10);
			Map.Flag_To_Redraw(GS_REDRAW_TACTICAL);
		}
	}
}


void IonStormClass::Ion_Storm_End(void)
{
	int i;
	static int static_frame = 0;

	if (Is_Ion_Storm_Active()) {
		for (i = 0; i < Feet.Count(); i++) {
			FootClass * foot = Feet[i];
			if (foot->Locomotion != NULL && foot->Locomotion->Is_Ion_Sensitive()) {
				foot->Locomotion->Power_On();
			}
		}

		Scen->DesiredAmbientLight = Scen->AmbientLight;
		Set_Ion_Storm_Active(false);
		if (PlayerPtr) PlayerPtr->RecalcRadar = true;
		End_Audio();

		CDTimerClass<SystemTimerClass> static_timer;

		for (i = 0; i < TileDrawers.Count(); i++) {
			TileDrawers[i]->Apply_Tint(-1, -1, -1, false);
			if (static_timer == 0) {
				Do_Screen_Static(static_frame++);
				if (static_frame >= 30) {
					static_frame = 0;
				}
				static_timer = STATIC_DELAY;
			}
		}

		for (i = 0; i < ColorSchemes.Count(); i++) {
			ColorSchemes[i]->Converter->Apply_Tint(-1, -1, -1, false);
			if (static_timer == 0) {
				Do_Screen_Static(static_frame++);
				if (static_frame >= 30) {
					static_frame = 0;
				}
				static_timer = STATIC_DELAY;
			}
		}

		Map.Update_Cell_Colors();
		Map.Flag_To_Redraw(GS_REDRAW_TACTICAL);
	}
}


bool IonStormClass::Is_Ion_Storm_Active(void)
{
	return(IsActive);
}


void IonStormClass::Lightning_Bolt(Cell cell)
{
	int i;

	CellClass * cellptr = &Map[cell];
	int cell_height = cellptr->Height;
	int bheight = (cellptr->IsUnderBridge ? BRIDGE_LEPTON_HEIGHT : 0);
	Coord coord(cell, bheight);
	coord.Z += LEVEL_LEPTON_H * cell_height;
	if (coord != COORD_NONE) {
		Sound_Effect(Rule->LightningSound);
		int damage = Rule->LightningDamage;
		AnimTypeClass const * anim = Combat_Anim(damage, Rule->IonStormWarhead, cellptr->Land_Type(), coord);
		if (anim != NULL) {
			new AnimClass(anim, coord, 0, 1, ShapeFlags_Type(SHAPE_WIN_REL|SHAPE_CENTER|SHAPE_ZGRAD), Get_Explosion_Z(coord));
		}

		bool debris = false;
		BuildingClass * building = cellptr->Cell_Building();
		TechnoClass * techno = cellptr->Cell_Techno();

		if (building == NULL && techno == NULL) {
			switch (cellptr->Land_Type()) {
				case LAND_ROAD:
				case LAND_ROCK:
				case LAND_WALL:
				case LAND_WEEDS:
					debris = true;
					break;
			}
		}

		Combat_Lighting(coord, damage, Rule->IonStormWarhead);
		Explosion_Damage(coord, damage, NULL, Rule->IonStormWarhead);

		if (building != cellptr->Cell_Building() || techno != cellptr->Cell_Techno() || cellptr->Height != cell_height || debris == true) {
			int count = Random_Pick(2, 6);
			for (i = 0; i < count; i++) {
				//new AnimClass(Rule->MetallicDebris.Random_Pick(Scen->RandomNumber), coord);
				if (Rule->MetallicDebris.Count() > 0) {
					new AnimClass(Rule->MetallicDebris[Random_Pick(0, Rule->MetallicDebris.Count()-1)], coord);
				}
			}
		}

		// Draw the lightning from the ground up.
		Coord crd = coord;
		while (crd.Z < 200 * LEVEL_LEPTON_H) {
			crd.X += Random_Pick(-128, 128);
			crd.Y += Random_Pick(-128, 128);
			crd.Z += Random_Pick(0, 3 * LEVEL_LEPTON_H);
			new LaserDrawClass(coord, crd, 0, RGBClass(240, 240, 255), RGBClass(230, 230, 240), RGBClass(0, 0, 0), 10, true, false, 1, 0);
			coord = crd;
		}
	}
}


void IonStormClass::AI(void)
{
	if (Is_Ion_Storm_Active()) {
		if (Duration != -1 && StartFrame + Duration < Frame) {
			Ion_Storm_End();
			return;
		}

		if (UsesStormSound && StormSound.Is_Finished()) {
			StormSound = Sound_Effect(VocClass::From_Name(STORM_SOUND_NAME));
		}

		if (Random_Pick(0, 1000) < Rule->LightningFrequency) {
			Cell cell(-1, -1);
			if (!Percent_Chance(Rule->LightningRandomness)) {
				int chance = -1;
				DynamicVectorClass<TechnoClass *> targets;
				for (int i = 0; i < Technos.Count(); i++) {
					TechnoClass * techno = Technos[i];

					if (!techno->IsActive) continue;
					if (techno->RTTI == RTTI_AIRCRAFT) continue;

					// In percent.
					chance = 2;

					if (((TechnoTypeClass const *)techno->Class_Of())->IsLightningRod) {
						switch ((RTTIType)techno->RTTI) {
							case RTTI_BUILDING:
								if (((BuildingClass *)techno)->IsOn) {
									chance = 42;
								}
								break;

							case RTTI_UNIT:
							case RTTI_INFANTRY:
								if (((FootClass *)techno)->Locomotion->Is_Powered()) {
									chance = 12;
								}
								break;
						}
					}

					if ((!techno->Is_Foot() || ((FootClass *)techno)->Team == NULL || !((FootClass *)techno)->Team->Class->IsIonImmune || ((TechnoTypeClass const *)techno->Class_Of())->IsLightningRod) &&
						chance != -1 && Percent_Chance(chance)) {
						targets.Add(techno);
					}
				}

				if (targets.Count()) {
					cell = targets[Random_Pick(0, targets.Count() - 1)]->Center_Coord().As_Cell();
				}
			} else {
				while (!Map.In_Radar(cell)) {
					cell = Cell(Random_Pick(0, Map.MapRect.Width), Random_Pick(0, Map.MapRect.Height));
				}
			}

			if (cell != Cell(-1, -1)) {
				Lightning_Bolt(cell);
			}
		}
	} else {
		if (Deferment != 0) {
			Deferment--;
			if (Deferment == 0) {
				Ion_Storm_Begin(Duration, 0);
			} else {
				if (Deferment % (TICKS_PER_SECOND * 15) == 0) {
					Speak(VOX_ION_STORM_APPROACHING);
					Session.Messages.Add_Message(NULL, 0, Fetch_String(TXT_ION_STORM_APPROACHING), GREEN, TextPrintType(TPF_FULLSHADOW|TPF_LED|TPF_8POINT), TICKS_PER_SECOND * 10);
				}
			}
		}
	}
}


/// <summary>
/// Call this after loading a saved game to bring back the effects of an active storm.
/// </summary>
void IonStormClass::Apply_Secondary_Effect(bool do_static)
{
	int i;
	static int static_frame = 0;

	if (Is_Ion_Storm_Active()) {
		for (i = 0; i < Feet.Count(); i++) {
			FootClass * foot = Feet[i];
			if (foot->Locomotion != NULL && foot->Locomotion->Is_Ion_Sensitive()) {
				foot->Locomotion->Power_Off();
			}
		}

		Start_Audio(true);
		Scen->DesiredAmbientLight = Scen->IonAmbientLight;
		PlayerPtr->RecalcRadar = true;

		CDTimerClass<SystemTimerClass> static_timer;

		int red = NORMAL_LIGHT * Scen->IonRedTint / 100;
		int green = NORMAL_LIGHT * Scen->IonGreenTint / 100;
		int blue = NORMAL_LIGHT * Scen->IonBlueTint / 100;

		for (i = 0; i < TileDrawers.Count(); i++) {
			TileDrawers[i]->Apply_Tint(red, green, blue, true);
			if (do_static) {
				if (static_timer == 0) {
					Do_Screen_Static(static_frame++);
					if (static_frame >= 30) {
						static_frame = 0;
					}
					static_timer = STATIC_DELAY;
				}
			}
		}

		for (i = 0; i < ColorSchemes.Count(); i++) {
			ColorScheme * scheme = ColorSchemes[i];
			if (scheme->IntensityLevels > 1) {
				scheme->Converter->Apply_Tint(red, green, blue, true);
				if (do_static) {
					if (static_timer == 0) {
						Do_Screen_Static(static_frame++);
						if (static_frame >= 30) {
							static_frame = 0;
						}
						static_timer = STATIC_DELAY;
					}
				}
			}
		}

		Map.Update_Cell_Colors();
	}
}


void IonStormClass::Start_Audio(bool instant)
{
	VocType voc = VocClass::From_Name(STORM_SOUND_NAME);
	UsesStormSound = Storm_Sound_Present(VocClass_From_Name(STORM_SOUND_NAME));
	if (UsesStormSound) {
		if (StormSound.Is_Finished()) {
			StormSound = Sound_Effect(voc);
		}
		Theme.Set_Storm_Level(true, instant);
	} else {
		Theme.Begin_Interruption(Theme.From_Name(STORM_THEME_NAME));
	}
}


void IonStormClass::End_Audio(void)
{
	if (UsesStormSound) {
		StormSound.End();
		StormSound.Clear();
		UsesStormSound = false;
		Theme.Set_Storm_Level(false, false);
	} else {
		Theme.End_Interruption();
	}
}


void IonStormClass::Restart_Audio(void)
{
	if (Is_Ion_Storm_Active()) {
		Start_Audio(true);
	}
}


void IonStormClass::Stop_Audio(void)
{
	StormSound.Stop();
	StormSound.Clear();
	UsesStormSound = false;
	Theme.Set_Storm_Level(false, true);
}
