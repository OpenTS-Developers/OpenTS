/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "grphmitm.h"

#include "ini.h"
#include "mschoice.h"

GraphicMenuItem * GM_Read_Image_Item(const char * name, INIClass const & ini, MSEngine & engine, Point2D & image_size);
GraphicMenuItem * GM_Read_Shortcut_Item(const char * name, INIClass const & ini);
GraphicMenuItem * GM_Read_Version_Item(const char * name, INIClass const & ini, MSEngine & engine);


/// <summary>
/// Returns NULL if the type is unknown or there is no ID.
/// </summary>
/// <param name="image_size">The top left corner of the background, despite the name.</param>
GraphicMenuItem *GM_Create_Item_From_INI(const char * name, INIClass const & ini, MSEngine & engine, Point2D & image_size)
{
	char type[256];
	ini.Get_String(name, "Type", "", type, sizeof(type));
	GraphicMenuItem * item = NULL;

	if (strcmpi(type, "Image") == 0) {
		item = GM_Read_Image_Item(name, ini, engine, image_size);
	} else if (strcmpi(type, "Shortcut") == 0) {
		item = GM_Read_Shortcut_Item(name, ini);
	} else if (strcmpi(type, "Version") == 0) {
		item = GM_Read_Version_Item(name, ini, engine);
	}

	if (item != NULL) {
		char sound[64];
		if (ini.Get_String(name, "SelectSound", "", sound, sizeof(sound)) > 0) {
			item->Set_Select_Sound(new MSSfxEntry("SelectSound", sound));
		}
	}
	return(item);
}


GraphicMenuItem::GraphicMenuItem(int id) :
	ID(id),
	Selected(false),
	Enabled(true),
	SelectSound(NULL)
{
}


GraphicMenuItem::~GraphicMenuItem(void)
{
	if (SelectSound != NULL) {
		delete SelectSound;
	}
}


void GraphicMenuItem::Set_Selected(bool selected)
{
	if (selected != Selected) {
		Selected = selected;
		On_Selected_Change(selected);
	}
}


void GraphicMenuItem::Set_Enabled(bool enabled)
{
	if (enabled != Enabled) {
		Enabled = enabled;
		On_Enabled_Change(enabled);
	}
}


void GraphicMenuItem::On_Selected_Change(bool)
{
	//nothing
}


void GraphicMenuItem::On_Enabled_Change(bool)
{
	//nothing
}


bool GraphicMenuItem::Is_Mouse_Over(Point2D const & mouse)
{
	return(false);
}


bool GraphicMenuItem::Is_Input_Key(KeyNumType key)
{
	return(false);
}


void GraphicMenuItem::Action(MSEngine * engine)
{
	if (SelectSound != NULL) {
		SelectSound->Play();
	}
}
