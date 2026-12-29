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

/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                     $Archive:: /G/wwlib/lcw.cpp                                            $*
 *                                                                                             *
 *                      $Author:: Neal_k                                                      $*
 *                                                                                             *
 *                     $Modtime:: 10/04/99 10:25a                                             $*
 *                                                                                             *
 *                    $Revision:: 4                                                           $*
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 *   LCW_Comp -- Performes LCW compression on a block of data.                                 *
 *   LCW_Uncomp -- Decompress an LCW encoded data block.                                       *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#include	"always.h"
#include	"lcw.h"

#include <cstddef>
#include <cstdint>


/// <summary>
/// Returns the number of bytes written.
/// </summary>
/// <param name="length">The most bytes to write, or 0 for no limit.</param>
uint32_t LCW_Uncomp(void const * source, void * dest, unsigned long length)
{
	/*
	** Uncompress data to the following codes in the format b = byte, w = word
	** n = byte code pulled from compressed data.
	**
	**   Command code, n        |Description
	** -----------------------------------------------------------------------
	** n=0xxxyyyy,yyyyyyyy      |short copy back y bytes and run x+3 from dest
	** n=10xxxxxx,n1,n2,...,nx+1|med length copy the next x+1 bytes from source
	** n=11xxxxxx,w1            |med copy from dest x+3 bytes from offset w1
	** n=11111111,w1,w2         |long copy from dest w1 bytes from offset w2
	** n=11111110,w1,b1         |long run of byte b1 for w1 bytes
	** n=10000000               |end of data reached
	*/

	unsigned char * source_ptr, * dest_ptr, * copy_ptr;
	unsigned char op_code, data;
	unsigned count;

	/* Copy the source and destination ptrs. */
	source_ptr = (unsigned char*) source;
	dest_ptr   = (unsigned char*) dest;

	// If the data starts with a 0, all offsets are counted back from the current position.
	bool const relative = (*source_ptr == 0);
	bool const bounded = (length != 0);
	unsigned char * const end = (unsigned char*) dest + length;

	if (relative) {
		source_ptr++;
	}

	for (;;) {

		long maxlen = 0;

		if (bounded) {
			maxlen = (long)(end - dest_ptr);

			if (maxlen <= 0) {
				return((uint32_t) (dest_ptr - (unsigned char*) dest));
			}
		}

		/* Read in the operation code. */
		op_code = *source_ptr++;

		if (!(op_code & 0x80)) {

			/* Do a short copy from destination. */
			count = (op_code >> 4) + 3;
			copy_ptr = dest_ptr - ((unsigned) *source_ptr++ + (((unsigned) op_code & 0x0f) << 8));

			if (bounded && (count > (unsigned) maxlen)) {
				count = (unsigned) maxlen;
			}

			while (count--) {
				*dest_ptr++ = *copy_ptr++;
			}

		} else {

			if (!(op_code & 0x40)) {

				if (op_code == 0x80) {

					/* Return # of destination bytes written. */
					return((unsigned long) (dest_ptr - (unsigned char*) dest));

				} else {

					/* Do a medium copy from source. */
					count = op_code & 0x3f;

					if (bounded && (count > (unsigned) maxlen)) {
						count = (unsigned) maxlen;
					}

					while (count--) {
						*dest_ptr++ = *source_ptr++;
					}
				}

			} else {

				if (op_code == 0xfe) {

					/* Do a long run. */
					count = *source_ptr + ((unsigned) *(source_ptr + 1) << 8);
					data = *(source_ptr + 2);
					source_ptr += 3;

					if (bounded && (count > (unsigned) maxlen)) {
						count = (unsigned) maxlen;
					}


					while (count--) {
						*dest_ptr++ = data;
					}

				} else {

					if (op_code == 0xff) {

						/* Do a long copy from destination. */
						count = *source_ptr + ((unsigned) *(source_ptr + 1) << 8);
						size_t const offset = *(source_ptr + 2) + ((unsigned) *(source_ptr + 3) << 8);
						copy_ptr = relative ? (dest_ptr - offset) : ((unsigned char*)dest + offset);
						source_ptr += 4;

						if (bounded && (count > (unsigned) maxlen)) count = (unsigned) maxlen;

						while (count--) {
							*dest_ptr++ = *copy_ptr++;
						}

					} else {

						/* Do a medium copy from destination. */
						count = (op_code & 0x3f) + 3;
						size_t const offset = *source_ptr + ((unsigned) *(source_ptr + 1) << 8);
						copy_ptr = relative ? (dest_ptr - offset) : ((unsigned char*)dest + offset);
						source_ptr += 2;

						if (bounded && (count > (unsigned) maxlen)) count = (unsigned) maxlen;

						while (count--) {
							*dest_ptr++ = *copy_ptr++;
						}
					}
				}
			}
		}
	}
}


