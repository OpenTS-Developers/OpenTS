/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

class HouseClass;

struct ScoreLineType {
	int Score;
	int Kills;
	int Losses;
	int Economy;	// Money spent, in percent of the player who spent the most.
};

ScoreLineType Get_Score_Line(HouseClass const * house);
bool Single_Score_Presentation(HouseClass * house);
void Multi_Score_Presentation(void);
