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

#pragma once

#include "audio/audioevent.h"
#include "audio/audiohandle.h"
#include "coord.h"

#include "voc.hh"

class CCINIClass;
class INIClass;
class SaveStreamClass;
class VocClass;

enum { SOUND_PAN_CENTER = 0 };

void Init_Vocs(CCINIClass const &ini);
void Free_Vocs(void);

int Sound_Parse_Priority(char const * text, int fallback);
float Sound_Parse_Volume(char const * text, float fallback);
unsigned Sound_Parse_Type(char const * text, unsigned fallback);
unsigned Sound_Parse_Control(char const * text, unsigned fallback);

bool Sound_Parse_Delay(char const * text, int & low, int & high);

bool Sound_Parse_Shift(char const * text, bool attenuate, int & low, int & high);

AudioHandle Sound_Effect(VocType voc, float volume = 1.0f, int pan = SOUND_PAN_CENTER, AudioHandle * handle = nullptr);

AudioHandle Sound_Effect(VocType voc, Coord const & coord, AudioHandle * handle = nullptr);

AudioHandle Voice_Sound_Effect(VocType voc, float volume = 1.0f);

AudioHandle Play_If_In_Range(VocType voc, Coord const & coord, AudioHandle * handle, bool start = false);

float Calculate_Volume_And_Pan(Coord const & coord, AudioEventTypeClass const & type, int & pan);

void Sound_Effect_AI(void);
void Stop_All_Sound_Effects(void);

// Bits for the mask of Static_Sounds_Stop.
enum { STATIC_SOUND_TRIGGER = 1 };
void Static_Sound(VocType voc, Coord const & coord, int type);
void Static_Sounds_Stop(Coord const & coord, int mask);
void Static_Sounds_Serialize(SaveStreamClass & stream);

VocClass * VocClass_From_Name(char const * name);
char const * Voc_Name(VocType voc);

/***************************************************************************
**	Controls what special effects may occur on the sound effect.
*/
enum ContextType {
	IN_NOVAR,			// No variation or alterations allowed.
	IN_VAR				// Infantry variance response modification.
};

class VocClass
{
	public:
		VocClass(const char *filename);
		~VocClass(void);

		bool Fill_In(CCINIClass const &ini);

		static void Read_Defaults(INIClass const & ini, AudioEventTypeClass & defaults);

		static int Read_Channels(INIClass const & ini, int fallback);

		static bool Read_Type(INIClass const & ini, char const * section, AudioEventTypeClass const & defaults, AudioEventTypeClass & type);

		bool Can_Play(void) const;
		AudioHandle Play(float vol, int pan = SOUND_PAN_CENTER, bool no_attack = false);
		AudioHandle Play_Voice(float vol);

		VocType Voc_Type(void);
		AudioEventTypeClass const & Type_Data(void) const { return(Type); }

		static VocType From_Name(char const * name);
		friend VocClass *VocClass_From_Name(char const * name);
		friend char const * Voc_Name(VocType voc);

		static AudioEventTypeClass Defaults;

	private:
		char 				Name[256];			// Digitized voice file name.
		AudioEventTypeClass Type;
};
