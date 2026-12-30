/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "mschoice.h"

#include "_mixfile.h"
#include "addon.h"
#include "ccfile.h"
#include "ccini.h"
#include "data.h"
#include "dbgprint.h"
#include "gametext.h"
#include "audio/audioengine.h"
#include "globals.h"
#include "goptions.h"
#include "mixfile.h"

MapChoice::MapChoice(void)
{
	Stages.Clear();
	AnimPaletteName = NULL;
	AnimEntries.Clear();
}


MapChoice::~MapChoice(void)
{
	Deinit();
}


bool MapChoice::Initialize(char const * house_name)
{
	char buffer[256];
	char key[64];
	char section[64];
	int index;

	CCFileClass file;
	INIClass ini;

	Deinit();

	if (Get_Required_Addon() > ADDON_BASE_GAME) {
		sprintf(buffer, "MAPSEL%02d.INI", Get_Required_Addon());
		file.Open(buffer);
	} else {
		file.Open("MAPSEL.INI");
	}

	if (!ini.Load(file)) {
		DebugString("Failed to load MAPSEL.INI\n");
		return(false);
	}

	// Read the stages.
	for (index = 1; index <= 100; index++) {

		sprintf(key, "%d", index);

		if (!ini.Get_String(house_name, key, NULL, buffer, sizeof(buffer))) {
			break;
		}

		MapStage * stage = new MapStage(ini, buffer);
		if (stage == NULL) {
			DebugString("MapSelect: Failed to create stage %s\n", buffer);
			return(false);
		}

		Stages.Add(stage);
	}

	if (Stages.Count() == 0) {
		DebugString("MapSelect: There isn't any stages!\n");
		return(false);
	}

	// Read the position of the text and the animations.
	if (ini.Get_String(house_name, "Anims", NULL, section, sizeof(section)) > 0) {

		if (ini.Get_String(section, "TextRect", NULL, buffer, sizeof(buffer)) > 0) {

			char * token = strtok(buffer, ",");
			if (token) {
				TextRect.X = atoi(token);
			}

			token = strtok(NULL, ",");
			if (token) {
				TextRect.Y = atoi(token);
			}

			token = strtok(NULL, ",");
			if (token) {
				TextRect.Width = atoi(token);
			}

			token = strtok(NULL, ",");
			if (token) {
				TextRect.Height = atoi(token);
			}
		}

		if (ini.Get_String(section, "Palette", NULL, buffer, sizeof(buffer)) > 0) {
			AnimPaletteName = strdup(buffer);
		}

		for (index = 1; index <= 100; index++) {

			sprintf(key, "%d", index);

			if (!ini.Get_String(section, key, NULL, buffer, sizeof(buffer))) {
				break;
			}

			MSAnimEntry * anim = new MSAnimEntry(buffer);
			if (anim == NULL) {
				DebugString("Failed to create anim %s\n", buffer);
				return(false);
			}

			AnimEntries.Add(anim);
		}
	}

	// Read the sounds.
	if (AudioEngine.Is_Available()) {
		if (ini.Get_String(house_name, "Sounds", NULL, section, sizeof(section)) > 0) {
			for (index = 0; index < ini.Entry_Count(section); index++) {
				char const * entry = ini.Get_Entry(section, index);

				if (entry != NULL && ini.Get_String(section, entry, NULL, buffer, sizeof(buffer)) > 0) {

					MSSfxEntry * sfx = new MSSfxEntry(entry, buffer);

					if (sfx->Get_Name() == NULL) {
						delete sfx;
					} else {
						Add_Sound(sfx);
					}
				}
			}
		}
	}

	return(true);
}


void MapChoice::Deinit(void)
{
	int i;

	for (i = 0; i < SoundEntries.Count(); i++) {
		MSSfxEntry * sfx = SoundEntries[i];
		if (sfx != NULL) {
			delete sfx;
		}
	}
	SoundEntries.Clear();
	if (AnimPaletteName != NULL) {
		free((void *)AnimPaletteName);
	}
	AnimPaletteName = NULL;
	TextRect.Set(0,0,640,400);
	for (i = 0; i < AnimEntries.Count(); i++) {
		MSAnimEntry * anim = AnimEntries[i];
		if (anim != NULL) {
			delete anim;
		}
	}
	AnimEntries.Clear();
	for (i = 0; i < Stages.Count(); i++) {
		MapStage * stage = Stages[i];
		if (stage != NULL) {
			delete stage;
		}
	}
	Stages.Clear();
}


MapStage * MapChoice::Find_Stage_By_Name(char const * name)
{
	if (name != NULL) {
		for (int index = 0; index < Stages.Count(); index++) {
			if (stricmp(name, Stages[index]->Get_Stage_Label()) == 0) {
				return(Stages[index]);
			}
		}
	}
	return(NULL);
}


