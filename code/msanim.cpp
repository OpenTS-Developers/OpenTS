/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "msanim.h"

#include "_mixfile.h"
#include "_palette.h"
#include "_surface.h"
#include "ccfile.h"
#include "convert.h"
#include "data.h"
#include "dbgprint.h"
#include "draw.h"
#include "audio/audioengine.h"
#include "globals.h"
#include "goptions.h"
#include "mixfile.h"
#include "movies.h"
#include "msfont.h"
#include "pcx.h"
#include "shapeset.h"
#include "utf8.h"

#include <algorithm>


// The stages of fading in.
ShapeFlags_Type FadeStages[4] = { ShapeFlags_Type(SHAPE_WIN_REL | SHAPE_TRANSLUCENT75),
								  ShapeFlags_Type(SHAPE_WIN_REL | SHAPE_TRANSLUCENT50),
								  ShapeFlags_Type(SHAPE_WIN_REL | SHAPE_TRANSLUCENT25),
								  ShapeFlags_Type(SHAPE_WIN_REL | SHAPE_NORMAL) };


/// <summary>
/// Overwrites CCPalette. Returns NULL if the file doesn't exist. Delete the result yourself.
/// </summary>
ConvertClass * Create_Drawer(char const * palette_name)
{
	CCFileClass file;

	if (palette_name == NULL) {
		return(NULL);
	}

	file.Open(palette_name);
	if (!file.Is_Available()) {
		return(NULL);
	}

	PaletteClass * palette = (PaletteClass *)Load_Alloc_Data(file);
	if (palette == NULL) {
		return(NULL);
	}

	unsigned char * pal_ptr = ((unsigned char *)*palette);

	for (int gindex = 0; gindex < 256; gindex++) {
	CCPalette[gindex] = RGBClass(
		((unsigned char *)*palette)[gindex*3]<<2,
		((unsigned char *)*palette)[gindex*3+1]<<2,
		((unsigned char *)*palette)[gindex*3+2]<<2);
	}

	delete palette;

	return(new ConvertClass(CCPalette, CCPalette, *VisibleSurface));
}


MSAnim::~MSAnim(void)
{
	//nothing
}


MSShapeAnim::MSShapeAnim(char const * name, int x, int y, ConvertClass * drawer, int rate, bool loop, ShapeFlags_Type flags) :
	MSAnim(x, y),
	Drawer(drawer),
	Loop(loop),
	Rate(rate),
	CurFrame(0),
	ShapeFlags(flags),
	AllocLoaded(false)
{
	Shape = (ShapeSet *)MFCD::Retrieve(name);
	if (Shape == NULL) {
		CCFileClass file(name);
		Shape = (ShapeSet *)Load_Alloc_Data(file);
		AllocLoaded = true;
		DebugString("MSShapeAnim: AllocLoaded %s\n", name);
	}

	StartFrame = 0;
	StopFrame = Shape != NULL ? Shape->Get_Count() - 1 : 0;
}


MSShapeAnim::~MSShapeAnim(void)
{
	if (Shape != NULL && AllocLoaded == true) {
		delete Shape;
	}
}


/// <summary>
/// Erases the current frame. The new one is drawn by the next Advance or Redraw.
/// </summary>
void MSShapeAnim::Set_Frame(unsigned frame)
{
	Rect rect = Get_Rect();
	HiddenSurface->Blit_From(rect, *AlternateSurface, rect);
	CurFrame = frame;
	if (Shape != NULL && CurFrame >= (unsigned)Shape->Get_Count()) {
		CurFrame = Shape->Get_Count() - 1;
	}
}


void MSShapeAnim::Set_Start_Frame(unsigned frame)
{
	StartFrame = frame;
	if (Shape != NULL && StartFrame >= (unsigned)Shape->Get_Count()) {
		StartFrame = Shape->Get_Count() - 1;
	}
}


/// <summary>
/// Pass -1 for the last frame.
/// </summary>
void MSShapeAnim::Set_Stop_Frame(unsigned frame)
{
	StopFrame = frame;
	if (Shape != NULL && StopFrame >= (unsigned)Shape->Get_Count()) {
		StopFrame = Shape->Get_Count() - 1;
	}
}


