/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2025 Electronic Arts Inc.
 * Copyright 2026 OpenTS contributors
 *
 * Contains material derived from Electronic Arts source code.
 * Modified by OpenTS contributors, 2026.
 * EA's GPLv3 Section 7 additional terms and supplemental warranty
 * disclaimers apply; see LICENSE.md.
 ******************************************************************************/

#include "always.h"

#include "mpscore.h"

#include "_keyboar.h"
#include "_palette.h"
#include "_surface.h"
#include "ccrand.h"
#include "conquer.h"
#include "data.h"
#include "dbgprint.h"
#include "dsurface.h"
#include "globals.h"
#include "houstype.h"
#include "incdec.h"
#include "keyboard.h"
#include "language/language.h"
#include "msanim.h"
#include "msengine.h"
#include "msfont.h"
#include "scheme.h"
#include "session.h"
#include "stats.h"
#include "surface.h"
#include "winstub.h"

#include "color.hh"

#include <algorithm>
#include <cstdio>


class MultiScore : public MSEngine
{
	public:
		MultiScore(void);
		virtual ~MultiScore(void) override;

		virtual void Do_Custom_Draw(Surface * surface) override;
		virtual void Process_Idle(void) override;

		bool Init(void);
		void Deinit(void);

		bool User_Input(void);
		void Tally_Score(void);
		void Process_Scores(void);

		void Print_Headings(void);
		void Print_Player_Names(void);
		void Draw_Losses(void);
		void Draw_Kills(void);
		void Draw_Economy(void);
		void Print_Scores(void);
		void Draw_Bars(int * scores, int numScores, int x, int y, int width);
		Rect Print_Score(Surface * surface, int score, int maximum, int x, int y);

		void Callback(void);
		bool Single_Presentation(HouseClass *house);
		bool Multi_Presentation(void);

	private:
		// The top left corner of the 640x400 score screen.
		int XPos;
		int YPos;
		Surface * ScoreSurface;
		MSFont * Font;
		MPlayerScoreType * Scores[MAX_PLAYERS];

};


static int _cdecl Sort_Scores(const void *p1, const void *p2);


bool Single_Score_Presentation(HouseClass *house)
{
	return(MultiScore().Single_Presentation(house));
}


/// <summary>
/// Shows the score screen until the player closes it.
/// </summary>
void Multi_Score_Presentation(void)
{
	MultiScore().Multi_Presentation();
	Keyboard->Clear();
}


MultiScore::MultiScore(void) :
	MSEngine(),
	XPos(0),
	YPos(0),
	ScoreSurface(NULL),
	Font(NULL)
{

}


MultiScore::~MultiScore(void)
{
	Deinit();
}


bool MultiScore::Single_Presentation(HouseClass * house)
{
	Tally_Score();

	int bestScore = 0;
	int bestIndex = -1;

	for (int i = 0; i < Houses.Count(); i++) {
		if (Houses[i] != NULL && !Houses[i]->Class->IsMultiplayPassive && !Houses[i]->IsObserver) {
			if (bestIndex == -1 || bestScore < Session.Score[i].Score[0]) {
				bestScore = Session.Score[i].Score[0];
				bestIndex = i;
			}
		}
	}

	if (bestIndex != -1 && Houses[bestIndex] == house) {
		return(true);
	}
	return(false);
}


bool MultiScore::Multi_Presentation(void)
{
	if (AlternateSurface == NULL || HiddenSurface == NULL) {
		return(false);
	}

	if (Init() == true) {
		Keyboard->Clear();
		Callback();
		MouseCursor->Release_Mouse();
		MouseCursor->Hide_Mouse();
		Blit_Rect(HiddenSurface, HiddenSurface->Get_Rect());

		Tally_Score();
		Process_Scores();
		Print_Headings();
		Print_Player_Names();
		Draw_Losses();
		Draw_Kills();
		Draw_Economy();
		Print_Scores();

		MouseCursor->Show_Mouse();
		User_Input();
		MouseCursor->Hide_Mouse();

		HiddenSurface->Fill(TBLACK);
		Add_Update_Rect(HiddenSurface->Get_Rect());
		Blit_All(HiddenSurface);

		Deinit();
		Keyboard->Clear();
		MouseCursor->Show_Mouse();
		MouseCursor->Capture_Mouse();
	}
	return(true);
}


