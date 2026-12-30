/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "alphalighting.h"

#include "vector.h"


DynamicVectorClass<AlphaLightingRemapClass *> AlphaLightingRemapClass::AlphaLightingRemaps;


AlphaLightingRemapInitClass::AlphaLightingRemapInitClass(void)
{

}


AlphaLightingRemapInitClass::~AlphaLightingRemapInitClass(void)
{

}


/// <summary>
/// Tables are shared. Call Deinit when you no longer need the table.
/// </summary>
AlphaLightingRemapClass *AlphaLightingRemapInitClass::Init(int count)
{
	for (int i = 0; i < AlphaLightingRemapClass::AlphaLightingRemaps.Count(); i++) {
		if (AlphaLightingRemapClass::AlphaLightingRemaps[i]->Count == count) {
			AlphaLightingRemapClass::AlphaLightingRemaps[i]->RefCount++;
			return(AlphaLightingRemapClass::AlphaLightingRemaps[i]);
		}
	}

	AlphaLightingRemapClass *ptr = new AlphaLightingRemapClass(count);
	AlphaLightingRemapClass::AlphaLightingRemaps.Add(ptr);
	ptr->RefCount++;
	return(ptr);
}


void AlphaLightingRemapInitClass::Deinit(AlphaLightingRemapClass *ptr)
{
	if (ptr != NULL) {
		AlphaLightingRemapClass *remap = ptr;
		remap->RefCount--;
		if (remap->RefCount == 0) {
			AlphaLightingRemapClass::AlphaLightingRemaps.Delete(remap);
			delete remap;
		}
	}
}


AlphaLightingRemapClass::AlphaLightingRemapClass(int count)
{
	Count = count;
	RefCount = 0;

	for (int i = 0; i <= BUFFER_SIZE - 1; i++) {
		// A pixel of 127 leaves the brightness unchanged.
		int n2 = (int)((i & 0xFF) * (i >> 8) * (count - 1)) / 32258;
		if (n2 > count - 1) {
			n2 = count - 1;
		}
		Buffer[0][i] = (unsigned char)n2 << 8;
	}
}


AlphaLightingRemapClass::~AlphaLightingRemapClass(void)
{
}
