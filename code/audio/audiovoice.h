/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "audio/audiodefs.hh"

#include <cstdint>

class AudioSampleClass;


// The mixer reads this while the voice plays. Don't change it until the voice is DONE.
struct AudioSequenceClass {
	AudioSampleClass const * Clips[AUDIO_MAX_SEQUENCE]; // Attack, body, decay.
	unsigned Count;
	unsigned LoopStart;	// First clip of the body.
	unsigned LoopEnd;	// One past the last clip of the body.
	int Cycles;			// How often the body plays. -1 repeats it until it is ended.
};


struct AudioCommand {
	AudioCommandType Type;
	uint8_t Group;
	uint8_t Slot;
	uint8_t Mode;			// AudioEndMode for END_SEQUENCE.
	uint32_t Generation;	// The command is ignored if the voice has a newer one.
	float A;				// Level, pan or pitch. For stop, pause and resume the fade in seconds.
	float B;				// For the PLAY commands the pan, otherwise the ramp in seconds.
	float C;				// For the PLAY commands the pitch.
	void const * Ptr;		// AudioSequenceClass const * or AudioStreamClass *.
};
