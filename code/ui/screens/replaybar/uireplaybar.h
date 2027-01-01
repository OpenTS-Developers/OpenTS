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


struct UIReplayBarState
{
	std::string Time;
	std::string Length;
	int Progress = 0;	// 0 to 1000.
	std::string Speed;
	bool CanSlow = true;
	bool CanSpeed = true;
	bool Paused = false;
	bool Over = false;

	// The middle of the bar's bottom edge, in window pixels from the corner of the game's picture.
	int Center = 0;
	int Bottom = 0;

	bool operator==(UIReplayBarState const &) const = default;
};


class UIReplayBarServiceClass
{
	public:
		virtual ~UIReplayBarServiceClass(void) = default;
		virtual void Change_Speed(int steps) = 0;
		virtual void Reset_Speed(void) = 0;
		virtual void Toggle_Pause(void) = 0;
		virtual void Hide(void) = 0;
};


class UIReplayBarPresenterClass : public UIPresenterClass
{
	public:
		explicit UIReplayBarPresenterClass(UIReplayBarServiceClass & service);
		virtual void Execute(UIIntent const & intent) override;
		virtual void Refresh(void) override;

		UIReplayBarState State;

	private:
		UIReplayBarServiceClass & Service;
};


std::unique_ptr<UIViewClass> UI_Replay_Bar_View(UIReplayBarPresenterClass & presenter);

void UI_Replay_Bar_Toggle(void);
void UI_Replay_Bar_Update(void);
void UI_Replay_Bar_Close(void);
bool UI_Replay_Bar_Is_Shown(void);
