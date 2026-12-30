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

#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class UIViewClass;


class UIRestateServiceClass
{
	public:
		virtual ~UIRestateServiceClass(void) = default;
		virtual void Bleep(void) = 0;
};


class UIRestatePresenterClass : public UIPresenterClass
{
	public:
		enum {
			START_DELAY = 144,	// Before the first step of a page, in milliseconds.
			STEP_DELAY = 64,	// Between two steps, in milliseconds.
		};

		UIRestatePresenterClass(UIRestateServiceClass & service, UIClockClass & clock, std::string text, bool video);
		void Lay_Out(std::function<int(std::string const &)> const & width, int line_width, int page_lines);
		virtual void Execute(UIIntent const & intent) override;
		virtual void Refresh(void) override;
		std::vector<std::string> const & Lines(void) const;
		int Frame_Of(int line) const;

		std::vector<std::vector<std::string>> Pages;
		int Page = 0;
		int Generation = 0; // Goes up whenever there are new lines to show.
		bool LaidOut = false;
		bool Typing = false;
		bool More = false;
		bool Done = false;
		bool Video;
		bool ChoseVideo = false;

	private:
		void Start_Page(int page);
		void Step(void);
		void Finish_Page(void);

		UIRestateServiceClass & Service;
		UIClockClass & Clock;
		std::string Text;
		int Steps = 0;			// Three for each line and one at the end of the page.
		std::optional<int> Due;	// The time of the next step. Empty at the start of a page.
};


std::unique_ptr<UIViewClass> UI_Restate_View(UIRestatePresenterClass & presenter);

bool UI_Restate_Mission(char const * text, bool video);
