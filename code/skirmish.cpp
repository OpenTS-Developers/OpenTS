/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "skirmish.h"

#include "_xmouse.h"
#include "houstype.h"
#include "init.h"
#include "netshare.h"
#include "newmenu.h"
#include "session.h"
#include "ui/screens/skirmish/uiskirmish.h"


bool Skirmish_Mode_Dialog(void)
{
	Prepare_Side_Roster();

	Hide_Mouse();
	Draw_Menu_Background();
	Show_Mouse();

	bool started = UI_Skirmish_Dialog();

	if (MultiplayerMapPreview != NULL) {
		delete MultiplayerMapPreview;
		MultiplayerMapPreview = NULL;
	}

	Session.Write_MultiPlayer_Settings();

	if (!started) {
		Hide_Mouse();
		Draw_Menu_Background();
		Show_Mouse();
	}

	return(started);
}
