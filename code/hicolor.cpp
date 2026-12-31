/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#define PIXEL_RGB555(r,g,b) 		( (((r) & 0xF8) << 7) | (((g) & 0xF8) << 2) | (((b) & 0xF8) >> 3) )

// These functions convert the pixels in place. Nothing calls them at the moment.
void rgb24_clamp(unsigned char *buf, int len)
{
	for (unsigned i = 0; i < 3 * (unsigned)len; i++) {
		*buf &= 0xF8;
		buf++;
	}
}


void rgb32_to_rgb24_clamped(unsigned char *buf, int len)
{
	for (int i = 0; i < len; i++) {
		*buf &= 0xF8;
		buf++;

		*buf &= 0xF8;
		buf++;

		*buf &= 0xF8;
		buf++;

		buf++;
	}
}


void rgb24_to_rgb555(unsigned char *buf, int rows, int columns, int count)
{
	unsigned len = rows * columns * count;

	unsigned char *src = buf;
	for (unsigned i = 0; i < len; i++) {
		*(unsigned short *)buf = PIXEL_RGB555(src[0], src[1], src[2]);
		buf += 2;
		src += 3;
	}
}


void rgb24_to_rgb1555(unsigned char *buf, int rows, int columns, int count, int max_opacity)
{
	unsigned len = rows * columns * count;

	unsigned char *src = buf;
	unsigned short *dst = (unsigned short *)src;
	for (unsigned i = 0; i < len; i++) {

		unsigned short accum = 0;
		// The source has 4 bytes per pixel, and the first one is the alpha value.
		if (*src == 0 && max_opacity == 0) {
			accum = 0x8000; // sets alpha to 1
		}
		src++;

		*dst = PIXEL_RGB555(src[0],src[1],src[2]);
		*dst |= accum;
		src += 3;
		dst++;
	}
}


void rgb32_to_rgb24(unsigned char *buf, int rows, int columns, int count)
{
	unsigned len = rows * columns * count;

	unsigned char *src = buf;
	for (unsigned i = 0; i < len; i++) {
		src++;

		*buf= *src;
		src++;
		buf++;

		*buf= *src;
		src++;
		buf++;

		*buf= *src;
		src++;
		buf++;
	}
}
