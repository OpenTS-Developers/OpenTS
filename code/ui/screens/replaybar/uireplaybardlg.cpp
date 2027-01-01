/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "_rect.h"
#include "_ui.h"
#include "replay/replayplayback.h"
#include "session.h"
#include "ui/screens/replaybar/uireplaybar.h"
#include "ui/uishell.h"
#include "ui/uiview.h"
#include "video.h"
#include "vidscale.h"

#include <cstdint>
#include <format>
#include <memory>
#include <string>
#include <utility>


namespace
{
// In game pixels. The mouse still has to reach the bottom edge of the screen to scroll the map.
constexpr int UI_REPLAY_BAR_MARGIN = 8;

bool IsHidden = false;	// The player has hidden the bar.


class UIReplayBarEngineServiceClass : public UIReplayBarServiceClass
{
	public:
		virtual void Change_Speed(int steps) override { ReplayPlayback.Change_Speed(steps); }
		virtual void Reset_Speed(void) override { ReplayPlayback.Reset_Speed(); }
		virtual void Toggle_Pause(void) override { ReplayPlayback.Toggle_Pause(); }
		virtual void Hide(void) override { IsHidden = true; }
};


UIReplayBarEngineServiceClass Service;
std::unique_ptr<UIReplayBarPresenterClass> Presenter;
std::unique_ptr<UIViewClass> View;


std::string Time_Text(std::uint64_t microseconds)
{
	std::uint64_t const seconds = microseconds / 1000000;
	if (seconds >= 3600) {
		return(std::format("{}:{:02}:{:02}", seconds / 3600, (seconds / 60) % 60, seconds % 60));
	}
	return(std::format("{}:{:02}", seconds / 60, seconds % 60));
}


char const * Speed_Text(Replay::SpeedType speed)
{
	switch (speed) {
		case Replay::SpeedType::HALF:		return("0.5\u00D7");
		case Replay::SpeedType::NORMAL:		return("1\u00D7");
		case Replay::SpeedType::DOUBLE:		return("2\u00D7");
		case Replay::SpeedType::QUADRUPLE:	return("4\u00D7");
		case Replay::SpeedType::OCTUPLE:	return("8\u00D7");
		case Replay::SpeedType::UNLIMITED:	return("Max");
	}
	return("");
}


UIReplayBarState Build_State(void)
{
	std::uint64_t const time = ReplayPlayback.Get_Time();
	std::uint64_t const length = ReplayPlayback.Get_Length();
	Replay::SpeedType const speed = ReplayPlayback.Get_Speed();

	UIReplayBarState state;
	state.Time = Time_Text(time);
	state.Length = Time_Text(length);
	state.Progress = length > 0 ? int(time * 1000 / length) : 0;
	state.Speed = Speed_Text(speed);
	state.CanSlow = speed != Replay::SpeedType::HALF;
	state.CanSpeed = speed != Replay::SpeedType::UNLIMITED;
	state.Over = ReplayPlayback.Is_Over();
	state.Paused = ReplayPlayback.Is_Paused() && !state.Over;

	Point2D bottom(TacticalRect.X + TacticalRect.Width / 2, TacticalRect.Y + TacticalRect.Height - UI_REPLAY_BAR_MARGIN);
	Game_Point_To_Window(bottom);
	VideoScaleInfo const & scale = Video_Get_Scale_Info();
	state.Center = bottom.X - scale.DestX;
	state.Bottom = bottom.Y - scale.DestY;
	return(state);
}


void Close_View(void)
{
	if (View != nullptr) {
		UIShell.Hide_Modeless(*View);
		View.reset();
	}
	Presenter.reset();
}

}


void UI_Replay_Bar_Toggle(void)
{
	IsHidden = !IsHidden;
}


/// <summary>
/// Call this regularly during a game. It opens the bar in a replay and closes it if it is hidden.
/// </summary>
void UI_Replay_Bar_Update(void)
{
	if (View != nullptr) {
		Presenter->Drain();
	}

	if (IsHidden || !Session.Is_Replay()) {
		Close_View();
		return;
	}

	UIReplayBarState state = Build_State();
	if (View == nullptr) {
		Presenter = std::make_unique<UIReplayBarPresenterClass>(Service);
		Presenter->State = std::move(state);
		View = UI_Replay_Bar_View(*Presenter);
		if (!UIShell.Show_Modeless(*View)) {
			Close_View();
			IsHidden = true;
		}
	} else if (state != Presenter->State) {
		Presenter->State = std::move(state);
		View->Sync();
	}
}


/// <summary>
/// Call this when a replay is left. The next replay starts with the bar shown.
/// </summary>
void UI_Replay_Bar_Close(void)
{
	Close_View();
	IsHidden = false;
}


bool UI_Replay_Bar_Is_Shown(void)
{
	return(!IsHidden);
}
