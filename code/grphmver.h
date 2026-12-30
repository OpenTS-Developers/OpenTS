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


class GraphicMenuVersionText : public GraphicMenuItem
{
	public:
		GraphicMenuVersionText(int id, MSEngine & engine);
		virtual ~GraphicMenuVersionText(void) override;
};


class MSVersionTextAnim : public MSAnim
{
	public:
		MSVersionTextAnim(bool transient);
		virtual ~MSVersionTextAnim(void) override;
		virtual bool Advance(Surface * surface, Rect & rect) override;
		virtual void Redraw(Surface * surface, Rect const * rect) override;
		virtual Rect Get_Rect(void) const override;
		virtual bool Has_Finished(void) const override;
		virtual void Restore(Rect const & rect) override;

	private:
		bool Transient;	// Stays after it was drawn, despite the name.

		bool Done;
};
