/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "rect.h"

class Surface;

class ABuffer
{
		friend class IsometricTileTypeClass;
	public:
		//ABuffer(void);
		ABuffer(Rect rect);
		~ABuffer(void) { Release_Surface(); }

		unsigned Get_Scroll(void) const { return(ScrollOffset); }
		void Set_Scroll(int position) { ScrollOffset = position; }
		int Get_Scroll_Delta(int position) const { return(ScrollOffset - position); }

		void Copy_To(Surface * surface, Rect rect);

		void Set(unsigned short * dst, int size, unsigned short value);

		void Pan(int x_delta, int y_delta, unsigned short value);

		bool Fill(unsigned short value);
		bool Fill(unsigned short value, Rect rect);

		void Update(Rect rect);

		unsigned short * Get_Buffer_Offset(Point2D position);

		unsigned short * Wrap_Overflow(unsigned short * position) const;
		unsigned short * Wrap_Underflow(unsigned short * position) const;

		Surface * Get_Surface(void) const { return(SurfacePtr); }

		Rect const & Get_Bounds(void) const { return(Bounds); }
		unsigned int Get_Buffer_Width(void) const { return(BufferWidth); }
		unsigned short * Get_Buffer_End(void) const { return(BufferEnd); }

	private:
		void Release_Surface(void);

	public:
		Rect Bounds;

	private:
		// Position of the top left pixel. It changes when the view scrolls.
		int SurfaceOffset;

		Surface *SurfacePtr;

		unsigned short * BufferStart;
		unsigned short * BufferEnd;
		int BufferSize;

		unsigned int ScrollOffset;

		int BufferWidth;
		int BufferHeight;
};

inline unsigned short * ABuffer::Wrap_Overflow(unsigned short * position) const
{
	if (position >= BufferEnd) {
		position -= BufferSize;
	}
	return(position);
}


inline unsigned short * ABuffer::Wrap_Underflow(unsigned short * position) const
{
	if (position < BufferStart) {
		position += BufferSize;
	}
	return(position);
}


extern ABuffer * AlphaBuffer;


inline unsigned short *Blit_Wrap_A_Buffer(unsigned short *buf)
{
	return(AlphaBuffer->Wrap_Overflow(buf));
}
