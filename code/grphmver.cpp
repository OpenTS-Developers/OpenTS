/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "grphmver.h"

#include "_surface.h"
#include "ini.h"
#include "init.h"
#include "msanim.h"

GraphicMenuItem * GM_Read_Version_Item(const char * name, INIClass const & ini, MSEngine & engine)
{
	int id = ini.Get_Int(name, "ID", -1);
	if (id == -1) {
		return(NULL);
	}
	return(new GraphicMenuVersionText(id, engine));
}


GraphicMenuVersionText::GraphicMenuVersionText(int id, MSEngine & engine) :
	GraphicMenuItem(id)
{
	engine.Add_Animation(new MSVersionTextAnim(true));
}


GraphicMenuVersionText::~GraphicMenuVersionText(void)
{
	//nothing
}


MSVersionTextAnim::MSVersionTextAnim(bool transient) :
	MSAnim(0,0,false),
	Transient(transient),
	Done(false)
{
	Active = true;
}


bool MSVersionTextAnim::Advance(Surface * surface, Rect & rect)
{
	if (!Done) {
		if (Active) {
			Draw_Version_Text(surface);
			Done = true;
		}
	}
	return(Done && !Transient);
}


MSVersionTextAnim::~MSVersionTextAnim(void)
{
	//nothing
}


void MSVersionTextAnim::Redraw(Surface * surface, Rect const * rect)
{
	if (!Done && Active) {
		Draw_Version_Text(surface);
	}
}


void MSVersionTextAnim::Restore(Rect const & rect)
{
	if (Active) {
		Draw_Version_Text(AlternateSurface);
	}
}


Rect MSVersionTextAnim::Get_Rect(void) const
{
	return(Rect(0,0,0,0));
}


bool MSVersionTextAnim::Has_Finished(void) const
{
	return(Done);
}