bool MSShapeAnim::Advance(Surface * surface, Rect & rect)
{
	if (Active == true && Timer == 0) {

		Timer = Rate;

		Rect draw_rect = Frame_Rect(CurFrame);

		surface->Blit_From(draw_rect, *AlternateSurface, draw_rect);

		if (++CurFrame > StopFrame) {
			if (!Loop) {
				rect = draw_rect;
				return(true);
			}
			CurFrame = StartFrame;
		}

		Draw_Shape(*surface, *Drawer, Shape, CurFrame, Point2D(XPos, YPos), surface->Get_Rect(), ShapeFlags_Type(ShapeFlags | SHAPE_WIN_REL));

		rect = Frame_Rect(CurFrame);

		rect = Union(rect, draw_rect);
		return(false);
	}

	rect.Set(0, 0, 0, 0);
	return(false);
}


void MSShapeAnim::Redraw(Surface * surface, Rect const * rect)
{
	Rect shape_rect(0, 0, 0, 0);

	if (rect != NULL) {

		shape_rect = Frame_Rect(CurFrame);

		shape_rect = Intersect(*rect, shape_rect);

		if (!shape_rect.Is_Valid()) {
			return;
		}
	}

	if (Active) {
		Draw_Shape(*surface, *Drawer, Shape, CurFrame, Point2D(XPos, YPos), surface->Get_Rect(), ShapeFlags_Type(ShapeFlags | SHAPE_WIN_REL));
	}
}


Rect MSShapeAnim::Get_Rect(void) const
{
	return(Frame_Rect(CurFrame));
}


Rect MSShapeAnim::Frame_Rect(int frame) const
{
	if (Shape == NULL) {
		return(Rect(0, 0, 0, 0));
	}

	Rect rect = Shape->Get_Rect(frame);
	rect.X += XPos;
	rect.Y += YPos;
	if (ShapeFlags & SHAPE_CENTER) {
		rect.X -= Shape->Get_Width() / 2;
		rect.Y -= Shape->Get_Height() / 2;
	}
	return(rect);
}


MSFadeAnim::MSFadeAnim(char const * name, int x, int y, ConvertClass * drawer, int rate, ShapeFlags_Type flags, MS_ANIM_LIST * vector) :
	MSShapeAnim(name, x, y, drawer, rate, false, flags),
	Anims(vector)
{
	//nothing
}


bool MSFadeAnim::Advance(Surface * surface, Rect & rect)
{
	if (Active == true && Timer == 0) {

		Timer = Rate;

		ShapeFlags_Type flags;
		if (CurFrame < 4) {
			flags = ShapeFlags_Type(ShapeFlags | FadeStages[CurFrame]);
		} else {
			flags = ShapeFlags_Type(ShapeFlags | FadeStages[3]);
		}

		Rect draw_rect = Frame_Rect(CurFrame);

		surface->Blit_From(draw_rect, *AlternateSurface, draw_rect);

		if (Anims != NULL) {
			int my_id = Anims->ID(this);
			for (int i = 0; i < Anims->Count(); i++) {
				if (i != my_id) {
					(*Anims)[i]->Redraw(surface, &draw_rect);
				}
			}
		}

		if (++CurFrame > StopFrame) {
			if (!Loop) {
				rect.Set(0, 0, 0, 0);
				return(true);
			}
			CurFrame = StartFrame;
		}

		if (CurFrame < 4) {
			flags = ShapeFlags_Type(ShapeFlags | FadeStages[CurFrame]);
		} else {
			flags = ShapeFlags_Type(ShapeFlags | FadeStages[3]);
		}

		Draw_Shape(*surface, *Drawer, Shape, CurFrame, Point2D(XPos, YPos), surface->Get_Rect(), flags);

		rect = Frame_Rect(CurFrame);

		rect = Union(rect, draw_rect);
		return(false);
	}

	rect.Set(0, 0, 0, 0);
	return(false);
}


