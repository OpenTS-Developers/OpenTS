/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "savestream.h"

#include "saveload.h"

#include <cstring>


unsigned int LoadedSaveVersion = 0;


/// <summary>
/// Set LoadedSaveVersion before you create a stream for loading.
/// </summary>
SaveStreamClass::SaveStreamClass(std::vector<unsigned char> & buffer, ModeType mode) :
	Buffer(&buffer),
	Cursor(mode == MODE_SAVE ? (unsigned int)buffer.size() : 0),
	Limit((unsigned int)buffer.size()),
	Mode(mode),
	Failed(false),
	FormatVersion(mode == MODE_LOAD ? LoadedSaveVersion : ExpectedGameVersion),
	OwnerType(NULL),
	OwnerID(0)
{
}


void SaveStreamClass::Fail(void)
{
	Failed = true;
}


void SaveStreamClass::Serialize_Bytes(void * data, int length)
{
	if (Failed) {
		return;
	}
	if (length < 0) {
		Failed = true;
		return;
	}
	if (length == 0) {
		return;
	}

	unsigned char * const bytes = (unsigned char *)data;

	if (Mode == MODE_SAVE) {
		Buffer->insert(Buffer->end(), bytes, bytes + length);
		Cursor = (unsigned int)Buffer->size();
	} else {
		if ((unsigned int)length > Limit - Cursor) {
			Failed = true;
			return;
		}
		memcpy(bytes, Buffer->data() + Cursor, (std::size_t)length);
		Cursor += (unsigned int)length;
	}
}


void SaveStreamClass::Overwrite_Bytes(unsigned int offset, void const * data, int length)
{
	if (Failed || Mode != MODE_SAVE || length <= 0) {
		return;
	}
	if (offset > Buffer->size() || (unsigned int)length > Buffer->size() - offset) {
		Failed = true;
		return;
	}
	memcpy(Buffer->data() + offset, data, (std::size_t)length);
}