bool MultiScore::Init(void)
{
	Deinit();

	ScoreSurface = new DSurface(640, 400);
	if (ScoreSurface == NULL) {
		DebugString("MultiScore: Failed to create surface!\n");
		return(false);
	}

	XPos = ((HiddenSurface->Get_Width() - ScoreSurface->Get_Width()) / 2);
	YPos = ((HiddenSurface->Get_Height() - ScoreSurface->Get_Height()) / 2);

	AlternateSurface->Fill(TBLACK);
	Load_Title_Screen("MPSCORE.PCX", AlternateSurface, &CCPalette);
	HiddenSurface->Fill(TBLACK);
	HiddenSurface->Blit_From(*AlternateSurface, false, true);
	ScoreSurface->Blit_From(ScoreSurface->Get_Rect(), *AlternateSurface, Rect(XPos, YPos, ScoreSurface->Get_Width(), ScoreSurface->Get_Height()), false, true);

	Font = new MSFont(false);
	if (Font == NULL) {
		DebugString("MultiScore: Unable to create font!\n");
		return(false);
	}

	Add_Sound_Effect("Graph", "TEXT1.AUD");

	return(true);
}


void MultiScore::Deinit(void)
{
	if (Font != NULL) {
		delete Font;
		Font = NULL;
	}
	if (ScoreSurface != NULL) {
		delete ScoreSurface;
		ScoreSurface = NULL;
	}
}


void MultiScore::Do_Custom_Draw(Surface * surface)
{

}


bool MultiScore::User_Input(void)
{
	int key = VK_NONE;
	bool running = true;

	char const * text = Fetch_String(TXT_CLICK_CONTINUE);
	int x = 320 - Font->Get_String_Width(text) / 2;

	MSWordAnim * anim = new MSWordAnim(text, XPos + x, YPos + 370, Font);
	Add_Animation(anim);
	Wait_For_Anim(anim);

	Font->Draw_String(ScoreSurface,text, x, 370, 2);
	Font->Draw_String(AlternateSurface,text, XPos + x, YPos + 370, 2);

	Keyboard->Clear();

	while (running == true) {
		Wait_For_Focus();
		if (Keyboard->Check()) {
			key = Keyboard->Get();
		}
		switch (key) {
			case VK_LBUTTON:
			case VK_ESCAPE:
			case VK_SPACE:
				running = false;
				break;
		}
		Wait_Delay(1);
	}

	Keyboard->Clear();
	return(true);
}


/// <summary>
/// The numbers of the score screen, even if it isn't shown. Call this when the game is decided,
/// because a house that isn't defeated gets a bonus. Not for neutral houses and observers.
/// </summary>
ScoreLineType Get_Score_Line(HouseClass const * house)
{
	unsigned most_spent = 0;
	int others_score = 0;
	int others = 0;
	for (int index = 0; index < Houses.Count(); index++) {
		HouseClass const * other = Houses[index];
		if (other != NULL && !other->Class->IsMultiplayPassive && !other->IsObserver) {
			most_spent = std::max(most_spent, other->Stats.CreditsSpent);
			if (other != house) {
				others_score += other->Stats.PointTotal;
				others++;
			}
		}
	}

	ScoreLineType line = {};
	if (!house->IsDefeated) {
		// The winner gets half the average points of the others, at least 100.
		line.Score = std::max(others > 0 ? others_score / others : 0, 200) / 2;
	}
	line.Score += std::max(house->Stats.PointTotal, 0);
	line.Kills = house->Total_Kills();
	line.Losses = house->UnitsLost + house->BuildingsLost;

	float const economy = most_spent > 0 ? (float)house->Stats.CreditsSpent / (float)most_spent : 0.0f;
	line.Economy = (int)(economy * 100.0);
	return(line);
}