void MSFadeAnim::Redraw(Surface * surface, Rect const * rect)
{
	Rect shape_rect(0, 0, 0, 0);

	if (rect != NULL) {

		shape_rect = Frame_Rect(CurFrame);

		shape_rect = Intersect(*rect, shape_rect);

		if (!shape_rect.Is_Valid()) {
			return;
		}
	}

	ShapeFlags_Type flags;
	if (CurFrame < 4) {
		flags = ShapeFlags_Type(ShapeFlags | FadeStages[CurFrame]);
	} else {
		flags = ShapeFlags_Type(ShapeFlags | FadeStages[3]);
	}

	Draw_Shape(*surface, *Drawer, Shape, CurFrame, Point2D(XPos, YPos), surface->Get_Rect(), flags);
}


MSOverlayAnim::MSOverlayAnim(char const * name, int x, int y, ConvertClass * drawer, int rate, MS_ANIM_LIST * vector, bool persistent, unsigned frame) :
	MSFadeAnim(name, x, y, drawer, rate, SHAPE_NORMAL, vector),
	Persistent(persistent),
	Frame(frame)
{
	//nothing
}


MSOverlayAnim::~MSOverlayAnim(void)
{

}


bool MSOverlayAnim::Advance(Surface * surface, Rect & rect)
{
	if (Active == true && Timer == 0) {

		Timer = Rate;

		if (CurFrame < 4 && Frame >= 0) {

			rect = Frame_Rect(Frame);

			surface->Blit_From(rect, *AlternateSurface, rect);

			Draw_Shape(*surface, *Drawer, Shape, Frame, Point2D(XPos, YPos), surface->Get_Rect(), ShapeFlags_Type(ShapeFlags | FadeStages[CurFrame]));

			if (Anims != NULL) {
				int my_id = Anims->ID(this);
				for (int i = 0; i < Anims->Count(); i++) {
					if (i != my_id) {
						(*Anims)[i]->Redraw(surface, &rect);
					}
				}
			}

			// It has faded in, so make it a part of the background.
			if (++CurFrame >= 4 && Frame >= 0) {
				Draw_Shape(*AlternateSurface, *Drawer, Shape, Frame, Point2D(XPos, YPos), surface->Get_Rect(), ShapeFlags_Type(ShapeFlags | SHAPE_WIN_REL));
				return(!Persistent);
			}
		}

		return(false);
	}

	rect.Set(0, 0, 0, 0);
	return(false);
}


void MSOverlayAnim::Restart(void)
{
	CurFrame = 0;
}


void MSOverlayAnim::Set_Frame(int frame)
{
	CurFrame = 0;
	Frame = frame;
}


void MSOverlayAnim::Redraw(Surface * surface, Rect const * rect)
{
	Rect shape_rect(0, 0, 0, 0);

	if (!Active || Frame < 0) {
		return;
	}

	if (rect != NULL) {

		shape_rect = Frame_Rect(Frame);

		shape_rect = Intersect(*rect, shape_rect);

		if (!shape_rect.Is_Valid()) {
			return;
		}
	}

	int fading_stage = std::min(CurFrame, 3u);
	Draw_Shape(*surface, *Drawer, Shape, Frame, Point2D(XPos, YPos), surface->Get_Rect(), ShapeFlags_Type(ShapeFlags | FadeStages[fading_stage]));
}


void MSOverlayAnim::Restore(Rect const & rect)
{
	int fading_stage = std::min(CurFrame, 3u);

	if (Active && Frame >= 0) {
		Draw_Shape(*AlternateSurface, *Drawer, Shape, Frame, Point2D(XPos, YPos), AlternateSurface->Get_Rect(), ShapeFlags_Type(ShapeFlags | FadeStages[fading_stage]));
	}
}


bool MSOverlayAnim::Has_Finished(void) const
{
	return(!(Active && CurFrame < 4 && Frame >= 0));
}


