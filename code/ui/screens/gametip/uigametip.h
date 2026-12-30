/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "ui/uiscreen.h"

#include <memory>
#include <string>

class UIViewClass;


// All positions are in pixels of the window, from the top left corner of the game picture.
struct UIGameTipPlacement
{
	bool Beside = false;	// Next to the control instead of below the pointer.
	bool Upright = false;	// For tall controls. The tooltip follows the pointer up and down.
	float PointerX = 0.0f;
	float PointerY = 0.0f;
	float Below = 0.0f; // Distance from the pointer.
	float ControlLeft = 0.0f;
	float ControlTop = 0.0f;
	float ControlRight = 0.0f;
	float ControlBottom = 0.0f;
	// The area that the tooltip has to stay in.
	float Left = 0.0f;
	float Top = 0.0f;
	float Right = 0.0f;
	float Bottom = 0.0f;
};


class UIGameTipPresenterClass : public UIPresenterClass
{
	public:
		virtual void Execute(UIIntent const & intent) override;
		virtual void Refresh(void) override;

		std::string Text;
		UIGameTipPlacement Placement;
		bool Wanted = false;
};


std::string UI_Game_Tip_Text(std::string const & text);
void UI_Place_Game_Tip(UIGameTipPlacement const & placement, float width, float height, float & x, float & y);
std::unique_ptr<UIViewClass> UI_Game_Tip_View(UIGameTipPresenterClass & presenter);