/***************************************************************************
 * HouseClass::Tally_Score -- Fills in the score system for this round     *
 *                                                                         *
 * INPUT:                                                                  *
 *      none.                                                              *
 *                                                                         *
 * OUTPUT:                                                                 *
 *      none.                                                              *
 *                                                                         *
 * WARNINGS:                                                               *
 *      none.                                                              *
 *                                                                         *
 * HISTORY:                                                                *
 *   11/29/1995 BRR : Created.                                             *
 *=========================================================================*/
void MultiScore::Tally_Score(void)
{
	HousesType house;
	HouseClass * hptr;
	int score_index;

	Session.NumScores = 0;

	/*
	**	Loop through all houses, tallying up each player's score
	*/
	for (house = HOUSE_FIRST; house < Houses.Count(); house++) {
		hptr = Houses[house];

		/*
		**	Skip this house if it's not human.
		*/
		if (!hptr || hptr->Class->IsMultiplayPassive == true || hptr->IsObserver) {
			continue;
		}

		/*
		**	Just add this player to the end of the array, if there's room
		*/
		if (Session.NumScores >= MAX_MULTI_NAMES) {
			DebugString("MultiScore: No score row left for house %d.\n", (int)house);
			continue;
		}

		score_index = Session.NumScores++;

		/*
		**	Initialize this new score entry
		*/
		Session.Score[score_index].Wins = 0;
		strncpy(Session.Score[score_index].Name, Session.Shown_Name(hptr).c_str(), MPLAYER_NAME_MAX);
		Session.Score[score_index].Name[MPLAYER_NAME_MAX - 1] = '\0';

		/*
		**	Init this player's Kills to 0 (-1 means he didn't play this round;
		**	0 means he played but got no kills).
		*/
		Session.Score[score_index].Lost[0] = 0;
		Session.Score[score_index].Kills[0] = 0;
		Session.Score[score_index].Built[0] = 0;
		Session.Score[score_index].Score[0] = 0;

		/*
		**	Init this player's color to his last-used color index
		*/
		Session.Score[score_index].Scheme = hptr->Scheme;

		/*
		**	If this house was undefeated, it must have been the winner.
		** (If no human houses are undefeated, the computer won.)
		*/
		if (!hptr->IsDefeated) {
			Session.Score[score_index].Wins++;
			Session.Winner = score_index;
		}

		/*
		**	Tally up all kills for this player
		*/
		ScoreLineType const line = Get_Score_Line(hptr);
		Session.Score[score_index].Score[0] = line.Score;
		Session.Score[score_index].Kills[0] = line.Kills;
		Session.Score[score_index].Lost[0] = line.Losses;
		Session.Score[score_index].Built[0] = line.Economy;

		DebugString(
			"%s: %s\n Scheme: %d\n Lost = %d\n Kills = %d\n Economy = %d\n Score = %d\n",
			Session.Score[score_index].Name,
			Session.Score[score_index].Wins > 0 ? "Winner" : "Loser",
			Session.Score[score_index].Scheme,
			Session.Score[score_index].Lost[0],
			Session.Score[score_index].Kills[0],
			Session.Score[score_index].Built[0],
			Session.Score[score_index].Score[0]);
		DebugString(" KillRatio = %f\n", line.Losses > 0 ? (float)line.Kills / (float)line.Losses : 0.0f);
	}
}


void MultiScore::Process_Scores(void)
{
	int i, j;

	memset(Scores, 0, sizeof(Scores));

	for (i = 0; i < Session.NumScores; i++) {
		Scores[i] = &Session.Score[i];
	}

	if (Session.NumScores > 1) {
		qsort(Scores, Session.NumScores, sizeof(MPlayerScoreType *), Sort_Scores);
	}

	int totalPoints = 0;
	int playerCount = 0;

	for (i = 0; i < Houses.Count(); i++) {
		HouseClass *house = Houses[i];
		if (house != NULL && !house->Class->IsMultiplayPassive && !house->IsObserver) {
			totalPoints += house->Stats.PointTotal;
			playerCount++;
		}
	}

	if (playerCount != 0) {
		totalPoints /= playerCount;
	}

	if (totalPoints <= 100) {
		totalPoints = 100;
	}

	// The winners are at the top. If a player below has more points, raise the score above it by a
	// random amount.
	for (i = 0; i < Session.NumScores; i++) {
		for (j = 0; j < Session.NumScores - 1; j++) {
			if (Scores[j]->Score[0] < Scores[j + 1]->Score[0]) {
				Scores[j]->Score[0] = Random_Pick(1, totalPoints) + Scores[j + 1]->Score[0];
			}
		}
	}
}


