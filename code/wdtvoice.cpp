/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "_mixfile.h"
#include "ccfile.h"
#include "ccrand.h"
#include "data.h"
#include "audio/audioengine.h"
#include "globals.h"
#include "goptions.h"
#include "ini.h"
#include "mixfile.h"
#include "wdtnet.h"

using namespace WorldDominationTour;


bool WDT_Make_Sound_Filename(int side, int index, char * buffer, int bufsize);
bool WDT_Random_Pick_Sound_Filename(int side, VOICEINDEX_LIST & list, char * buffer, int bufsize);
void Parse_Index_List(char * buffer, VOICEINDEX_LIST & list);


Voices::Voices(int side) :
	Side(side),
	IsIdle(true),
	QueuedSampleCount(0)
{
	VoiceCategories[VOICECAT_OLD_CYCLE].Set_Name("OldCycle");
	VoiceCategories[VOICECAT_HISTORY].Set_Name("History");
	VoiceCategories[VOICECAT_STATUS].Set_Name("Status");
	VoiceCategories[VOICECAT_TERRITORY].Set_Name("Territory");
	VoiceCategories[VOICECAT_GAME].Set_Name("Game");
	VoiceCategories[VOICECAT_EVACUATE].Set_Name("Evacuate");
}


Voices::~Voices(void)
{
	Cleanup();
}


void Voices::Init(INIClass const & ini, const char * section)
{
	for (int i = 0; i < VOICECAT_COUNT; i++) {
		VoiceCategories[i].Read(ini, section, Side);
	}
	Init_Standalone(ini, section, VOICE_STARTUP, "Startup");
	Init_Standalone(ini, section, VOICE_TERRITORY_SELECT, "TerritorySelect");
}


void Voices::Init_Standalone(INIClass const & ini, const char * section, StandaloneVoiceType voice, const char * voice_name)
{
	char buffer[32];
	char entry[64];

	snprintf(entry, sizeof(entry), "%s%s", Side == 3 ? "NOD" : "GDI", voice_name);
	ini.Get_String(section, entry, "", buffer, sizeof(buffer));
	Parse_Index_List(buffer, StandaloneVoices[voice]);
}


bool Voices::Pick_Standard_Voice(VoiceCategoryType category, Outcome outcome, char *buffer, int bufsize)
{
	return(VoiceCategories[category].Pick_Standard_Sound(Side, outcome, buffer, bufsize));
}


bool Voices::Pick_Emphasis_Voice(VoiceCategoryType category, Outcome outcome, char *buffer, int bufsize)
{
	return(VoiceCategories[category].Pick_Emphasis_Sound(Side, outcome, buffer, bufsize));
}


bool Voices::Pick_Standalone_Voice(StandaloneVoiceType voice, char * buffer, int bufsize)
{
	return(WDT_Random_Pick_Sound_Filename(Side, StandaloneVoices[voice], buffer, bufsize));
}


bool WDT_Random_Pick_Sound_Filename(int side, VOICEINDEX_LIST & list, char * buffer, int bufsize)
{
	*buffer = '\0';

	int count = list.Count();
	if (count <= 0) {
		return(false);
	}
	return(WDT_Make_Sound_Filename(side, list[count == 1 ? 0 : Sim_Random_Pick(0, count - 1)], buffer, bufsize));
}


bool WDT_Make_Sound_Filename(int side, int index, char * buffer, int bufsize)
{
	sprintf(buffer, side == 3 ? "01-W%03d.v01" : "00-W%03d.v00", index);
	return(true);
}


void Parse_Index_List(char * buffer, VOICEINDEX_LIST & list)
{
	list.Clear();
	char *tok = strtok(buffer, ",");
	while (tok != NULL) {
		list.Add((unsigned int)atoi(tok));

		tok = strtok(0, ",");
	}
}


Voices::VoiceCategory::VoiceCategory(void)
{
	Name[0] = '\0';
}


void Voices::VoiceCategory::Set_Name(const char * name)
{
	strncpy(Name, name, sizeof(Name));
}


void Voices::VoiceCategory::Read(INIClass const & ini, const char * section, int side)
{
	Read_Voiceover(ini, section, side, OUTCOME_WIN, "Win");
	Read_Voiceover(ini, section, side, OUTCOME_LOSE, "Lose");
	Read_Voiceover(ini, section, side, OUTCOME_DRAW, "Draw");
}


bool Voices::VoiceCategory::Pick_Standard_Sound(int side, Outcome outcome, char * buffer, int bufsize)
{
	return(WDT_Random_Pick_Sound_Filename(side, VoiceIndexes[outcome][0], buffer, bufsize));
}


bool Voices::VoiceCategory::Pick_Emphasis_Sound(int side, Outcome outcome, char * buffer, int bufsize)
{
	return(WDT_Random_Pick_Sound_Filename(side, VoiceIndexes[outcome][1], buffer, bufsize));
}


void Voices::VoiceCategory::Read_Voiceover(INIClass const & ini, const char * section, int side, Outcome outcome, const char * outcome_string)
{
	char entry[64];
	char buffer[32];
	const char * side_name = side == 3 ? "NOD" : "GDI";

	snprintf(entry, sizeof(entry), "%s%s%s", side_name, Name, outcome_string);

	ini.Get_String(section, entry, "", buffer, sizeof(buffer));
	Parse_Index_List(buffer, VoiceIndexes[outcome][0]);

	snprintf(entry, sizeof(entry), "%s%s%sEmphasis", side_name, Name, outcome_string);
	ini.Get_String(section, entry, "", buffer, sizeof(buffer));
	Parse_Index_List(buffer, VoiceIndexes[outcome][1]);
}


