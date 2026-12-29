/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "grphmitm.h"


class GraphicMenuImageItem : public GraphicMenuItem
{
	friend GraphicMenuItem * GM_Read_Image_Item(const char * name, INIClass const & ini, MSEngine & engine, Point2D & image_size);

	public:
		GraphicMenuImageItem(int id, MSEngine & engine, Point2D const & origin, Rect const & rect, const char * image, const char * highlight_image, const char * disabled_image, char * highlight_sound, const char * select_vq);
		virtual ~GraphicMenuImageItem(void) override;

		virtual bool Is_Mouse_Over(Point2D const & mouse) override;
		virtual void Action(MSEngine * engine) override;
		virtual void On_Selected_Change(bool) override;
		virtual void On_Enabled_Change(bool) override;

	public:
		MSEngine * Engine;

		Rect ActiveRect;

		MSAnim * Image;				// Available but not selected.
		MSAnim * HighlightImage;	// Selected.
		MSAnim * DisabledImage;		// Unavailable.

		MSSfxEntry * HighlightSound;

		char SelectVQ[64];
};
