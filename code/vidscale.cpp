/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "vidscale.h"

#include "video.h"

#include <cmath>


/// <summary>
/// Returns true even if the picture is only moved by black borders.
/// </summary>
bool Video_Scaling_Active(void)
{
	VideoScaleInfo const & scale = Video_Get_Scale_Info();

	return(scale.DestX != 0 || scale.DestY != 0 || scale.DestWidth != scale.GameWidth || scale.DestHeight != scale.GameHeight);
}


/// <summary>
/// The result can be outside the picture. Call Clamp_To_Game if you can't use that.
/// </summary>
void Window_Point_To_Game(Point2D & point)
{
	VideoScaleInfo const & scale = Video_Get_Scale_Info();

	if (scale.DestWidth > 0 && scale.DestHeight > 0) {
		point.X = (int)floor((point.X - scale.DestX) * (double)scale.GameWidth / (double)scale.DestWidth);
		point.Y = (int)floor((point.Y - scale.DestY) * (double)scale.GameHeight / (double)scale.DestHeight);
	}
}


void Game_Point_To_Window(Point2D & point)
{
	VideoScaleInfo const & scale = Video_Get_Scale_Info();

	if (scale.GameWidth > 0 && scale.GameHeight > 0) {
		point.X = scale.DestX + (int)floor(point.X * (double)scale.DestWidth / (double)scale.GameWidth);
		point.Y = scale.DestY + (int)floor(point.Y * (double)scale.DestHeight / (double)scale.GameHeight);
	}
}


void Clamp_To_Game(Point2D & point)
{
	VideoScaleInfo const & scale = Video_Get_Scale_Info();

	if (point.X < 0) point.X = 0;
	if (point.Y < 0) point.Y = 0;
	if (scale.GameWidth > 0 && point.X >= scale.GameWidth) point.X = scale.GameWidth - 1;
	if (scale.GameHeight > 0 && point.Y >= scale.GameHeight) point.Y = scale.GameHeight - 1;
}