static int _cdecl Sort_Scores(const void *p1, const void *p2)
{
	MPlayerScoreType * mpscore1 = *(MPlayerScoreType **)p1;
	MPlayerScoreType * mpscore2 = *(MPlayerScoreType **)p2;

	int wins1 = mpscore1->Wins;
	int wins2 = mpscore2->Wins;

	if (wins1 > wins2) return(-1);
	if (wins1 < wins2) return(1);

	int score1 = mpscore1->Score[0];
	int score2 = mpscore2->Score[0];

	if (score1 == score2) return(0);
	return(score1 > score2 ? -1 : 1);
}


// time is in seconds. 99:59:59 is the maximum.
inline void Format_Time(char * buffer, unsigned time)
{
	if (buffer != NULL) {
		if (time / 3600 > 99) {
			time = (100 * 3600) - 1;
		}
		unsigned hours = time / 3600;
		time -= hours * 3600;
		unsigned minutes = time / 60;
		time -= minutes * 60;
		sprintf(buffer, Fetch_String(TXT_TIME_FORMAT_HOURS), hours, minutes, time);
	}
}


void MultiScore::Print_Headings(void)
{
	char buffer[256];
	// Print the number of the game.
	if (Session.Type == GAME_INTERNET) {
		sprintf(buffer, Fetch_String(TXT_GAME), WestwoodOnline_GameID);
	} else {
		sprintf(buffer, Fetch_String(TXT_GAME), Session.GamesPlayed);
	}

	MSPrintAnim *gameAnim = new MSPrintAnim(buffer, XPos + 15, YPos + 15, Font, RECT_NONE, 0, 4, true, false);
	Add_Animation(gameAnim);
	Wait_For_Anim(gameAnim);
	Font->Draw_String(AlternateSurface,buffer, XPos + 15, YPos + 15, 2);

	Rect rect(XPos + 15, YPos + 15, Font->Get_Font_Width() * strlen(buffer), Font->Get_Font_Height());
	HiddenSurface->Blit_From(rect, *AlternateSurface, rect);
	Font->Draw_String(ScoreSurface,buffer, 15, 15, 2);

	// Print the time.
	Format_Time(buffer, Scen->ElapsedTimer / 60);
	int timeXPos = 625 - Font->Get_String_Width(buffer);

	MSPrintAnim *timeAnim = new MSPrintAnim(buffer, timeXPos + XPos, YPos + 15, Font, RECT_NONE, 0, 4, true, false);
	Add_Animation(timeAnim);
	Wait_For_Anim(timeAnim);
	Font->Draw_String(AlternateSurface,buffer, timeXPos + XPos, YPos + 15, 2);

	int w = Font->Get_Font_Width() * strlen(buffer);
	rect.Set(XPos - w + 625, YPos + 15, w, Font->Get_Font_Height());
	HiddenSurface->Blit_From(rect, *AlternateSurface, rect);
	Font->Draw_String(ScoreSurface,buffer, 625, 15, 2);

	// Draw the column with the names.
	rect.Set(XPos + 15, YPos + 40, 100, 315);
	AlternateSurface->Fill_Rect_Trans(rect, RGBClass(Font->Get_Red(), Font->Get_Green(), Font->Get_Blue()), 25);
	HiddenSurface->Blit_From(rect, *AlternateSurface, rect);

	const char *namesLabel = Fetch_String(TXT_NAMES);
	int namesLabelXPos = (100 - Font->Get_String_Width(namesLabel)) / 2;
	Font->Draw_String(ScoreSurface,namesLabel, namesLabelXPos + 15, 45, 2);

	ScoreSurface->Draw_Line(Point2D(20, 45 + Font->Get_Font_Height()), Point2D(110, 45 + Font->Get_Font_Height()), Font->Get_Color());
	HiddenSurface->Draw_Line(Point2D(XPos + 20, YPos + 45 + Font->Get_Font_Height()), Point2D(XPos + 110, YPos + 45 + Font->Get_Font_Height()), Font->Get_Color());
	Blit_Rect(HiddenSurface, rect);

	MSWordAnim *namesAnim = new MSWordAnim(TXT_NAMES, namesLabelXPos + XPos + 15, YPos + 45, Font, RECT_NONE, 0, 4, true, false);
	Add_Animation(namesAnim);
	Wait_For_Anim(namesAnim);
	Wait_Delay(7);
	AlternateSurface->Blit_From(rect, *ScoreSurface, Rect(15, 40, 100, 315));
	HiddenSurface->Blit_From(rect, *AlternateSurface, rect);
	Blit_Rect(HiddenSurface, rect);

	// Draw the column with the losses.
	rect.Set(XPos + 147, YPos + 40, 110, 315);
	AlternateSurface->Fill_Rect_Trans(rect, RGBClass(Font->Get_Red(), Font->Get_Green(), Font->Get_Blue()), 25);
	HiddenSurface->Blit_From(rect, *AlternateSurface, rect);

	const char *lossesLabel = Fetch_String(TXT_LOSSES);
	int lossesLabelXPos = (110 - Font->Get_String_Width(lossesLabel)) / 2;
	Font->Draw_String(ScoreSurface,lossesLabel, lossesLabelXPos + 147, 45, 2);

	ScoreSurface->Draw_Line(Point2D(152, 45 + Font->Get_Font_Height()), Point2D(252, 45 + Font->Get_Font_Height()), Font->Get_Color());
	HiddenSurface->Draw_Line(Point2D(XPos + 152, YPos + 45 + Font->Get_Font_Height()), Point2D(XPos + 252, YPos + 45 + Font->Get_Font_Height()), Font->Get_Color());
	Blit_Rect(HiddenSurface, rect);

	MSWordAnim *lossesAnim = new MSWordAnim(TXT_LOSSES, lossesLabelXPos + XPos + 147, YPos + 45, Font, RECT_NONE, 0, 4, true, false);
	Add_Animation(lossesAnim);
	Wait_For_Anim(lossesAnim);
	Wait_Delay(7);
	AlternateSurface->Blit_From(rect, *ScoreSurface, Rect(147, 40, 110, 315));
	HiddenSurface->Blit_From(rect, *AlternateSurface, rect);
	Blit_Rect(HiddenSurface, rect);

	// Draw the column with the kills.
	rect.Set(XPos + 269, YPos + 40, 110, 315);
	AlternateSurface->Fill_Rect_Trans(rect, RGBClass(Font->Get_Red(), Font->Get_Green(), Font->Get_Blue()), 25);
	HiddenSurface->Blit_From(rect, *AlternateSurface, rect);

	const char *killsLabel = Fetch_String(TXT_KILLS);
	int killsLabelXPos = (110 - Font->Get_String_Width(killsLabel)) / 2;
	Font->Draw_String(ScoreSurface,killsLabel, killsLabelXPos + 269, 45, 2);

	ScoreSurface->Draw_Line(Point2D(274, 45 + Font->Get_Font_Height()), Point2D(374, 45 + Font->Get_Font_Height()), Font->Get_Color());
	HiddenSurface->Draw_Line(Point2D(XPos + 274, YPos + 45 + Font->Get_Font_Height()), Point2D(XPos + 374, YPos + 45 + Font->Get_Font_Height()), Font->Get_Color());
	Blit_Rect(HiddenSurface, rect);

	MSWordAnim *killsAnim = new MSWordAnim(TXT_KILLS, killsLabelXPos + XPos + 269, YPos + 45, Font, RECT_NONE, 0, 4, true, false);
	Add_Animation(killsAnim);
	Wait_For_Anim(killsAnim);
	Wait_Delay(7);
	AlternateSurface->Blit_From(rect, *ScoreSurface, Rect(269, 40, 110, 315));
	HiddenSurface->Blit_From(rect, *AlternateSurface, rect);
	Blit_Rect(HiddenSurface, rect);

	// Draw the column with the economy.
	rect.Set(XPos + 391, YPos + 40, 110, 315);
	AlternateSurface->Fill_Rect_Trans(rect, RGBClass(Font->Get_Red(), Font->Get_Green(), Font->Get_Blue()), 25);
	HiddenSurface->Blit_From(rect, *AlternateSurface, rect);

	const char *economyLabel = Fetch_String(TXT_ECONOMY);
	int economyLabelXPos = (110 - Font->Get_String_Width(economyLabel)) / 2;
	Font->Draw_String(ScoreSurface,economyLabel, economyLabelXPos + 391, 45, 2);

	ScoreSurface->Draw_Line(Point2D(396, 45 + Font->Get_Font_Height()), Point2D(496, 45 + Font->Get_Font_Height()), Font->Get_Color());
	HiddenSurface->Draw_Line(Point2D(XPos + 396, YPos + 45 + Font->Get_Font_Height()), Point2D(XPos + 496, YPos + 45 + Font->Get_Font_Height()), Font->Get_Color());
	Blit_Rect(HiddenSurface, rect);

	MSWordAnim *economyAnim = new MSWordAnim(TXT_ECONOMY, economyLabelXPos + XPos + 391, YPos + 45, Font, RECT_NONE, 0, 4, true, false);
	Add_Animation(economyAnim);
	Wait_For_Anim(economyAnim);
	Wait_Delay(7);
	AlternateSurface->Blit_From(rect, *ScoreSurface, Rect(391, 40, 110, 315));
	HiddenSurface->Blit_From(rect, *AlternateSurface, rect);
	Blit_Rect(HiddenSurface, rect);

	// Draw the column with the scores.
	rect.Set(XPos + 530, YPos + 40, 90, 315);
	AlternateSurface->Fill_Rect_Trans(rect, RGBClass(Font->Get_Red(), Font->Get_Green(), Font->Get_Blue()), 25);
	HiddenSurface->Blit_From(rect, *AlternateSurface, rect);

	const char *scoresLabel = Fetch_String(TXT_SCORE);
	int scoresLabelXPos = (90 - Font->Get_String_Width(scoresLabel)) / 2;
	Font->Draw_String(ScoreSurface,scoresLabel, scoresLabelXPos + 530, 45, 2);

	ScoreSurface->Draw_Line(Point2D(535, 45 + Font->Get_Font_Height()), Point2D(615, 45 + Font->Get_Font_Height()), Font->Get_Color());
	HiddenSurface->Draw_Line(Point2D(XPos + 535, YPos + 45 + Font->Get_Font_Height()), Point2D(XPos + 615, YPos + 45 + Font->Get_Font_Height()), Font->Get_Color());
	Blit_Rect(HiddenSurface, rect);

	MSWordAnim *scoresAnim = new MSWordAnim(TXT_SCORE, scoresLabelXPos + XPos + 530, YPos + 45, Font, RECT_NONE, 0, 4, true, false);
	Add_Animation(scoresAnim);
	Wait_For_Anim(scoresAnim);
	Wait_Delay(7);
	AlternateSurface->Blit_From(rect, *ScoreSurface, Rect(530, 40, 90, 315));
	HiddenSurface->Blit_From(rect, *AlternateSurface, rect);
	Blit_Rect(HiddenSurface, rect);
	Wait_Delay(30);
}


