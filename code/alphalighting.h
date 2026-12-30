/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

template<class T> class DynamicVectorClass;

class AlphaLightingRemapClass;

class AlphaLightingRemapInitClass
{
public:
	AlphaLightingRemapInitClass(void);
	~AlphaLightingRemapInitClass(void);
	AlphaLightingRemapClass *Init(int count);
	void Deinit(AlphaLightingRemapClass *ptr);
};

class AlphaLightingRemapClass
{
public:
	AlphaLightingRemapClass(int count);
	~AlphaLightingRemapClass(void);

	// The level is the brightness of the cell, from 0 to 2000.
	unsigned short *Get_Table(int level)
	{
		int shade = level > 0 ? level : 0;
		shade = (261 * shade) >> 11;
		if (shade > 254) {
			shade = 254;
		}
		return(Buffer[shade]);
	}

	enum {
		BUFFER_SIZE = 256 * 256,
	};

	// Brightness and pixel of the alpha image. The result is the level of the converter in the
	// upper byte.
	unsigned short Buffer[256][256];

	int Count;

	int RefCount;

	static DynamicVectorClass<AlphaLightingRemapClass *> AlphaLightingRemaps;
};
