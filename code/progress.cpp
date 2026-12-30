/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "progress.h"

#include "_convert.h"
#include "_mixfile.h"
#include "_surface.h"
#include "convert.h"
#include "data.h"
#include "dialog.h"
#include "draw.h"
#include "gscreen.h"
#include "init.h"
#include "language/language.h"
#include "lightcon.h"
#include "mixfile.h"
#include "scheme.h"
#include "session.h"
#include "shapeset.h"
#include "surface.h"
#include "voc.h"

#include <algorithm>


ProgressScreenClass Progress;

static struct {
	int Progress;
	int Text;
} _progress_messages[] = {
	{ 0,	TXT_LOADING_GAME1A },
	{ 12,	TXT_LOADING_GAME1B },
	{ 20,	TXT_LOADING_GAME1C },
	{ 30,	TXT_LOADING_GAME1D },
	{ 50,	TXT_LOADING_GAME1E },
	{ 70,	TXT_LOADING_GAME1F },
	{ 80,	TXT_LOADING_GAME1G },
	{ 100,	TXT_LOADING_GAME1H }
};


ProgressScreenClass::ProgressScreenClass(void)
{
	MainProgress = 0;
	String = NULL;
	Shape = NULL;
	Background = NULL;
	IsActive = false;
	Percentage = -1;
	Reached = -1;
	Printed = -1;
	for (int i = 0; i < MAX_PLAYERS; i++) {
		PlayerProgress[i] = 0;
	}
}


ProgressScreenClass::~ProgressScreenClass(void)
{
}


/// <summary>
/// Shows the loading screen, or a small window with usedialog. Close the window with End_Dialog.
/// </summary>
/// <param name="progress">The value that means 100%.</param>
/// <param name="count">The number of players. Each has a bar.</param>
void ProgressScreenClass::Initialize(double progress, int count, bool usedialog)
{
	MainProgress = progress;
	PlayerCount = std::max(count, 1);

	for (int i = 0; i < PlayerCount; i++) {
		PlayerProgress[i] = 0;
	}
	IsActive = true;

	if (usedialog) {
		if (!Box.Is_Shown()) {
			Begin_Dialog();
		}
	} else {
		HiddenSurface->Fill(0);
	}
	Percentage = -1;
	Reached = -1;
	Printed = -1;
}


void ProgressScreenClass::End(void)
{
	IsActive = false;
	MainProgress = 0.0;
}


/// <summary>
/// Call Initialize first.
/// </summary>
/// <param name="pt">The center of the first bar. (-1,-1) is the center of the screen.</param>
void ProgressScreenClass::Set_Graphic_Data(const char * progbar, const char * background, const char * string, Point2D pt)
{
	Rect rect;

	String = string;
	if (background != NULL) {
		Background = background;
		Load_Title_Page(Background, false);
	}

	ColorScheme * scheme = Fetch_Scheme_By_Name("Yellow");

	if (pt.X == -1 && pt.Y == -1) {
		Pos = Point2D(HiddenSurface->Get_Width() / 2, HiddenSurface->Get_Height() / 2);
	} else {
		Pos.X = pt.X;
		Pos.Y = pt.Y;
	}

	if (progbar != NULL) {
		Shape = (ShapeSet *)MFCD::Retrieve(progbar);
		if (Shape != NULL) {
			for (int i = 0; i < PlayerCount; i++) {
				rect = Shape->Get_Rect(0);

				rect.X = (Pos.X - rect.Width / 2) - 1;
				if (PlayerCount == 1) {
					rect.Y = (Pos.Y - rect.Height / 2) - 1;
				} else {
					rect.Y = (Pos.Y - rect.Height / 2) + (i * 10) - 1;
				}
				rect.Width = rect.Width + 2;
				rect.Height = rect.Height + 2;
				if (PlayerCount != 1) {
					pt.X = rect.X - 80;
					pt.Y = rect.Y;
					Fancy_Text_Print(Session.Shown_Seat_Name(Session.Players[i]).c_str(), *HiddenSurface, HiddenSurface->Get_Rect(), pt, Fetch_Scheme_By_Name("Green"), 0, TextPrintType(TPF_EFNT|TPF_NOSHADOW));
				}
			}
		}
	}

	if (String != NULL) {
		int ycenter = 0;
		if (Shape != NULL) {
			ycenter = Shape->Get_Height() / 2;
		}
		if (PlayerCount == 1 || Shape == NULL) {
			pt = Point2D(HiddenSurface->Get_Width() / 2, (HiddenSurface->Get_Height() / 2) - ycenter - 20);
		} else {
			rect = Shape->Get_Rect(0);
			// Below the bars of 8 players.
			pt = Point2D((Pos.X - rect.Width / 2) - 1, Pos.Y - (rect.Height / 2)) + Point2D(-80, 89);
		}
		Fancy_Text_Print(String, *HiddenSurface, HiddenSurface->Get_Rect(), pt, scheme, TBLACK, TextPrintType(TPF_FULLSHADOW|TPF_6PT_GRAD));
	}
	Update_Visible_Surface();
}


