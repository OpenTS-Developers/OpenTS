/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "msfont.h"

#include "_mixfile.h"
#include "_palette.h"
#include "_surface.h"
#include "ccfile.h"
#include "convert.h"
#include "data.h"
#include "dbgprint.h"
#include "draw.h"
#include "audio/audioengine.h"
#include "dsurface.h"
#include "globals.h"
#include "goptions.h"
#include "mixfile.h"
#include "palette.h"
#include "shapeset.h"
#include "utf8.h"

#include <cstring>


static int InstanceCount = 0;

// Shared by all fonts.
static struct {
	void * Sample;
	bool AllocLoaded;
} Sounds[3];


// The font starts with the exclamation mark and has three frames per character.
int MSFont::Glyph_Frame(char32_t code) const
{
	int index = UTF8::OEM_437_Glyph(code);
	if (index < 0) {
		index = '?';
	}
	index = (0 >= index - 33) ? 0 : index - 33;
	index = (216 <= index) ? 216 : index;
	return(index * 3);
}


MSFont::MSFont(bool use_side_palette) :
	Red(0),
	Green(0),
	Blue(0)
{
	Init("FULLFNT3.SHP", use_side_palette ? "SIDEFNT3.PAL" : "FULLFNT3.PAL");
	InstanceCount++;
}


MSFont::MSFont(char const * file_name) :
	Red(0),
	Green(0),
	Blue(0)
{
	char palette_name[256];
	strncpy(palette_name, file_name, 256);
	strtok(palette_name, ".");
	strncat(palette_name, ".PAL", 256);

	Init(file_name, palette_name);
	InstanceCount++;
}


MSFont::MSFont(char const * file_name, char const * palette_name) :
	Red(0),
	Green(0),
	Blue(0)
{
	Init(file_name, palette_name);
	InstanceCount++;
}


MSFont::~MSFont(void)
{
	InstanceCount--;
	if (InstanceCount == 0) {
		for (int i = 0; i < ARRAY_SIZE(Sounds); i++) {
			if (Sounds[i].Sample != NULL) {
				AudioEngine.Stop_Sample_Playing(Sounds[i].Sample);
				AudioEngine.Release_Sample(Sounds[i].Sample);
				if (Sounds[i].AllocLoaded == true) {
					delete Sounds[i].Sample;
				}
				Sounds[i].Sample = NULL;
			}
		}

		if (Drawer != NULL) {
			delete Drawer;
		}

		if (FontFile != NULL) {
			if (AllocLoaded == true) {
				delete FontFile;
			}
		}

		FontFile = NULL;
		AllocLoaded = false;
	}
}


bool MSFont::Init(char const * file_name, char const * palette_name)
{
	CCFileClass file;

	AllocLoaded = false;
	Drawer = NULL;
	FontWidth = 0;
	FontHeight = 0;
	FontFile = (ShapeSet *)MFCD::Retrieve(file_name);

	if (FontFile == NULL) {
		file.Set_Name(file_name);
		FontFile = (ShapeSet *)Load_Alloc_Data(file);
		AllocLoaded = true;
		DebugString("MSFont: AllocLoaded FULLFNT3.SHP\n");
	}

	if (FontFile == NULL) {
		return(false);
	}

	file.Set_Name(palette_name);
	PaletteClass * palette = (PaletteClass *)Load_Alloc_Data(file);

	if (palette == NULL) {
		return(false);
	}

	for (int gindex = 0; gindex < 256; gindex++) {
		CCPalette[gindex] = RGBClass(
			((unsigned char *)*palette)[gindex*3]<<2,
			((unsigned char *)*palette)[gindex*3+1]<<2,
			((unsigned char *)*palette)[gindex*3+2]<<2);
	}

	unsigned char red = (*palette)[68].Get_Red()<<2;
	unsigned char blue = (*palette)[68].Get_Blue()<<2;
	unsigned char green = (*palette)[68].Get_Green()<<2;

	Red = red;
	Blue = blue;
	Green = green;

	Color = DSurface::Build_Hicolor_Pixel((*palette)[68].Get_Red()<<2, (*palette)[68].Get_Green()<<2, (*palette)[68].Get_Blue()<<2);

	delete palette;

	Drawer = new ConvertClass(CCPalette, CCPalette, *VisibleSurface);

	if (Drawer == NULL) {
		return(false);
	}

	FontWidth = FontFile->Get_Width();
	FontHeight = FontFile->Get_Height();

	if (InstanceCount == 0 && AudioEngine.Is_Available()) {
		Sounds[0].AllocLoaded = false;
		Sounds[0].Sample = (void *)MixFileClass::Retrieve("TEXT1.AUD");

		if (Sounds[0].Sample == NULL) {
			file.Open("TEXT1.AUD");
			Sounds[0].Sample = Load_Alloc_Data(file);
			Sounds[0].AllocLoaded = true;
			DebugString("MSFont: AllocLoaded TEXT1.AUD\n");
		}

		Sounds[1].AllocLoaded = false;
		Sounds[1].Sample = (void *)MixFileClass::Retrieve("TEXT2.AUD");

		if (Sounds[1].Sample == NULL) {
			file.Open("TEXT2.AUD");
			Sounds[1].Sample = Load_Alloc_Data(file);
			Sounds[1].AllocLoaded = true;
			DebugString("MSFont: AllocLoaded TEXT2.AUD\n");
		}

		Sounds[2].AllocLoaded = false;
		Sounds[2].Sample = (void *)MixFileClass::Retrieve("TEXT3.AUD");

		if (Sounds[2].Sample == NULL) {
			file.Open("TEXT3.AUD");
			Sounds[2].Sample = Load_Alloc_Data(file);
			Sounds[2].AllocLoaded = true;
			DebugString("MSFont: AllocLoaded TEXT3.AUD\n");
		}
	}

	return(true);
}


