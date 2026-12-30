/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "grphmimg.h"

#include "_surface.h"
#include "ccfile.h"
#include "ini.h"
#include "msanim.h"
#include "mschoice.h"


GraphicMenuItem * GM_Read_Image_Item(const char * name, INIClass const & ini, MSEngine & engine, Point2D & image_size)
{
	int id = ini.Get_Int(name, "ID", -1);
	if (id == -1) {
		return(NULL);
	}

	Point2D origin(0,0);
	origin = ini.Get_Point(name, "Origin", origin);
	origin += image_size;

	Rect active_rect(0,0,0,0);
	active_rect = ini.Get_Rect(name, "ActiveRect", active_rect);
	active_rect += image_size;

	char image[256];
	char highlighted[256];
	char disabled[256];
	char highlight_sound[256];
	char select_vq[256];

	highlighted[0] = '\0';
	image[0] = '\0';

	ini.Get_String(name, "Image", "", image, sizeof(image));
	ini.Get_String(name, "Highlighted", "", highlighted, sizeof(highlighted));
	ini.Get_String(name, "Disabled", "", disabled, sizeof(disabled));
	ini.Get_String(name, "HighlightSound", "", highlight_sound, sizeof(highlight_sound));
	ini.Get_String(name, "SelectVQ", "", select_vq, sizeof(select_vq));

	return(new GraphicMenuImageItem(id, engine, origin, active_rect, image, highlighted, disabled, highlight_sound, select_vq));
}


GraphicMenuImageItem::GraphicMenuImageItem(int id, MSEngine & engine, Point2D const & origin, Rect const & rect, const char * image, const char * highlight_image, const char * disabled_image, char * highlight_sound, const char * select_vq) :
	GraphicMenuItem(id),
	Engine(&engine),
	ActiveRect(rect)
{
	Image = NULL;
	HighlightImage = NULL;
	DisabledImage = NULL;
	HighlightSound = NULL;

	MSSfxEntry * snd = NULL;
	if (strlen(highlight_sound)) {
		snd = new MSSfxEntry("HighlightSound", highlight_sound);
	} else {
		snd = NULL;
	}
	HighlightSound = snd;

	strncpy(SelectVQ, select_vq != NULL ? select_vq : "", sizeof(SelectVQ));

	if (strlen(highlight_image)) {
		HighlightImage = new MSPCXAnim(highlight_image, engine.Get_Anims(), origin, true);
		if (HighlightImage != NULL) {
			HighlightImage->Set_Active(false);
			engine.Add_Animation(HighlightImage);
		}
	}

	if (strlen(image)) {
		Image = new MSPCXAnim(image, engine.Get_Anims(), origin, true);
		if (Image != NULL) {
			engine.Add_Animation(Image);
		}
	}

	if (strlen(disabled_image)) {
		DisabledImage = new MSPCXAnim(disabled_image, engine.Get_Anims(), origin, true);
		if (DisabledImage != NULL) {
			DisabledImage->Set_Active(false);
			engine.Add_Animation(DisabledImage);
		}
	}
}


GraphicMenuImageItem::~GraphicMenuImageItem(void)
{
	delete(HighlightSound);
}


bool GraphicMenuImageItem::Is_Mouse_Over(Point2D const & mouse)
{
	return(Enabled && ActiveRect.Is_Point_Within(mouse));
}


void GraphicMenuImageItem::On_Selected_Change(bool selected)
{
	if (Image != NULL) {
		Image->Set_Active(!selected && (Enabled || DisabledImage == NULL));
	}
	if (HighlightImage != NULL) {
		HighlightImage->Set_Active(Enabled && selected);
	}
	if (DisabledImage != NULL) {
		DisabledImage->Set_Active(Enabled == false);
	}
	Engine->Restore_Anims(ActiveRect);
	Engine->Restore_And_Advance();
	if (selected) {
		if (HighlightSound != NULL) {
			HighlightSound->Play();
		}
	}
}


void GraphicMenuImageItem::On_Enabled_Change(bool active)
{
	if (Image != NULL) {
		Image->Set_Active(!Selected && (active || DisabledImage == NULL));
	}
	if (HighlightImage != NULL) {
		HighlightImage->Set_Active(active && Selected);
	}
	if (DisabledImage != NULL) {
		DisabledImage->Set_Active(active == false);
	}
	Engine->Restore_Anims(ActiveRect);
	Engine->Restore_And_Advance();
}


void GraphicMenuImageItem::Action(MSEngine * engine)
{
	GraphicMenuItem::Action(engine);
	if (CCFileClass(SelectVQ).Is_Available()) {
		MSAnim * anim = new MSVQAnim(SelectVQ, AlternateSurface, engine->Get_Anims(), true);
		if (anim != NULL) {
			engine->Wait_For_Anim(anim);
		}
	}
}
