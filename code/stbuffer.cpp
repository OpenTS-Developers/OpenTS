/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "stbuffer.h"

#include "rle.h"
#include "surface.h"
#include "voxdrsys.h"

#include <cstring>


StaticBufferClass::StaticBufferClass(int size)
{
	Size = size;
	Buffer = new unsigned char[size];
	Cursor = Buffer;
}


StaticBufferClass::~StaticBufferClass(void)
{
	if (Buffer != NULL) {
		delete [] Buffer;
	}
}

// RLE can double the size of a row.
static char CompressionBuffer[2 * VOXEL_BITMAP_WIDTH];

/// <summary>
/// Returns NULL if the buffer is full. Call Reset and try again, but this makes all older entries
/// invalid.
/// </summary>
StaticBufferClass::Entry * StaticBufferClass::Add(Surface & surface, SurfaceRegion const & region)
{
	Entry * header = (Entry *)Reserve(sizeof(Entry));
	if (header == NULL) {
		return(NULL);
	}

	header->X = region.Point.X;
	header->Y = region.Point.Y;
	header->Width = region.Bounds.Width;
	header->Height = region.Bounds.Height;
	header->Data = Cursor;

	unsigned char * data = (unsigned char *)surface.Lock(region.Bounds.TopLeft);

	RLEEngine rle;
	int line = 0;
	while (line < region.Bounds.Height) {
		int comp_size = rle.Line_Compress(data, CompressionBuffer, region.Bounds.Width);
		unsigned char * buffer = Reserve(comp_size);
		if (buffer == NULL) {
			surface.Unlock();
			return(NULL);
		}

		memcpy(buffer, CompressionBuffer, comp_size);
		line++;
		data += surface.Stride();
	}

	surface.Unlock();
	return(header);
}


StaticBufferClass::Entry * StaticBufferClass::Add(Surface & surface, Rect const & cliprect, short x, short y)
{
	Entry * header = (Entry *)Reserve(sizeof(Entry));
	if (header == NULL) {
		return(NULL);
	}

	header->X = x;
	header->Y = y;
	header->Width = cliprect.Width;
	header->Height = cliprect.Height;
	header->Data = Cursor;

	unsigned char * data = (unsigned char *)surface.Lock(cliprect.TopLeft);

	RLEEngine rle;
	int line = 0;
	while (line < cliprect.Height) {
		int comp_size = rle.Line_Compress(data, CompressionBuffer, cliprect.Width);
		unsigned char * buffer = Reserve(comp_size);
		if (buffer == NULL) {
			surface.Unlock();
			return(NULL);
		}

		memcpy(buffer, CompressionBuffer, comp_size);
		line++;
		data += surface.Stride();
	}

	surface.Unlock();
	return(header);
}