/***********************************************************************************************
 * LCW_Comp -- Performes LCW compression on a block of data.                                   *
 *                                                                                             *
 *    This routine will compress a block of data using the LCW compression method. LCW has     *
 *    the primary characteristic of very fast uncompression at the expense of very slow        *
 *    compression times.                                                                       *
 *                                                                                             *
 * INPUT:   source   -- Pointer to the source data to compress.                                *
 *                                                                                             *
 *          dest     -- Pointer to the destination location to store the compressed data       *
 *                      to.                                                                    *
 *                                                                                             *
 *          datasize -- The size (in bytes) of the source data to compress.                    *
 *                                                                                             *
 * OUTPUT:  Returns with the number of bytes of output data stored into the destination        *
 *          buffer.                                                                            *
 *                                                                                             *
 * WARNINGS:   Be sure that the destination buffer is big enough. LCW_Comp_Bound() gives the   *
 *             maximum size required for the destination buffer.                               *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/20/1997 JLB : Created.                                                                 *
 *=============================================================================================*/

int LCW_Comp(void const * source, void * dest, int datasize)
{
	uint8_t const * const start = static_cast<uint8_t const *>(source);
	uint8_t * const first = static_cast<uint8_t *>(dest);
	uint8_t const * const end_of_data = start + datasize;

	uint8_t const * srcptr = start;
	uint8_t * dstptr = first;

	bool inlen = true;
	uint8_t * lenoff = dstptr;

	*dstptr++ = 0x81;
	*dstptr++ = *srcptr++;

	while (srcptr < end_of_data) {
		uint8_t * ndest = dstptr;
		uint8_t const * search = start;
		uint8_t const * matchoff = start;
		ptrdiff_t count = 1;

		while (true) {
			uint8_t const value = *srcptr;
			ptrdiff_t const left = end_of_data - srcptr;
			if (left > 64 && value == srcptr[64]) {

				ptrdiff_t matched = 0;

				while (matched < left && srcptr[matched] == value) {
					matched++;
				}

				// Leave at least one byte for the end of the data.
				ptrdiff_t const runlength = (matched < left) ? matched : (left - 1);

				if (runlength >= 65) {
					inlen = false;
					srcptr += runlength;
					dstptr = ndest;

					*dstptr++ = 0xFE;
					*dstptr++ = static_cast<uint8_t>(runlength & 0xFF);
					*dstptr++ = static_cast<uint8_t>((runlength >> 8) & 0xFF);
					*dstptr++ = value;

					ndest = dstptr;
					continue;
				}
			}

			ptrdiff_t const window = srcptr - search;

			if (window <= 0) {
				break;
			}

			uint8_t const * found = nullptr;

			for (ptrdiff_t i = 0; i < window; i++) {
				uint8_t const candidate = *search++;

				if (candidate == value) {
					found = search;
					break;
				}
			}

			if (found == nullptr) {
				break;
			}

			if (srcptr[count - 1] != search[count - 2]) {
				continue;
			}

			ptrdiff_t const room = end_of_data - srcptr;
			ptrdiff_t length = 0;

			while (length < room && srcptr[length] == (search - 1)[length]) {
				length++;
			}

			if (length < count) {
				continue;
			}

			count = length;
			matchoff = search - 1;
		}

		dstptr = ndest;

		if (count > 2) {
			size_t const back = static_cast<size_t>(srcptr - matchoff);

			if (count <= 10 && back <= 0x0FFF) {

				*dstptr++ = static_cast<uint8_t>((static_cast<size_t>(count - 3) << 4) | ((back >> 8) & 0x0F));
				*dstptr++ = static_cast<uint8_t>(back & 0xFF);
			} else {
				if (count <= 64) {
					*dstptr++ = static_cast<uint8_t>(0xC0 | (count - 3));
				} else {
					*dstptr++ = 0xFF;
					*dstptr++ = static_cast<uint8_t>(count & 0xFF);
					*dstptr++ = static_cast<uint8_t>((count >> 8) & 0xFF);
				}

				size_t const offset = static_cast<size_t>(matchoff - start);

				*dstptr++ = static_cast<uint8_t>(offset & 0xFF);
				*dstptr++ = static_cast<uint8_t>((offset >> 8) & 0xFF);
			}

			srcptr += count;
			inlen = false;
		} else {

			// A medium copy has 63 bytes at most.
			if (!inlen || *lenoff == 0xBF) {
				lenoff = dstptr;
				*dstptr++ = 0x80;
			}

			(*lenoff)++;
			*dstptr++ = *srcptr++;
			inlen = true;
		}
	}

	*dstptr++ = 0x80;

	return(static_cast<int>(dstptr - first));
}