MapStage * MapChoice::Find_Stage_By_ID(unsigned short index)
{
	if (Stages.Count() <= index) {
		return(NULL);
	}
	return(Stages[index]);
}


static char const * Without_Folder(char const * path)
{
	for (char const * folder = strpbrk(path, "\\/"); folder != NULL; folder = strpbrk(path, "\\/")) {
		path = folder + 1;
	}
	return(path);
}


/// <summary>
/// Ignores the folder. If several stages have the same scenario, this returns the first one.
/// </summary>
MapStage * MapChoice::Find_Stage_By_Scenario(char const * scenario_name)
{
	if (scenario_name == NULL) {
		return(NULL);
	}
	for (int index = 0; index < Stages.Count(); index++) {
		char const * name = Stages[index]->Get_Scenario_Name();
		if (name != NULL && stricmp(Without_Folder(name), Without_Folder(scenario_name)) == 0) {
			return(Stages[index]);
		}
	}
	return(NULL);
}


short MapChoice::Get_Stage_ID(MapStage * stage)
{
	return(Stages.ID(stage));
}


MSSfxEntry * MapChoice::Find_Sound(char const * name)
{
	if (!AudioEngine.Is_Available()) return(NULL);
	if (name == NULL) return(NULL);
	for (int i = 0; i < SoundEntries.Count(); i++) {
		MSSfxEntry * sfx = SoundEntries[i];
		if (stricmp(name, sfx->Get_Name()) == 0) {
			return(sfx);
		}
	}
	return(NULL);
}


MapStage::MapStage(INIClass const & ini, char const * label) :
	Targets(),
	TextEntries(),
	Selections()
{
	char buffer[256];
	char key[64];
	int index;

	StageLabel = strdup(label);

	ScenarioName = NULL;
	if (ini.Get_String(label, "Scenario", NULL, buffer, sizeof(buffer)) > 0) {
		ScenarioName = strdup(buffer);
	}

	Description = NULL;
	if (ini.Get_String(label, "Description", NULL, buffer, sizeof(buffer)) > 0) {
		// Either the number of a string or the name of a section with the text.
		int txt = atol(buffer);
		if (txt == TXT_NONE && isalpha((unsigned char)buffer[0])) {
			if (strlen(buffer) != 0) {
				Description = (char *)malloc(1024);
				if (Description != NULL) {
					ini.Get_TextBlock(buffer, Description, 1024);
				}
			}
		} else {
			char const * desc = Fetch_String(txt);
			Description = strdup(desc);
		}
		Game_Text_Lines_In_Place(Description);
	}

	VoiceOver = NULL;
	if (ini.Get_String(label, "VoiceOver", NULL, buffer, sizeof(buffer)) > 0) {
		VoiceOver = strdup(buffer);
	}

	MapVQName = NULL;
	if (ini.Get_String(label, "MapVQ", NULL, buffer, sizeof(buffer)) > 0) {
		MapVQName = strdup(buffer);
	}

	OverlayCount = 0;
	memset(OverlayNames, 0, sizeof(OverlayNames));

	if (ini.Get_String(label, "Overlays", NULL, buffer, sizeof(buffer)) > 0) {
		index = 0;
		char * token = strtok(buffer, ",");
		while (token && index < ARRAY_SIZE(OverlayNames)) {
			OverlayNames[index] = strdup(token);
			token = strtok(NULL, ",");
			index++;
		}

		OverlayCount = index;
	}

	ClickMapName = NULL;
	if (ini.Get_String(label, "ClickMap", NULL, buffer, sizeof(buffer)) > 0) {
		ClickMapName = strdup(buffer);
	}

	for (index = 1; index < 8; index++) {
		sprintf(key, "Text%d", index);
		if (ini.Get_String(label, key, NULL, buffer, sizeof(buffer)) > 0) {
			MSTextEntry * text = new MSTextEntry(buffer);
			if (text) {
				TextEntries.Add(text);
			}
		}
	}

	if (ini.Get_String(label, "Targets", 0, buffer, sizeof(buffer)) > 0) {

		int count = 0;
		char * token = strtok(buffer, ",");
		if (token) {
			count = atoi(token);
		}

		for (index = 0; index < count; index++) {
			int x = -1;
			int y = -1;

			token = strtok(NULL, ",");
			if (token) {
				x = atoi(token);
			}

			token = strtok(NULL, ",");
			if (token) {
				y = atoi(token);
			}

			Targets.Add(Point2D(x, y));
		}
	}

	// The keys are colors of the click map.
	for (index = 0; index < 256; ++index) {
		sprintf(key, "%d", index);

		if (ini.Get_String(label, key, 0, buffer, sizeof(buffer)) > 0) {

			MapSelection* selection = new MapSelection();
			if (selection) {
				selection->Set_Index(index);
				selection->Set_Stage_Label(buffer);
				Selections.Add(selection);
			}
		}
	}
}