double ProgressScreenClass::Get_Current_Progress(void) const
{
	double total = 0;

	for (int i = 0; i < PlayerCount; i++) {
		total += PlayerProgress[i];
	}

	return(total / PlayerCount / MainProgress);
}


void ProgressScreenClass::Advance_Milestone(int index, Point2D pt)
{
	if (Box.Is_Shown() || PlayerCount != 1 || Shape == NULL || pt != Point2D(-1,-1)) {
		return;
	}

	if (PlayerProgress[index] > MainProgress) {
		PlayerProgress[index] = MainProgress;
	}

	int progress = (int)PlayerProgress[index];
	if (progress <= Percentage) {
		return;
	}

	for (int j = 0; j < ARRAY_SIZE(_progress_messages); j++) {
		if (_progress_messages[j].Progress <= progress && _progress_messages[j].Progress > Percentage) {
			Sound_Effect(VocClass::From_Name("Notify"), 0.4f);
			Percentage = _progress_messages[j].Progress;
			Reached = j;
			break;
		}
	}
}


void ProgressScreenClass::Display_Progress(Point2D xpt)
{
	if (Box.Is_Shown()) {
		return;
	}

	if (IsActive) {
		Point2D pt = xpt;

		Surface * surface = HiddenSurface;

		ConvertClass * drawer = NormalDrawer;
		for (int i = 0; i < PlayerCount; i++) {
			if (PlayerProgress[i] > MainProgress) {
				PlayerProgress[i] = MainProgress;
			}
			if (Shape != NULL) {
				if (pt == Point2D(-1,-1)) {
					// With one player, only the messages are shown, not the bar.
					if (PlayerCount == 1) {
						while (Printed < Reached) {
							Printed++;
							Fancy_Text_Print(Fetch_String(_progress_messages[Printed].Text), *HiddenSurface, HiddenSurface->Get_Rect(), Pos + Point2D(0, 10 * Printed), Fetch_Scheme_By_Name("Green"), 0, TextPrintType(TPF_NOSHADOW|TPF_EFNT));
							Update_Visible_Surface();
						}
						return;
					} else {
						pt = Point2D(Pos.X, Pos.Y + (10 * i));
						drawer = ColorSchemes[Session.Color_Index_To_Scheme(Session.Players[i]->Player.Color)]->Converter;
					}
				}

				Rect rect = Shape->Get_Rect(0);
				pt.X += rect.Width / -2;
				pt.Y += rect.Height / -2;
				rect.Width = rect.Width * Get_Current_Progress(i);
				rect.X = pt.X;
				rect.Y = pt.Y;
				Draw_Shape(
					*surface,
					*drawer,
					Shape,
					0,
					Point2D(0,0),
					rect,
					SHAPE_WIN_REL
				);
			}
			pt = Point2D(-1,-1);
		}

		if (surface == HiddenSurface) {
			Update_Visible_Surface();
		}
	}
}


int ProgressScreenClass::Get_Bar_Width(void) const
{
	return(Shape->Get_Rect(0).Width);
}


void ProgressScreenClass::Set_Progress_Percent(int index, double value, Point2D pt)
{
	double prog1 = PlayerProgress[index];
	PlayerProgress[index] = (MainProgress / 100.0) * value;

	if (PlayerProgress[index] != prog1) {
		Advance_Milestone(index, pt);
		if (Box.Is_Shown()) {
			Box.Set_Fraction(Get_Current_Progress(index));
		} else {
			Display_Progress(pt);
		}
	}
}


void ProgressScreenClass::Add_Progress_Percent(int index, double value, Point2D pt)
{
	double prog1 = PlayerProgress[index];
	PlayerProgress[index] += (MainProgress / 100.0) * value;

	if (PlayerProgress[index] != prog1) {
		Advance_Milestone(index, pt);
		if (Box.Is_Shown()) {
			Box.Set_Fraction(Get_Current_Progress(index));
		} else {
			Display_Progress(pt);
		}
	}
}


void ProgressScreenClass::Begin_Dialog(void)
{
	if (Box.Show("Working - Please Wait", true)) {
		Box.Set_Fraction(0.0);
	}
}


void ProgressScreenClass::End_Dialog(void)
{
	Box.Hide();
}