void MultiScore::Print_Player_Names(void)
{
	int yPos = 80;

	for (int i = 0; i < Session.NumScores; i++) {

		RGBClass color = ColorSchemes[Scores[i]->Scheme]->HSV;
		Rect rect(XPos + 15, YPos + yPos - 5, -605, 30);
		AlternateSurface->Fill_Rect_Trans(rect, color, 25);
		HiddenSurface->Blit_From(rect, *AlternateSurface, rect);
		Blit_Rect(HiddenSurface, rect);

		Font->Draw_String(ScoreSurface,Scores[i]->Name, 20, yPos, 2);
		MSWordAnim * anim = new MSWordAnim(Scores[i]->Name, XPos + 20, YPos + yPos, Font);
		Add_Animation(anim);
		Wait_For_Anim(anim);

		Wait_Delay(7);

		Rect r = rect;
		r.X -= XPos;
		r.Y -= YPos;

		AlternateSurface->Blit_From(rect, *ScoreSurface, r);
		HiddenSurface->Blit_From(rect, *AlternateSurface, rect);
		Blit_Rect(HiddenSurface, rect);

		yPos += 35;
	}

	Wait_Delay(30);
}


void MultiScore::Draw_Losses(void)
{
	int scores[MAX_PLAYERS];

	for (int i = 0; i < Session.NumScores; i++) {
		scores[i] = Scores[i]->Lost[0];
	}

	Draw_Bars(scores, Session.NumScores, XPos + 152, YPos + 80, 100);
	Wait_Delay(45);
}