MapStage::~MapStage(void)
{
	int index;

	if (StageLabel != NULL) {
		free(StageLabel);
	}
	if (ScenarioName != NULL) {
		free(ScenarioName);
	}
	if (Description != NULL) {
		free(Description);
	}
	if (VoiceOver != NULL) {
		free(VoiceOver);
	}
	if (MapVQName != NULL) {
		free(MapVQName);
	}
	for (index = 0; index < 2; index++) {
		if (OverlayNames[index] != NULL) {
			free(OverlayNames[index]);
		}
	}
	if (ClickMapName != NULL) {
		free(ClickMapName);
	}
	for (index = 0; index < TextEntries.Count(); index++) {
		MSTextEntry * entry = TextEntries[index];
		if (entry != NULL) {
			delete entry;
		}
	}
	for (index = 0; index < Selections.Count(); index++) {
		MapSelection * selection = Selections[index];
		if (selection != NULL) {
			if (selection->Get_Stage_Label() != NULL) {
				free((char *)selection->Get_Stage_Label());
			}
			delete selection;
		}
	}
}


MapSelection * MapStage::Find_Selection_By_Name(char const * name) const
{
	if (name == NULL) return(NULL);
	for (int i = 0; i < Selections.Count(); i++) {
		const char * selection = Selections[i]->Get_Stage_Label();
		if (selection != NULL) {
			if (stricmp(selection, name) == 0) {
				return(Selections[i]);
			}
		}
	}
	return(NULL);
}


/// <summary>
/// Returns the label of the stage, not the MapSelection. Pass a color of the click map.
/// </summary>
char * MapStage::Find_Selection_By_Index(int index) const
{
	for (int i = 0; i < Selections.Count(); i++) {
		if ((char)index == Selections[i]->Get_Index()) {
			return(Selections[i]->Get_Stage_Label());
		}
	}
	return(NULL);
}


MSTextEntry::MSTextEntry(char * string) :
	XPos(0),
	YPos(0),
	StartTime(0),
	String(NULL)
{
	char * token;

	token = strtok(string, ",");
	if (token != NULL) {
		XPos = atoi(token);
	}
	token = strtok(NULL, ",");
	if (token != NULL) {
		YPos = atoi(token);
	}
	token = strtok(NULL, ",");
	if (token != NULL) {
		StartTime = atol(token);
	}
	token = strtok(NULL, ",");
	if (token != NULL) {
		String = strdup(token);
		Game_Text_Lines_In_Place(String);
	}
}


MSAnimEntry::MSAnimEntry(char * string) :
	Filename(NULL),
	XPos(0),
	YPos(0),
	Rate(0)
{
	char * token;

	token = strtok(string, ",");
	if (token != NULL) {
		Filename = strdup(token);
	}
	token = strtok(NULL, ",");
	if (token != NULL) {
		XPos = atoi(token);
	}
	token = strtok(NULL, ",");
	if (token != NULL) {
		YPos = atoi(token);
	}
	token = strtok(NULL, ",");
	if (token != NULL) {
		Rate = atoi(token);
	}
}


/// <summary>
/// If the volume is 0 or there is no audio, Get_Name returns NULL. Delete the entry then.
/// </summary>
/// <param name="string">The file name, optionally followed by a comma and the volume in percent. Is
/// modified.</param>
MSSfxEntry::MSSfxEntry(char const * name, char * string) :
	Name(NULL),
	AllocLoaded(false),
	Sample(NULL),
	Volume(255)
{
	if (name != NULL && AudioEngine.Is_Available()) {

		char * file_name = strtok(string, ",");
		char * volume_str = strtok(NULL, ",");

		if (volume_str != NULL) {
			Volume = atoi(volume_str);
			if (Volume > 100) {
				Volume = 100;
			} else if (Volume < 0) {
				Volume = 0;
			}
			Volume = 255 * Volume / 100;
		}

		if (Volume > 0 && file_name != NULL) {

			Name = strdup(name);
			Sample = (void *)MFCD::Retrieve(file_name);

			if (Sample == NULL) {
				CCFileClass file;
				file.Open(file_name);
				Sample = Load_Alloc_Data(file);
				AllocLoaded = true;
				DebugString("MSSfxEntry: AllocLoaded %s\n", file_name);
			}
		}
	}
}


MSSfxEntry::~MSSfxEntry(void)
{
	if (Sample != NULL) {
		AudioEngine.Stop_Sample_Playing(Sample);
		AudioEngine.Release_Sample(Sample);
		if (AllocLoaded == true) {
			delete Sample;
		}
	}

	if (Name != NULL) {
		free(Name);
	}
}


void MSSfxEntry::Play(void)
{
	if (Sample != NULL) {
		AudioEngine.Play_Sample(Sample, AUDIO_GROUP_SFX, (float)Volume / 255.0f, 255);
	}
}