MSVQAnim::MSVQAnim(char const * name, Surface * surface, MS_ANIM_LIST * vector, bool persistent) :
	MSAnim(0, 0, false),
	Anims(vector),
	Movie(NULL),
	TargetSurface(surface),
	Background(NULL),
	Persistent(persistent),
	Done(false)
{
	if (name != NULL && surface != NULL) {
		Movie = Movie_Create(name, surface, Rect(0, 0, 0, 0), Rect(0, 0, 0, 0), 255, false);
		if (Movie != NULL) {
			Movie->InitialRect = Rect((surface->Get_Width() - 640) / 2, (surface->Get_Height() - 400) / 2, 640, 400);
			Movie->StretchRect = Rect((HiddenSurface->Get_Width() - 640) / 2, (HiddenSurface->Get_Height() - 400) / 2, 640, 400);
		}
		// A picture with the name of the movie replaces it at the end, or if there is no movie.
		char pcx_name[64];
		strcpy(pcx_name, name);
		char *tok = strtok(pcx_name, ".");
		if (tok != NULL) {
			strcat(tok, ".PCX");
			CCFileClass file(pcx_name);
			if (file.Is_Available()) {
				Background = Read_PCX_File(file);
			}
		}
	}
}


MSVQAnim::~MSVQAnim(void)
{
	if (Background != NULL) {
		delete Background;
	}

	if (Movie != NULL) {
		Movie_Destroy(Movie);
		delete Movie;
	}
}


bool MSVQAnim::Advance(Surface * surface, Rect & rect)
{
	if (Movie != NULL) {
		bool is_done = false;
		if (!Done) {
			bool advanced = Movie_Advance_Frame(Movie, is_done);
			if (advanced == true) {
				Redraw(surface);
				rect = Movie->StretchRect;

				int my_id = Anims->ID(this);
				for (int i = 0; i < Anims->Count(); i++) {
					if (i != my_id) {
						(*Anims)[i]->Redraw(surface, &Movie->StretchRect);
					}
				}
			}

			if (is_done == true) {
				if (Background != NULL) {
					TargetSurface->Blit_From(Movie->InitialRect, *Background, Background->Get_Rect());
					Redraw(surface);
					rect = Movie->StretchRect;

					int my_id = Anims->ID(this);
					for (int i = 0; i < Anims->Count(); i++) {
						if (i != my_id) {
							(*Anims)[i]->Redraw(surface, &Movie->StretchRect);
						}
					}
				}
			}
		}

		if (is_done) {
			Done = is_done;
		}
		return(Done && !Persistent);
	}

	if (!Done) {
		if (Background != NULL) {
			Rect backdrop_rect = Background->Get_Rect();
			TargetSurface->Blit_From(backdrop_rect, *Background, backdrop_rect);
			Redraw(surface);
			rect = backdrop_rect;

			int my_id = Anims->ID(this);
			for (int i = 0; i < Anims->Count(); i++) {
				if (i != my_id) {
					(*Anims)[i]->Redraw(surface, &backdrop_rect);
				}
			}
		}
	}
	Done = true;

	return(!Persistent);
}


void MSVQAnim::Redraw(Surface * surface, const Rect * rect)
{
	if (Movie != NULL && !Done) {
		if (rect == NULL || Intersect(*rect, Movie->StretchRect).Is_Valid()) {
			surface->Blit_From(Movie->InitialRect, *AlternateSurface, Movie->StretchRect);
		}
	}
}


void MSVQAnim::Restore(const Rect & rect)
{
	if (Done && Movie != NULL && Background != NULL) {
		TargetSurface->Blit_From(Movie->InitialRect, *Background, Background->Get_Rect());
	}
}


Rect MSVQAnim::Get_Rect(void) const
{
	static Rect _rect_none(0,0,0,0);
	return(Movie != NULL ? Movie->StretchRect : _rect_none);
}


bool MSVQAnim::Has_Finished(void) const
{
	return(Done);
}