void MultiScore::Draw_Kills(void)
{
	int scores[MAX_PLAYERS];

	for (int i = 0; i < Session.NumScores; i++) {
		scores[i] = Scores[i]->Kills[0];
	}

	Draw_Bars(scores, Session.NumScores, XPos + 274, YPos + 80, 100);
	Wait_Delay(45);
}


void MultiScore::Draw_Economy(void)
{
	int scores[MAX_PLAYERS];

	for (int i = 0; i < Session.NumScores; i++) {
		scores[i] = Scores[i]->Built[0];
	}

	Draw_Bars(scores, Session.NumScores, XPos + 396, YPos + 80, 100);
	Wait_Delay(45);
}


void MultiScore::Print_Scores(void)
{
	int i;
	int maxScore = 1;

	for (i = 0; i < Session.NumScores; i++) {
		if (maxScore <= Scores[i]->Score[0]) {
			maxScore = Scores[i]->Score[0];
		}
	}

	Rect updateRects[MAX_PLAYERS];

	if (maxScore > 0) {
		for (int percentage = 1; percentage <= 100; percentage++) {
			int yPos = YPos + 80;

			for (i = 0; i < Session.NumScores; i++) {

				int score = Scores[i]->Score[0];

				if (updateRects[i].Is_Valid()) {
					HiddenSurface->Blit_From(updateRects[i], *AlternateSurface, updateRects[i]);
					Add_Update_Rect(updateRects[i]);
				}

				int xPos = XPos + 575;

				int currentScore = (percentage * score) / 100;
				updateRects[i] = Print_Score(HiddenSurface, currentScore, score, xPos, yPos);
				Add_Update_Rect(updateRects[i]);

				yPos += 35;
			}

			Play_Sound_Effect("Graph", 100);
			Wait_Delay(1);
		}
	}

	int yPos = YPos + 80;
	for (i = 0; i < Session.NumScores; i++) {
		int score = Scores[i]->Score[0];
		Print_Score(AlternateSurface, 100, score, XPos + 575, yPos);
		Print_Score(ScoreSurface, 100, score, 575, yPos - YPos);
		yPos += 35;
	}
}