void MSFont::Get_String_Rect(char const * string, Rect & rect)
{
	int max_width = 0;

	if (string != NULL && strlen(string) != 0) {

		int height = FontHeight;

		do {
			int width = 0;
			while (*string && *string != '\n') {
				width += Get_Character_Width(UTF8::Decode(string));
			}

			if (width > max_width) {
				max_width = width;
			}

			if (*string == '\n') {
				string++;
				height += FontHeight;
			}

		} while (*string);

		rect.Set(0, 0, max_width + FontWidth, height);
		return;
	}

	rect.Set(0, 0, 0, 0);
}


int MSFont::Get_String_Width(char const * string)
{
	int max_width = 0;

	if (string != NULL) {
		do {
			int width = 0;
			while (*string && *string != '\n') {
				width += Get_Character_Width(UTF8::Decode(string));
			}

			if (*string == '\n') {
				string++;
			}

			if (width > max_width) {
				max_width = width;
			}

		} while (*string);
	}

	return(max_width);
}


int MSFont::Get_Character_Width(char32_t code)
{
	if (code == ' ') {
		return(8);
	}

	if (code > ' ' && FontFile != NULL) {
		int shape_frame = Glyph_Frame(code);
		return(FontFile->Get_Rect(shape_frame + 2).Width + 1);
	}
	return(0);
}


/// <summary>
/// A character fades in over the frames 0 to 2. The sound is only played with frame 0.
/// </summary>
void MSFont::Draw_Character(Surface * surface, char32_t code, int x, int y, int frame, bool do_sound)
{
	if (code == 176) {
		DebugString("Denzil!\n");
	}

	if (code > ' ' && FontFile != NULL && Drawer != NULL) {

		int shape_frame = Glyph_Frame(code);

		if (do_sound == true && frame == 0) {
			void * sample = Sounds[rand() % 3].Sample;
			if (sample != NULL) {
				AudioEngine.Play_Sample(sample, AUDIO_GROUP_SFX, 64.0f / 255.0f, 10);
			}
		}

		Draw_Shape(*surface, *Drawer, FontFile, shape_frame + frame, Point2D(x - FontFile->Get_Rect(shape_frame + 2).X, y), surface->Get_Rect(), SHAPE_WIN_REL);
	}
}


void MSFont::Draw_String(Surface * surface, char const * string, int x, int y, int frame)
{
	int current_x = x;

	while (*string) {
		char32_t code = UTF8::Decode(string);
		if (code == '\n') {
			current_x = x;
			y += FontHeight;
		} else {
			if (code > ' ' && FontFile != NULL && Drawer != NULL) {
				int shape_frame = Glyph_Frame(code);

				Draw_Shape(*surface, *Drawer, FontFile, shape_frame + frame, Point2D(current_x - FontFile->Get_Rect(shape_frame + 2).X, y), surface->Get_Rect(), SHAPE_WIN_REL);
			}

			current_x += Get_Character_Width(code);
		}
	}
}
