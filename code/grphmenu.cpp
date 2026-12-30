/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "grphmenu.h"

#include "_keyboar.h"
#include "_surface.h"
#include "_ui.h"
#include "ccfile.h"
#include "globals.h"
#include "grphmitm.h"
#include "ini.h"
#include "keyboard.h"
#include "msanim.h"
#include "ownrdraw.h"
#include "theme.h"
#include "ui/uishell.h"

GraphicMenu * _Graphic_Menu(INIClass const & ini, const char * name);
GraphicMenuItem * GM_Create_Item_From_INI(const char * name, INIClass const & ini, MSEngine & engine, Point2D & image_size);


/// <summary>
/// Only loads the menu. Call Presentation to show it, and delete it afterwards. Returns NULL if the
/// INI file can't be loaded.
/// </summary>
GraphicMenu * Do_Graphic_Menu(const char * ini, const char * name)
{
	CCFileClass file(ini);
	if (!file.Is_Available()) {
		return(NULL);
	}
	INIClass _ini;
	GraphicMenu * menu = _ini.Load(file) > 0 ? _Graphic_Menu(_ini, name) : NULL;
	return(menu);
}


GraphicMenu * _Graphic_Menu(INIClass const & ini, const char * name)
{
	GraphicMenu * menu = new GraphicMenu;
	char buffer[256];

	if (menu == NULL) {
		return(NULL);
	}

	bool has_background = ini.Get_String(name, "Background", "", buffer, sizeof(buffer)) > 0;
	menu->BackgroundName.Replace_With_Extension(buffer, ".PCX", sizeof(".PCX") - 1);

	Point2D pt(0,0);

	if (has_background) {
		strncat(buffer, ".VQA", sizeof(buffer) - strlen(buffer) - 1);
		MSAnim * anim = NULL;
		if (CCFileClass(buffer).Is_Available()) {
			anim = new MSVQAnim(buffer, AlternateSurface, menu->Engine.Get_Anims(), true);
		}
		if (anim == NULL) {
			anim = new MSPCXAnim(buffer, menu->Engine.Get_Anims(), true);
		}

		menu->Set_Animation(anim);
		pt = anim->Get_Rect().TopLeft;
	}

	if (ini.Get_String(name, "Theme", "", buffer, sizeof(buffer)) > 0) {
		menu->Set_Theme_Name(buffer);
	}

	char entry[8];
	int item_max = ini.Get_Int(name, "ItemMax", 100);
	for (int i = 0; i <= item_max; i++) {
		sprintf(entry, "%d", i);
		if (ini.Get_String(name, entry, "", buffer, sizeof(buffer)) > 0) {
			GraphicMenuItem * item = GM_Create_Item_From_INI(buffer, ini, menu->Engine, pt);
			if (item != NULL) {
				menu->Add_Item(item);
			}
		}
	}

	return(menu);
}


GraphicMenu::GraphicMenu(void) :
	Engine(),
	Items(),
	CurrentAnim(NULL)
{
	BackgroundName.Set("Title.PCX");
	ThemeName.Set("Intro");
}


GraphicMenu::~GraphicMenu(void)
{
	BackgroundName.Release();
	ThemeName.Release();

	for (GraphicMenuItem * item : Items) {
		delete item;
	}
}


void GraphicMenu::Set_Item_Enabled(int id, bool enabled)
{
	for (GraphicMenuItem * item : Items) {
		if (item->Get_ID() == id) {
			item->Set_Enabled(enabled);
		}
	}
}


/// <summary>
/// Returns the ID of the item that the player chose.
/// </summary>
int GraphicMenu::Presentation(void)
{
	Theme.Play_Song(Theme.From_Name(ThemeName.Peek()));

	OwnerDraw::Capture_Mouse();

	HiddenSurface->Fill(0);
	AlternateSurface->Fill(0);

	bool done = false;
	GraphicMenuItem * item = NULL;

	Keyboard->Clear();

	if (CurrentAnim != NULL) {
		Engine.Wait_For_Anim(CurrentAnim);
	}

	Engine.Restore_Anims(AlternateSurface->Get_Rect());
	Engine.Restore_And_Advance();

	while (!done) {
		Engine.Wait_For_Focus();

		Point2D mouse(Get_Mouse_X(), Get_Mouse_Y());

		if (Keyboard->Check() != KN_NONE) {
			KeyNumType key = Keyboard->Get();
			GraphicMenuItem * temp = (key == KN_LMOUSE || key == KN_RETURN) ? Get_Item_Under_Mouse(mouse) : Get_Item_For_Key(key);

			if (temp != NULL) {
				if (item != temp) {
					if (item != NULL) {
						item->Set_Selected(false);
					}
					item = temp;
					if (temp != NULL) {
						temp->Set_Selected(true);
					}
				}
				done = true;
			}
		} else {
			GraphicMenuItem * temp = Get_Item_Under_Mouse(mouse);
			if (temp != item) {
				if (item != NULL) {
					item->Set_Selected(false);
				}
				item = temp;
				if (temp != NULL) {
					temp->Set_Selected(true);
				}
			}
		}

		UIShell.Tick();

		Engine.Wait_Delay(1);
	}

	if (item != NULL) {
		item->Action(&Engine);
	}

	OwnerDraw::Release_Mouse();

	Theme.Fade_Out();

	if (item != NULL) {
		return(item->Get_ID());
	}

	return(-1);
}


void GraphicMenu::Set_Animation(MSAnim *anim)
{
	MSAnim * old = CurrentAnim;
	if (old != NULL) {
		Engine.Replace_Anim(old, anim);
	} else {
		Engine.Add_Animation(anim);
	}
	CurrentAnim = anim;
}


void GraphicMenu::Set_Theme_Name(const char * name)
{
	ThemeName.Replace(name);
}


void GraphicMenu::Add_Item(GraphicMenuItem * item)
{
	Items.Add(item);
}


GraphicMenuItem * GraphicMenu::Get_Item_Under_Mouse(Point2D const & mouse)
{
	for (GraphicMenuItem * item : Items) {
		if (item->Is_Mouse_Over(mouse)) {
			return(item);
		}
	}
	return(NULL);
}


GraphicMenuItem * GraphicMenu::Get_Item_For_Key(KeyNumType key)
{
	for (GraphicMenuItem * item : Items) {
		if (item->Is_Input_Key(key)) {
			return(item);
		}
	}
	return(NULL);
}
