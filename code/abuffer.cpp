/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "abuffer.h"

#include "bsurface.h"

#include <cstdint>
#include <cstdlib>

#define ABUFFER_COLOR  0x007F	// Normal brightness. 0 is black.
#define ABUFFER_MAX    0x8000
#define ABUFFER_BPP    2		// Bytes per pixel (16 bit surface).


ABuffer::ABuffer(Rect rect) :
	BufferWidth(rect.Width),
	BufferHeight(rect.Height)
{
	Bounds = rect;
	BufferSize = BufferWidth * BufferHeight;
	SurfacePtr = new BSurface(BufferWidth, BufferHeight, ABUFFER_BPP);

	Fill(ABUFFER_COLOR);

	BufferStart = (unsigned short *)(SurfacePtr->Lock());
	SurfaceOffset = 0;
	BufferEnd = BufferStart + BufferWidth * BufferHeight;
	ScrollOffset = ABUFFER_MAX;

	SurfacePtr->Unlock();
}


void ABuffer::Copy_To(Surface *surface, Rect rect)
{
	//if (!surface) return;

	unsigned short *surfbuffptr = (unsigned short *)(surface->Lock(Point2D(rect.X, rect.Y)));

	unsigned short *pixptr = BufferStart + SurfaceOffset;

	int steps = (surface->Stride() / ABUFFER_BPP) - rect.Width;

	if (surfbuffptr != NULL) {
		for (int i = 0; i < rect.Height; ++i) {
			for (int j = 0; j < rect.Width; ++j) {
				*surfbuffptr = *pixptr;
				++surfbuffptr;
				++pixptr;
				pixptr = Wrap_Overflow(pixptr);
			}
			surfbuffptr += steps;
		}
	}
	surface->Unlock();
}


void ABuffer::Release_Surface(void)
{
	delete SurfacePtr;
	SurfacePtr = NULL;
}


void ABuffer::Set(unsigned short * dst, int size, unsigned short value)
{
	if ((uintptr_t)dst & 2) {
		if (size != 0) {
			*dst = value;
			++dst;
			size--;
		}
	}

	int size_half = size >> 1;
	unsigned int *dst_ptr = NULL;

	if (size_half) {
		int val = (value * (2 * ABUFFER_MAX)) + value;
		dst_ptr = (unsigned int *)dst;
		while (size_half) {
			*dst_ptr = val;
			dst_ptr++;
			size_half--;
		}
	}

	if (size & 1) {
		if (dst_ptr != NULL) {
			*(unsigned short *)dst_ptr = value;
		}
	}
}


/// <summary>
/// Call this when the view scrolls by x and y pixels. The areas that come into view are filled with
/// value.
/// </summary>
void ABuffer::Pan(int x, int y, unsigned short value)
{
	int target_col;
	int target_row;
	int x_delta = x;
	int y_delta = y;

	// Move the start of the buffer instead of the pixels, and only fill the new columns.
	int current_col = SurfaceOffset % BufferWidth;

	if (abs(x_delta) > BufferWidth || abs(y_delta) > BufferHeight) {
		Fill(value);
		ScrollOffset = ABUFFER_MAX;

	} else {
		target_col = current_col + x_delta;

		if (x_delta != 0) {

			SurfaceOffset += x_delta;

			unsigned short * new_offset = Wrap_Underflow(BufferStart + SurfaceOffset);
			new_offset = Wrap_Overflow(new_offset);
			SurfaceOffset = (int)(new_offset - BufferStart);

			if (x_delta < 0) {
				if (target_col < 0) {
					Fill(value, Rect(0, 0, current_col, BufferHeight));
					target_col += BufferWidth;
					Fill(value, Rect(target_col, 0, BufferWidth - target_col, BufferHeight));

				} else {
					Fill(value, Rect(target_col, 0, -x_delta, BufferHeight));
				}

			} else if (target_col >= BufferWidth) {
				Fill(value, Rect(current_col, 0, BufferWidth - current_col, BufferHeight));
				target_col -= BufferWidth;
				Fill(value, Rect(0, 0, target_col, BufferHeight));

			} else {
				Fill(value, Rect(current_col, 0, x_delta, BufferHeight));
			}
		}

		// Do the same with the rows.
		int current_row = SurfaceOffset / BufferWidth;

		if (y_delta != 0) {
			target_row = current_row + y_delta;

			ScrollOffset -= y_delta;

			int prev_offset = SurfaceOffset;

			SurfaceOffset += y_delta * BufferWidth;

			unsigned short * new_offset = Wrap_Underflow(BufferStart + SurfaceOffset);
			new_offset = Wrap_Overflow(new_offset);
			SurfaceOffset = (int)(new_offset - BufferStart);

			if (y_delta < 0) {
				if (target_row < 0) {
					Set(BufferStart, prev_offset, value);
					Set(BufferStart + SurfaceOffset, (BufferWidth * BufferHeight) - SurfaceOffset, value);

				} else {
					Set(BufferStart + SurfaceOffset, prev_offset - SurfaceOffset, value);
				}

			} else if (target_row >= BufferHeight) {
				Set(BufferStart + prev_offset, (BufferWidth * BufferHeight) - prev_offset, value);
				Set(BufferStart, SurfaceOffset, value);

			} else {
				Set(BufferStart + prev_offset, SurfaceOffset - prev_offset, value);
			}
		}
	}
}


bool ABuffer::Fill(unsigned short value)
{
	return(SurfacePtr->Fill_Rect(Rect(0, 0, BufferWidth, BufferHeight), value));
}


/// <summary>
/// rect ignores scrolling. To reset an area of the view, use Update.
/// </summary>
bool ABuffer::Fill(unsigned short value, Rect rect)
{
	return(SurfacePtr->Fill_Rect(rect, value));
}


/// <summary>
/// Resets the area to normal brightness.
/// </summary>
void ABuffer::Update(Rect rect)
{
	unsigned short * buffptr = Get_Buffer_Offset(Point2D(rect.X, rect.Y));

	for (int i = 0; i < rect.Height; ++i) {

		if ((buffptr + rect.Width) >= BufferEnd) {
			int size = (int)(BufferEnd - buffptr);
			Set(buffptr, size, ABUFFER_COLOR);
			Set(BufferStart, rect.Width - size, ABUFFER_COLOR);
		} else {
			Set(buffptr, rect.Width, ABUFFER_COLOR);
		}

		buffptr += BufferWidth;
		buffptr = Wrap_Overflow(buffptr);
	}
}


/// <summary>
/// The position is relative to the top left of Bounds. The rows continue at the start of the
/// buffer, so call Wrap_Overflow after every step.
/// </summary>
unsigned short * ABuffer::Get_Buffer_Offset(Point2D pos)
{
	unsigned short * buffptr = (unsigned short *)SurfacePtr->Lock(pos);

	SurfacePtr->Unlock();

	buffptr += SurfaceOffset;
	return(Wrap_Overflow(buffptr));
}