MSPrintAnim::MSPrintAnim(int text, int x, int y, MSFont * font, Rect const & rect, int start_delay, int print_delay, bool fade_effect, bool center) :
	MSAnim(x, y, true),
	String(Fetch_String(text)),
	PrintDelay(print_delay),
	Font(font),
	LineStart(0),
	PrintedCharCount(start_delay),
	CompletionCount(0),
	FadeEffect(fade_effect),
	Transient(false),
	Centered(center),
	Offset(0)
{
	Timer = start_delay;
	Set_Dimensions(rect);
	if (center) {
		Offset = (Area.Width - Get_Line_Width(String)) / 2;
	}
}


/// <summary>
/// The text isn't copied, so keep it as long as the animation exists.
/// </summary>
/// <param name="start_delay">In 1/60 seconds.</param>
/// <param name="print_delay">1/60 seconds per character.</param>
MSPrintAnim::MSPrintAnim(char const * string, int x, int y, MSFont * font, Rect const & rect, int start_delay, int print_delay, bool fade_effect, bool center) :
	MSAnim(x, y, true),
	String(string),
	PrintDelay(print_delay),
	Font(font),
	LineStart(0),
	PrintedCharCount(start_delay),
	CompletionCount(0),
	FadeEffect(fade_effect),
	Transient(false),
	Centered(center),
	Offset(0)
{
	Timer = start_delay;
	Set_Dimensions(rect);
	if (center) {
		int width = 0;
		char const * str = String;
		int font_width = Font->Get_Font_Width();
		while (*str && *str != '\n') {
			width += Font->Get_Character_Width(UTF8::Decode(str));
		}
		Offset = (Area.Width - font_width - width) / 2;
	}
}


void MSPrintAnim::Set_Dimensions(Rect const & rect)
{
	if (rect.Is_Valid()) {
		Font->Get_String_Rect(String, Area);

		XPos += (rect.Width - Area.Width) / 2;
		YPos += (rect.Height - (rect.Height / Font->Get_Font_Height() * Font->Get_Font_Height())) / 2;

		Area.X += XPos;
		Area.Y += YPos;

		Area = Intersect(rect, Area);
		XPos += Font->Get_Font_Width() / 2;

	} else {
		Font->Get_String_Rect(String, Area);
		Area.X = XPos;
		Area.Y = YPos;
	}
}


/// <summary>
/// Replaces spaces with line breaks. Returns the width of the longest line. Every word has to be
/// shorter than a line.
/// </summary>
int MSPrintAnim::Word_Wrap(char * string, MSFont * font, int line_width)
{
	if (string == NULL || font == NULL || line_width <= font->Get_Font_Width()) {
		return(0);
	}

	line_width -= font->Get_Font_Width();
	int max_width = 0;
	char * char_ptr = string;

	while (*char_ptr) {
		int current_width = 0;

		while (current_width < line_width && *char_ptr != '\0' && *char_ptr != '\n') {
			int char_width = font->Get_Character_Width(UTF8::Decode(char_ptr));
			current_width += char_width;
		}

		if (current_width >= line_width) {
			while (*char_ptr != '\0' && *char_ptr != ' ' && *char_ptr != '\n' && char_ptr != string) {
				char_ptr = UTF8::Previous(string, char_ptr);
				current_width -= font->Get_Character_Width(UTF8::Peek(char_ptr));
			}
		}

		if (current_width > max_width) {
			max_width = current_width;
		}

		if (!*char_ptr) {
			break;
		}

		*char_ptr = '\n';
		char_ptr++;
	}

	return(max_width);
}