/// <summary>
/// Removes the voices that are still waiting, except those that were added with count_queued.
/// </summary>
/// <param name="count_queued">Later calls don't remove these voices.</param>
/// <param name="delay">In 1/60 seconds. Ignored while a voice is playing.</param>
void Voices::Queue(VoiceCategoryType category, Outcome outcome, bool emphasis, bool count_queued, int delay)
{
	Discard();
	if (AudioEngine.Is_Available()) {
		char buffer[64];
		if (Pick_Standard_Voice(category, outcome, buffer, sizeof(buffer))) {
			Sample * sample = new Sample(buffer);
			if (!Playing()) {
				Timer = delay;
			}
			QueuedSamples.Add(sample);
			if (count_queued) {
				QueuedSampleCount++;
			}
			if (emphasis) {
				if (Pick_Emphasis_Voice(category, outcome, buffer, sizeof(buffer))) {
					sample = new Sample(buffer);
					QueuedSamples.Add(sample);
					if (count_queued) {
						QueuedSampleCount++;
					}
				}
			}
		}
	}
}


void Voices::Queue(StandaloneVoiceType voice, bool count_queued, int delay)
{
	Discard();
	if (AudioEngine.Is_Available()) {
		char buffer[64];
		if (Pick_Standalone_Voice(voice, buffer, sizeof(buffer))) {
			Sample * sample = new Sample(buffer);
			if (!Playing()) {
				Timer = delay;
			}
			QueuedSamples.Add(sample);
			if (count_queued) {
				QueuedSampleCount++;
			}
		}
	}
}


void Voices::Advance(void)
{
	if (Timer == 0 && QueuedSamples.Count() > 0) {
		Sample * sample = QueuedSamples[0];
		if (!sample->Playing()) {
			if (!IsIdle) {
				QueuedSamples.Delete_Index(0);
				delete sample;
				if (QueuedSampleCount > 0) {
					QueuedSampleCount--;
				}

			}
			if (QueuedSamples.Count() > 0) {
				QueuedSamples[0]->Start();
				IsIdle = false;
			} else {
				QueuedSampleCount = 0;
				IsIdle = true;
			}
		}
	}
}


void Voices::Discard(void)
{
	int last = QueuedSamples.Count();
	while (last-- > QueuedSampleCount) {
		delete QueuedSamples[last];
		QueuedSamples.Delete_Index(last);
	}
	if (QueuedSampleCount == 0) {
		IsIdle = true;
	}
}


void Voices_Noop1(void)
{

}


void Voices_Noop2(void)
{

}


void Voices::Cleanup(void)
{
	int last = QueuedSamples.Count();
	if (last > 0) {
		QueuedSamples[0]->Stop();
		while (last-- != 0) {
			delete QueuedSamples[last];
		}
		QueuedSamples.Clear();
	}

	Timer = 0;
}


bool Voices::Playing(void)
{
	return(QueuedSamples.Count() > 0 && (IsIdle || (QueuedSamples[0] != NULL && QueuedSamples[0]->Playing())));
}


/// <summary>
/// An animation that draws nothing. Add it to an engine to play the voices while the engine runs.
/// </summary>
Voices::Anim * WorldDominationTour::WDT_New_Voiced_Animation(Voices & voices)
{
	return(new Voices::Anim(&voices));
}


Voices::Sample::Sample(const char * name, int volume) :
	Volume(volume),
	SoundHandle(),
	File(NULL),
	Allocated(false)
{
	File = (void *)MFCD::Retrieve(name);

	if (File == NULL) {
		CCFileClass file;
		file.Open(name);
		if (file.Is_Available()) {
			File = Load_Alloc_Data(file);
			Allocated = true;
		}
	}
}


Voices::Sample::~Sample(void)
{
	if (Playing()) {
		SoundHandle.Stop();
	}
	AudioEngine.Release_Sample(File);
	if (Allocated) {
		delete File;
	}
}


bool Voices::Sample::Playing(void) const
{
	return(SoundHandle.Is_Playing());
}


void Voices::Sample::Start(void)
{
	if (!SoundHandle.Is_Valid() && File != NULL) {
		SoundHandle = AudioEngine.Play_Sample(File, AUDIO_GROUP_SFX, (float)Volume / 255.0f, 255);
	}
}


void Voices::Sample::Stop(void)
{
	if (SoundHandle.Is_Valid()) {
		SoundHandle.Stop();
	}
	SoundHandle.Clear();
}


Voices::Anim::Anim(Voices *voices) :
	MSAnim(0,0,false),
	VoicePlayer(voices)
{
	//nothing
}


Voices::Anim::~Anim(void)
{
	//nothing
}


void Voices::Anim::Set_Active(bool active)
{
	Active=active;
	if (!Active) {
		VoicePlayer->Cleanup();
	}
}


void Voices::Anim::Pause(void)
{
	Timer.Stop();
}


void Voices::Anim::Resume(void)
{
	Timer.Start();
}


bool Voices::Anim::Advance(Surface * surface, Rect & rect)
{
	VoicePlayer->Advance();
	return(false);
}


void Voices::Anim::Redraw(Surface * surface, Rect const * rect)
{
	VoicePlayer->Advance();
}


Rect Voices::Anim::Get_Rect(void) const
{
	return(Rect());
}


bool Voices::Anim::Has_Finished(void) const
{
	return(VoicePlayer->Playing() == false);
}


void Voices::Anim::Restore(Rect const & rect)
{
	VoicePlayer->Advance();
}
