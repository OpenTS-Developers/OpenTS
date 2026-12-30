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

struct SurfaceRegion {
	// Where to draw the image, relative to the object.
	Point2D Point;

	// Area of the image on the surface.
	Rect Bounds;
};

class StaticBufferClass
{
	public:
		StaticBufferClass(int size);
		~StaticBufferClass(void);

		struct Entry {
			short X;
			short Y;

			unsigned short Width;
			unsigned short Height;

			unsigned char * Data;
		};

		StaticBufferClass::Entry * Add(Surface & surface, SurfaceRegion const & region);
		StaticBufferClass::Entry * Add(Surface & surface, Rect const & cliprect, short x, short y);

		unsigned char * Reserve(int size)
		{
			unsigned char * new_cursor = Cursor + size;
			if (new_cursor <= Buffer + Size) {
				unsigned char * old_cursor = Cursor;
				Cursor = new_cursor;
				return(old_cursor);
			}
			return(NULL);
		}

		void Reset(void) { Cursor = Buffer; }

	private:
		unsigned int Size;

		unsigned char * Buffer;

		unsigned char * Cursor;
};