/// <summary>
/// Like the other version, but splits words that are longer than a line.
/// </summary>
/// <param name="length">The size of the buffer. The text can get longer.</param>
int MSPrintAnim::Word_Wrap(char * string, int length, MSFont * font, int line_width)
{
	char * char_ptr = string;
	int max_width = 0;
	if (string == NULL || font == NULL || line_width <= font->Get_Font_Width()) {
		return(0);
	}

	line_width -= font->Get_Font_Width();
	unsigned int blen = length - strlen(string) - 1;

	while (*char_ptr) {
		int current_width = 0;
		char *start_ptr = char_ptr;

		while (current_width < line_width && *char_ptr != '\0' && *char_ptr != '\n') {
			int char_width = font->Get_Character_Width(UTF8::Decode(char_ptr));
			current_width += char_width;
		}

		if (current_width >= line_width) {
			while (*char_ptr != '\0' && *char_ptr != ' ' && *char_ptr != '\n' && char_ptr != start_ptr) {
				char_ptr = UTF8::Previous(start_ptr, char_ptr);
				current_width -= font->Get_Character_Width(UTF8::Peek(char_ptr));
			}
		}

		if (char_ptr == start_ptr) {
			while (current_width < line_width && *char_ptr != '\0' && *char_ptr != ' ' && *char_ptr != '\n' && *char_ptr != '-') {
				int char_width = font->Get_Character_Width(UTF8::Decode(char_ptr));
				current_width += char_width;
			}

			if (current_width < line_width) {
				if (blen > 0) {
					blen--;
					char_ptr++;
					memmove(char_ptr + 1, char_ptr, strlen(char_ptr) + 1);
				}
			} else {
				char_ptr = UTF8::Previous(start_ptr, char_ptr);
				current_width -= font->Get_Character_Width(UTF8::Peek(char_ptr));
				if (blen > 0) {
					blen--;
					memmove(char_ptr + 1, char_ptr, strlen(char_ptr) + 1);
				} else {
					*(char_ptr + 1) = 0;
				}
			}
		}

		if (current_width > max_width) {
			max_width = current_width;
		}

		if (!*char_ptr) {
			break;
		}

		*char_ptr = '\n';
		char_ptr++;
	}

	return(max_width);
}


/// <summary>
/// Replaces the line break at the end of each page with a form feed. Returns how many were
/// replaced.
/// </summary>
int MSPrintAnim::Paginate(char * string, MSFont * font, int page_height)
{
	if (string != NULL && font != NULL && page_height >= font->Get_Font_Height()) {
		int overflow_count = 0;	// Count of height overflows
		int current_height = 0;	// Accumulated height
		char *str = string;
		if (str) {
			while (*str) {
				for (char c = *str; *str; c = *str) {
					if (c == '\n') {
						break;
					}
					str++;
				}

				if (*str == '\n') {
					current_height += font->Get_Font_Height();
					if (current_height >= page_height) {
						current_height = 0;
						overflow_count++;
						*str = '\f'; // Replace newline with form feed
					}
					str++;
				}
			}
		}
		return(overflow_count);
	}
	return(0);
}


bool MSPrintAnim::Advance(Surface * surface, Rect & rect)
{
	rect.Set(0, 0, 0, 0);

	if (Timer != 0) return(false);

	if (Active != true) return(false);

	Timer = PrintDelay;

	// The last characters need a few more calls to fade in.
	if (PrintedCharCount > strlen(String) && CompletionCount > 2) {
		return(!Transient);
	}

	if (FadeEffect == true) {
		surface->Blit_From(Area, *AlternateSurface, Area);
	}

	bool should_center = Centered;
	int x = XPos;
	int y = YPos;

	for (unsigned char_index = LineStart; char_index <= PrintedCharCount; ) {
		char const * cursor = String + char_index;
		char32_t ch = UTF8::Decode(cursor);
		unsigned next_index = (unsigned)(cursor - String);
		if (ch == '\0') {
			CompletionCount++;
			break;
		}

		if (should_center) {
			int font_width = Font->Get_Font_Width();
			int string_width = Get_Line_Width(String + char_index);
			Offset = (Area.Width - string_width - font_width) / 2;
			x += Offset;
			should_center = false;
		}

		if (ch == '\n') {
			should_center = Centered;
			x = XPos;
			y += Font->Get_Font_Height();

			// The area is full, so scroll by one line.
			if (y + Font->Get_Font_Height() - YPos > Area.Height) {
				int next_line_start = LineStart;
				while (String[next_line_start] && String[next_line_start] != '\n') {
					next_line_start++;
				}
				if (String[next_line_start] == '\n') {
					next_line_start++;
				}
				LineStart = next_line_start;
				break;
			}
		} else {
			Font->Draw_Character(surface, ch, x, y, (FadeEffect == false || PrintedCharCount - char_index >= 2) ? 2 : (PrintedCharCount - char_index), true);
			x += Font->Get_Character_Width(ch);
		}
		char_index = next_index;
	}

	rect = Area;
	PrintedCharCount++;

	return(false);
}


