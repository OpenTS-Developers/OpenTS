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

#include "always.h"

#include "theme.h"

#include "dbgprint.h"
#include "ini.h"
#include "side.h"
#include "voc.h"

#include <algorithm>
#include <cstring>
#include <string>


ThemeControl::ThemeControl(void) :
	Scenario(0),
	Duration(0),
	Volume(1.0f),
	RequiredAddon(0),
	Normal(true),
	Repeat(false),
	Available(false),
	Measured(-1.0f)
{
	Name[0] = '\0';
	Fullname[0] = '\0';
	Sound[0] = '\0';
	File[0] = '\0';
}


bool ThemeControl::Fill_In(INIClass const & ini)
{
	if (ini.Is_Present(Name)) {
		ini.Get_String(Name, "Name", Fullname, Fullname, sizeof(Fullname));
		ini.Get_String(Name, "Sound", Sound, Sound, sizeof(Sound));
		Scenario = ini.Get_Int(Name, "Scenario", Scenario);
		Duration = ini.Get_Float(Name, "Length", Duration);
		std::string volume = ini.Get_String(Name, "Volume", "");
		if (!volume.empty()) {
			Volume = Sound_Parse_Volume(volume.c_str(), Volume);
		}
		RequiredAddon = ini.Get_Int(Name, "RequiredAddon", RequiredAddon);
		Normal = ini.Get_Bool(Name, "Normal", Normal);
		Repeat = ini.Get_Bool(Name, "Repeat", Repeat);
		std::string side = ini.Get_String(Name, "Side", "");
		if (!side.empty()) {
			Read_Sides(side.c_str());
		}
		return(true);
	}
	return(false);
}


void ThemeControl::Read_Sides(char const * text)
{
	std::vector<SideType> sides;
	std::string list(text);
	size_t start = 0;
	while (start <= list.size()) {
		size_t end = list.find(',', start);
		if (end == std::string::npos) {
			end = list.size();
		}
		std::string name = list.substr(start, end - start);
		size_t first = name.find_first_not_of(" \t");
		size_t last = name.find_last_not_of(" \t");
		name = (first == std::string::npos) ? std::string() : name.substr(first, last - first + 1);

		if (!name.empty()) {
			// This allows all sides again.
			if (stricmp(name.c_str(), "<none>") == 0) {
				Owners.clear();
				return;
			}
			SideType side = SideClass::From_Name(name.c_str());
			if (side == SIDE_NONE) {
				DebugString("[%s] Side=%s names no side declared in [Sides]; ignored.\n", Name, name.c_str());
			} else {
				sides.push_back(side);
			}
		}
		start = end + 1;
	}

	if (!sides.empty()) {
		Owners = sides;
	}
}


bool ThemeControl::Allows_Side(SideType side) const
{
	if (Owners.empty()) {
		return(true);
	}
	for (SideType owner : Owners) {
		if (owner == side) {
			return(true);
		}
	}
	return(false);
}

void ThemeClass::Read_General(INIClass const & ini)
{
	float fadeout = ini.Get_Float("General", "FadeOut", (float)DEFAULT_FADE_OUT_MS / 1000.0f);
	FadeOutMs = (int)(std::clamp(fadeout, 0.0f, 60.0f) * 1000.0f + 0.5f);
	float crossfade = ini.Get_Float("General", "CrossFade", 0.0f);
	CrossFadeMs = (int)(std::clamp(crossfade, 0.0f, 60.0f) * 1000.0f + 0.5f);
	std::string ionstormvolume = ini.Get_String("General", "IonStormVolume", "");
	IonStormLevel = Sound_Parse_Volume(ionstormvolume.c_str(), DEFAULT_ION_STORM_LEVEL);
}
