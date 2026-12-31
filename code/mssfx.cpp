/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "mssfx.h"

#include "_mixfile.h"
#include "ccfile.h"
#include "data.h"
#include "dbgprint.h"
#include "audio/audioengine.h"
#include "mixfile.h"


MSSfx::MSSfx(char const * name, char const * file_name) :
	Name(NULL),
	Sample(NULL),
	Loaded(false)
{
	if (AudioEngine.Is_Available()) {

		Name = strdup(name);
		Sample = (void *)MFCD::Retrieve(file_name);

		if (Sample == NULL) {
			CCFileClass file(file_name);
			Sample = Load_Alloc_Data(file);
			Loaded = true;
			file.Close();
			DebugString("ScoreScreen: Loaded %s\n", file_name);
		}
	}
}


MSSfx::~MSSfx(void)
{
	if (Sample != NULL) {
		AudioEngine.Stop_Sample_Playing(Sample);
		AudioEngine.Release_Sample(Sample);
		if (Loaded == true) {
			delete Sample;
		}
	}

	if (Name != NULL) {
		free(Name);
	}
}


void MSSfx::Play(int volume)
{
	if (Sample != NULL) {
		AudioEngine.Play_Sample(Sample, AUDIO_GROUP_SFX, (float)volume / 255.0f, 255);
	}
}
