/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "rect.h"
#include "vector.h"

class MapStage;
class MSAnimEntry;
class MSSfxEntry;
class CCINIClass;
class INIClass;
class MSShapeAnim;
class MSTextEntry;


class MapChoice
{
	public:
		MapChoice(void);
		~MapChoice(void);

		bool Initialize(char const * house_name);
		void Deinit(void);

		MapStage * Find_Stage_By_Name(char const * name);
		MapStage * Find_Stage_By_ID(unsigned short id);
		MapStage * Find_Stage_By_Scenario(char const * scenario_name);
		short Get_Stage_ID(MapStage * stage);

		MSSfxEntry * Find_Sound(char const * name);
		void Add_Sound(MSSfxEntry * sound) {if (sound != NULL) SoundEntries.Add(sound);}

		Rect * Get_Text_Rect(void) {return(&TextRect);}
		char const * Get_Anim_Palette_Name(void) {return(AnimPaletteName);}
		int Anim_Entry_Count(void) {return(AnimEntries.Count());}
		MSAnimEntry * Get_Anim_Entry(int index) {return(AnimEntries[index]);}
		int Sound_Entry_Count(void) {return(SoundEntries.Count());}
		MSSfxEntry * Get_Sound_Entry(int index) {return(SoundEntries[index]);}

	private:
		DynamicVectorClass<MapStage *> Stages;

		Rect TextRect;

		char const * AnimPaletteName;

		DynamicVectorClass<MSAnimEntry *> AnimEntries;

		DynamicVectorClass<MSSfxEntry *> SoundEntries;
};


class MapSelection
{
	public:
		char * Get_Stage_Label(void) {return(StageLabel);}
		void Set_Stage_Label(char const * stage_label) {if (stage_label != NULL) StageLabel = strdup(stage_label);}

		char Get_Index(void) { return(Index); }
		void Set_Index(char index) { Index = index; }

		void Set_Target_Anim(MSShapeAnim * anim) {TargetAnim = anim;}
		MSShapeAnim * Get_Target_Anim(void) {return(TargetAnim);}

	private:
		char * StageLabel;

		char Index;	// The color of its area on the click map.

		MSShapeAnim * TargetAnim;
};


class MapStage
{
	public:
		MapStage(INIClass const & ini, char const * label);
		~MapStage(void);

		char * Get_Stage_Label(void) const {return(StageLabel);}
		char * Get_Scenario_Name(void) const {return(ScenarioName);}
		char * Get_Map_VQ_Name(void) const {return(MapVQName);}
		char * Get_Voiceover(void) const {return(VoiceOver);}
		char * Get_Description(void) const {return(Description);}
		int Overlay_Count(void) const {return(OverlayCount);}
		char * Get_Overlay_Name(int index) const {return(OverlayNames[index]);}
		char * Get_Click_Map_Name(void) const {return(ClickMapName);}

		int Target_Count(void) const {return(Targets.Count());}
		Point2D Get_Target(int index) const {return(Targets[index]);}

		int Text_Entry_Count(void) const {return(TextEntries.Count());}
		MSTextEntry * Get_Text_Entry(int index) const {return(TextEntries[index]);}

		int Get_Selection_Count(void) const {return(Selections.Count());}
		MapSelection * Get_Selection(int index) const {return(Selections[index]);}
		MapSelection * Find_Selection_By_Name(char const * name) const;
		char * Find_Selection_By_Index(int index) const;

	private:
		char * StageLabel;

		char * ScenarioName;

		char * MapVQName;

		char * VoiceOver;

		char * Description;

		int OverlayCount;

		char * OverlayNames[2];	// Shown one after the other.

		char * ClickMapName;

		DynamicVectorClass<Point2D> Targets;	// One for each of the Selections, relative to the 640x400 picture.

		DynamicVectorClass<MSTextEntry *> TextEntries;

		DynamicVectorClass<MapSelection *> Selections;
};


class MSAnimEntry
{
		friend class MapStage;
		friend class MapChoice;

	public:
		MSAnimEntry(char * string);
		~MSAnimEntry(void) {if (Filename != NULL) free((void *)Filename);}

		const char * Get_Filename(void) const { return(Filename); }
		int Get_X_Pos(void) const { return(XPos); }
		int Get_Y_Pos(void) const { return(YPos); }
		int Get_Rate(void) const { return(Rate); }

	private:
		const char * Filename;

		// Relative to the 640x400 picture.
		int XPos;
		int YPos;

		int Rate;	// 1/60 seconds per frame.
};


class MSTextEntry
{
		friend class MapStage;
		friend class MapChoice;

	public:
		MSTextEntry(char * string);
		~MSTextEntry(void) {if (String != NULL) free((void *)String);}

		int Get_X_Pos(void) const { return(XPos); }
		int Get_Y_Pos(void) const { return(YPos); }
		int Get_Start_Time(void) const { return(StartTime); }
		char * Get_String(void) const { return(String); }

	private:
		// Relative to the 640x400 picture.
		int XPos;
		int YPos;

		int StartTime;	// In 1/60 seconds.

		char * String;
};


class MSSfxEntry
{
		friend class MapStage;
		friend class MapChoice;

	public:
		MSSfxEntry(char const * name, char * string);
		~MSSfxEntry(void);

		char const * Get_Name(void) { return(Name); }

		void Play(void);

	private:
		char * Name;

		bool AllocLoaded;	// Sample isn't from a cached MIX file, so we delete it.

		void * Sample;

		int Volume;	// 0 to 255.
};