void MSPrintAnim::Redraw(Surface * surface, Rect const * rect)
{
	if (rect == NULL || Intersect(*rect, Area).Is_Valid()) {
		bool should_center = Centered;
		int x = XPos;
		int y = YPos;

		size_t printed = Get_Printed_Char_Count();
		unsigned end = std::min(printed, strlen(String));

		for (unsigned char_index = LineStart; char_index < end; ) {
			char const * cursor = String + char_index;
			char32_t ch = UTF8::Decode(cursor);
			if (ch == '\n') {
				should_center = Centered;
				x = XPos;
				y += Font->Get_Font_Height();
				if (y + Font->Get_Font_Height() >= surface->Get_Height()) {
					return;
				}
			} else {
				if (should_center) {
					int font_width = Font->Get_Font_Width();
					int string_width = Get_Line_Width(String + char_index);
					Offset = (Area.Width - string_width - font_width) / 2;
					x += Offset;
					should_center = false;
				}
				Font->Draw_Character(surface, ch, x, y, 2, true);
				x += Font->Get_Character_Width(ch);
			}
			char_index = (unsigned)(cursor - String);
		}
	}
}


bool MSWordAnim::Advance(Surface * surface, Rect & rect)
{
	if (Timer != 0 || Active != true) {
		rect.Set(0, 0, 0, 0);
		return(false);
	}

	Timer = PrintDelay;

	if (LineStart >= strlen(String)) {
		void const * sample = MFCD::Retrieve("BLEEP1.AUD");
		if (sample != NULL) {
			AudioEngine.Play_Sample(sample, AUDIO_GROUP_SFX, 64.0f / 255.0f, 10);
		}
		return(true);
	}

	if (FadeEffect == true && LineRect.Is_Valid()) {
		surface->Blit_From(LineRect, *AlternateSurface, LineRect);
	}

	int x = XPos;

	if (Centered) {
		x += Offset;
	}

	char const * cursor = String + LineStart;
	char32_t character = UTF8::Decode(cursor);
	while (character != '\n' && character != '\0') {
		Font->Draw_Character(surface, character, x, LineYPos, PrintedCharCount, false);
		x += Font->Get_Character_Width(character);
		character = UTF8::Decode(cursor);
	}

	rect.Set(Area.X, LineYPos, Area.Width, Font->Get_Font_Height());

	if (PrintedCharCount == 2) {
		LineRect.Set(0, 0, 0, 0);
		LineStart = (unsigned)(cursor - String);
		if (character == '\n') {
			void const * sample = MFCD::Retrieve("BLEEP1.AUD");
			if (sample != NULL) {
				AudioEngine.Play_Sample(sample, AUDIO_GROUP_SFX, 64.0f / 255.0f, 10);
			}
			LineYPos += Font->Get_Font_Height();
		}
	} else {
		LineRect = rect;
	}

	if (FadeEffect == true) {
		PrintedCharCount++;
		if (PrintedCharCount > 2) {
			PrintedCharCount = 0;
		}
		return(false);
	}

	return(false);
}


Rect MSPrintAnim::Get_Rect(void) const
{
	return(Area);
}


/// <summary>
/// Pass true to keep the text after it has been printed.
/// </summary>
void MSPrintAnim::Set_Transient(bool transient)
{
	if (transient != Transient) {
		Transient = transient;
	}
}


bool MSPrintAnim::Has_Finished(void) const
{
	return(Transient && PrintedCharCount > strlen(this->String) && CompletionCount > 2);
}


int MSPrintAnim::Get_Line_Width(char const * str) const
{
	int width = 0;
	while (*str && *str != '\n') {
		width += Font->Get_Character_Width(UTF8::Decode(str));
	}
	return(width);
}


