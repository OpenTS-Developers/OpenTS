/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "ini.h"
#include "wdtnet.h"

#include <cstdio>

using namespace WorldDominationTour;


Territory::Territory(int id, const char * fname, INIClass const & ini, const char * name, int side, MSEngine & engine, ConvertClass * drawer, MS_ANIM_LIST * anims, Point2D const & pos) :
	ID(id),
	OwnerAnim(NULL),
	HighlightAnim(NULL),
	TargetAnim(NULL)
{
	ini.Get_String(name, "Name", 0, Name, sizeof(Name));

	char desc[64];
	sprintf(desc, "%sDescription", side == 3 ? "NOD" : "GDI");
	ini.Get_String(name, desc, 0, Description, sizeof(Description));

	Target = ini.Get_Point(name, "Target", Target);

	Point2D origin;
	origin = ini.Get_Point(name, "Origin", origin);
	origin += pos;

	OwnerAnim = new MSOverlayAnim(fname, origin.X, origin.Y, drawer, 3, anims, true, -1);
	OwnerAnim->Set_Active(false);
	engine.Add_Animation(OwnerAnim);

	HighlightAnim = new MSOverlayAnim(fname, origin.X, origin.Y, drawer, 2, anims, true, 0);
	HighlightAnim->Set_Active(false);
	engine.Add_Animation(HighlightAnim);
}


Territory::~Territory(void)
{
	//nothing
}


void Territory::Set_Owner_State(int state, MSEngine & engine, bool wait)
{
	if (OwnerAnim != NULL) {
		// The states are those of State::TerritoryState.
		int frame = -1;
		switch (state) {
			case 1:
				frame = 3;
				break;
			case 2:
				frame = 2;
				break;
			case 3:
				frame = 1;
				break;
		}
		Rect oldanimrect = OwnerAnim->Get_Rect();
		if (frame >= 0) {
			OwnerAnim->Set_Frame(frame);
			OwnerAnim->Set_Active(true);
			OwnerAnim->Restart();
		} else {
			OwnerAnim->Set_Active(false);
		}

		Rect newanimrect = OwnerAnim->Get_Rect();
		Rect rect = Union(newanimrect, oldanimrect);
		engine.Restore_Anims(rect);
		engine.Restore_And_Advance();
		// The parameter has no effect.
		if (wait) {
			engine.Wait_Delay(1);
		} else {
			engine.Wait_Delay(1);
		}

	}
}


void Territory::Set_Highlight(bool active, MSEngine & engine)
{
	if (HighlightAnim != NULL) {
		HighlightAnim->Set_Active(active);
		HighlightAnim->Restart();

		engine.Restore_Anims(HighlightAnim->Get_Rect());
		engine.Restore_And_Advance();
		engine.Wait_For_Anim(HighlightAnim);
	}
}


void Territory::Set_Target_Anim(MSAnim * anim)
{
	TargetAnim = anim;
}


MSAnim * Territory::Remove_Target_Anim(void)
{
	MSAnim * old = TargetAnim;
	TargetAnim = NULL;
	return(old);
}


Territory * WorldDominationTour::Find_Territory_By_ID(TERR_LIST & terr, int id)
{
	for (Territory * territory : terr) {
		if (territory->ID == id) {
			return(territory);
		}
	}

	return(NULL);
}