static inline unsigned RGB_To_Pixel(RGBClass &rgb)
{
	return (unsigned((rgb.Get_Blue() >> DSurface::BlueLeft) << DSurface::BlueRight)
		  | unsigned((rgb.Get_Red() >> DSurface::RedLeft) << DSurface::RedRight)
		  | unsigned((rgb.Get_Green() >> DSurface::GreenLeft) << DSurface::GreenRight));
}


// width is the length of the longest bar.
void MultiScore::Draw_Bars(int * scores, int numScores, int x, int y, int width)
{
	int i;

	int maxScore = 1;

	for (i = 0; i < numScores; i++) {
		if (scores[i] > maxScore) {
			maxScore = scores[i];
		}
	}

	int adjustedScores[MAX_PLAYERS];

	for (i = 0; i < numScores; i++) {
		adjustedScores[i] = width * scores[i] / maxScore;
	}

	// If all values are low, use 5 pixels for each.
	if (maxScore < 20) {
		for (i = 0; i < numScores; i++) {
			adjustedScores[i] = scores[i] * 5;
		}
	}

	int maxWidth = 1;
	for (i = 0; i < numScores; i++) {
		if (adjustedScores[i] > maxWidth) {
			maxWidth = adjustedScores[i];
		}
	}

	// Draw the frames, and the finished bars on ScoreSurface.
	int yPos = y - YPos;
	for (i = 0; i < numScores; i++) {
		RGBClass color = ColorSchemes[Scores[i]->Scheme]->HSV;

		Rect barRect(x - XPos, yPos, adjustedScores[i], 20);
		ScoreSurface->Fill_Rect_Trans(barRect, color, 50);

		int colorInt = RGB_To_Pixel(color);

		barRect.Set(x - XPos, yPos, width, 20);
		ScoreSurface->Draw_Rect(barRect, colorInt);

		barRect.Set(x, yPos + YPos, width, 20);
		AlternateSurface->Draw_Rect(barRect, colorInt);
		HiddenSurface->Draw_Rect(barRect, colorInt);

		Add_Update_Rect(barRect);

		yPos += 35;
	}

	Rect updateRects[MAX_PLAYERS];

	Rect dr;
	Rect sr;

	// Let the bars grow by 2 pixels at a time. percentage is a length in pixels.
	for (int percentage = 1; percentage <= maxWidth; percentage += 2) {
		yPos = y;
		for (i = 0; i < numScores; i++) {

			if (updateRects[i].Is_Valid()) {
				HiddenSurface->Blit_From(updateRects[i], *AlternateSurface, updateRects[i]);
				Add_Update_Rect(dr);
			}

			if (percentage <= adjustedScores[i]) {
				dr.Set(x, yPos, percentage, 20);
				sr.Set(x - XPos, yPos - YPos, percentage, 20);
				HiddenSurface->Blit_From(dr, *ScoreSurface, sr);
				AlternateSurface->Blit_From(dr, *ScoreSurface, sr);
				Add_Update_Rect(dr);
				updateRects[i] = Print_Score(HiddenSurface, scores[i] * percentage / maxWidth, scores[i], x + width / 2, yPos);
				Add_Update_Rect(updateRects[i]);
			} else {
				updateRects[i] = Print_Score(HiddenSurface, scores[i], scores[i], x + width / 2, yPos);
				Add_Update_Rect(updateRects[i]);
				updateRects[i].Set(0, 0, 0, 0);
			}

			yPos += 35;
		}

		Play_Sound_Effect("Graph", 100);
		Wait_Delay(1);
	}

	// The longest bar may still be a pixel short, so erase its value before the final one is drawn.
	for (i = 0; i < numScores; i++) {
		if (updateRects[i].Is_Valid()) {
			HiddenSurface->Blit_From(updateRects[i], *AlternateSurface, updateRects[i]);
			Add_Update_Rect(updateRects[i]);
		}
	}

	// Draw the final bars and values.
	int srcYPos = y - YPos;
	for (i = 0; i < numScores; i++) {
		dr.Set(x, y, adjustedScores[i], 20);
		sr.Set(x - XPos, srcYPos, adjustedScores[i], 20);
		AlternateSurface->Blit_From(dr, *ScoreSurface, sr);

		Print_Score(AlternateSurface, scores[i], scores[i], x + width / 2, y);
		Print_Score(ScoreSurface, scores[i], scores[i], x + width / 2 - XPos, srcYPos);
		Add_Update_Rect(Print_Score(HiddenSurface, scores[i], scores[i], x + width / 2, y));

		y += 35;
		srcYPos += 35;
	}
}


Rect MultiScore::Print_Score(Surface * surface, int score, int maximum, int x, int y)
{
	char buffer[32];

	sprintf(buffer, "%d", score > maximum ? maximum : score);

	int stringWidth = Font->Get_String_Width(buffer);
	Font->Draw_String(surface,buffer, x - stringWidth / 2, y, 2);

	int totalStringWidth = Font->Get_Font_Width() * strlen(buffer);
	return(Rect(x - totalStringWidth / 2, y, totalStringWidth, Font->Get_Font_Height()));
}


void MultiScore::Process_Idle(void)
{
	Callback();
}


void MultiScore::Callback(void)
{
	Call_Back();
}