void MSWordAnim::Redraw(Surface * surface, Rect const * rect)
{
	if (rect == NULL || Intersect(*rect, Area).Is_Valid()) {
		int x = XPos;
		int y = YPos;

		unsigned end = LineStart;

		for (unsigned char_index = 0; char_index < end; ) {
			char const * cursor = String + char_index;
			char32_t ch = UTF8::Decode(cursor);
			if (ch == '\n') {
				x = XPos;
				y += Font->Get_Font_Height();
				if (y + Font->Get_Font_Height() >= surface->Get_Height()) {
					return;
				}
			} else {
				Font->Draw_Character(surface, ch, x, y, 2, true);
				x += Font->Get_Character_Width(ch);
			}
			char_index = (unsigned)(cursor - String);
		}
	}
}


MSPCXAnim::MSPCXAnim(const char * name, MS_ANIM_LIST * vector, bool transient) :
	MSAnim(0, 0, false),
	TargetSurface(AlternateSurface),
	Anims(vector),
	Image(NULL),
	Transient(transient),
	Drawn(false),
	Area(0, 0, 0, 0)
{
	char buffer[64];

	Active = true;

	if (name != NULL) {
		strcpy(buffer, name);
		char * token = strtok(buffer, ".");
		if (token != NULL) {
			strcat(token, ".PCX");
			CCFileClass file(buffer);
			if (file.Is_Available()) {
				Image = Read_PCX_File(file);
				if (Image != NULL) {
					Area = Image->Get_Rect();
					Rect surface_rect = TargetSurface->Get_Rect();
					Area.X += (surface_rect.Width - Area.Width) / 2;
					Area.Y += (surface_rect.Height - Area.Height) / 2;
				}
			}
		}
	}
}


MSPCXAnim::MSPCXAnim(const char * name, MS_ANIM_LIST * vector, const Point2D & position, bool transient) :
	MSAnim(0, 0, false),
	TargetSurface(AlternateSurface),
	Anims(vector),
	Image(NULL),
	Transient(transient),
	Drawn(false),
	Area(0, 0, 0, 0)
{
	char buffer[64];

	Active = true;

	if (name != NULL) {
		strcpy(buffer, name);
		char * token = strtok(buffer, ".");
		if (token != NULL) {
			strcat(token, ".PCX");
			CCFileClass file(buffer);
			if (file.Is_Available()) {
				Image = Read_PCX_File(file);
				if (Image != NULL) {
					Area = Image->Get_Rect();
					Area.X = position.X;
					Area.Y = position.Y;
					TargetSurface->Get_Rect();
				}
			}
		}
	}
}


MSPCXAnim::~MSPCXAnim(void)
{
	if (Image) {
		delete Image;
	}
}


bool MSPCXAnim::Advance(Surface * surface, Rect & rect)
{
	if (!Drawn) {
		if (Active) {
			if (Image != NULL) {
				TargetSurface->Blit_From(Area, *Image, Image->Get_Rect());
				Redraw(surface);

				Rect rect2 = Area;
				rect = rect2;

				int my_id = Anims->ID(this);
				for (int i = 0; i < Anims->Count(); i++) {
					if (i != my_id) {
						(*Anims)[i]->Redraw(surface, &rect2);
					}
				}
			}
			Drawn = true;
		}
	}

	return(Drawn && !Transient);
}


void MSPCXAnim::Redraw(Surface * surface, const Rect * rect)
{
	if (Image != NULL && !Drawn && Active) {
		if (rect == NULL || Intersect(*rect, Area).Is_Valid()) {
			surface->Blit_From(Area, *Image, Image->Get_Rect());
		}
	}
}


void MSPCXAnim::Restore(const Rect & rect)
{
	if (Image != NULL && Active) {
		TargetSurface->Blit_From(Area, *Image, Image->Get_Rect());
	}
}


Rect MSPCXAnim::Get_Rect(void) const
{
	return(Area);
}


bool MSPCXAnim::Has_Finished(void) const
{
	return(Drawn);
}
