/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "_ui.h"
#include "ui/screens/reconnect/uireconnect.h"
#include "ui/uishell.h"
#include "ui/uiview.h"


UIReconnectBoxClass::UIReconnectBoxClass(void) = default;


UIReconnectBoxClass::~UIReconnectBoxClass(void)
{
	Hide();
}


bool UIReconnectBoxClass::Show(UIReconnectState const & state)
{
	Hide();

	Presenter = std::make_unique<UIReconnectPresenterClass>();
	Presenter->State = state;
	View = UI_Reconnect_View(*Presenter);

	if (!UIShell.Show_Modeless(*View)) {
		View.reset();
		Presenter.reset();
		return(false);
	}

	return(true);
}


/// <summary>
/// Clicks are only processed here, so call this before Cancelled and Take_Kick_Vote.
/// </summary>
void UIReconnectBoxClass::Update(UIReconnectState const & state)
{
	if (View == nullptr) {
		return;
	}

	Presenter->Drain();
	Presenter->State = state;
	View->Sync();
	UIShell.Refresh();
}


void UIReconnectBoxClass::Hide(void)
{
	if (View != nullptr) {
		UIShell.Hide_Modeless(*View);
		View.reset();
	}
	Presenter.reset();
}


bool UIReconnectBoxClass::Is_Shown(void) const
{
	return(View != nullptr);
}


bool UIReconnectBoxClass::Cancelled(void) const
{
	return(Presenter != nullptr && Presenter->Cancelled);
}


/// <summary>
/// Returns the row of the player, or -1 if no player was clicked since the last call.
/// </summary>
int UIReconnectBoxClass::Take_Kick_Vote(void)
{
	return((Presenter != nullptr) ? Presenter->Take_Kick_Vote() : -1);
}
