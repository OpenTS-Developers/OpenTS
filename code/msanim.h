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
#include "stimer.h"
#include "timer.h"
#include "vector.h"

#include "draw.hh"

class ConvertClass;
class MSFont;
class MSAnim;
class Surface;
class BSurface;
class ShapeSet;
struct VQHandle;

typedef DynamicVectorClass<MSAnim *> MS_ANIM_LIST;

class MSAnim
{
	public:
		MSAnim(int x=0, int y=0, bool active=true) : XPos(x), YPos(y), Active(active) {}
		virtual ~MSAnim(void);

		virtual void Set_Active(bool active) { Active=active; }

		virtual void Pause(void) { Timer.Stop(); }
		virtual void Resume(void) { Timer.Start(); }

		// Draws the next frame when it is due and sets rect to the area that changed. If this
		// returns true, the engine deletes the animation.
		virtual bool Advance(Surface * surface, Rect & rect) = 0;

		// Draws the current frame again if it touches rect. NULL means always.
		virtual void Redraw(Surface * surface, Rect const * rect=NULL) = 0;

		virtual Rect Get_Rect(void) const = 0;

		virtual bool Has_Finished(void) const { return(false); }

		// Draws it to AlternateSurface, the background of all animations.
		virtual void Restore(Rect const & rect) { }

	protected:
		int XPos;
		int YPos;

		bool Active;

		CDTimerClass<SystemTimerClass> Timer;
};


class MSShapeAnim : public MSAnim
{
	public:
		MSShapeAnim(char const * name, int x, int y, ConvertClass * drawer, int rate, bool loop=true, ShapeFlags_Type flags=SHAPE_NORMAL);
		virtual ~MSShapeAnim(void) override;

		virtual bool Advance(Surface * surface, Rect & rect) override;
		virtual void Redraw(Surface * surface, Rect const * rect=NULL) override;
		virtual Rect Get_Rect(void) const override;

		void Set_Frame(unsigned frame);
		void Set_Start_Frame(unsigned frame);
		void Set_Stop_Frame(unsigned frame);

	protected:
		Rect Frame_Rect(int frame) const;

		ShapeSet * Shape;

		ConvertClass * Drawer;

		int Rate;	// 1/60 seconds per frame.

		unsigned CurFrame;

		unsigned StartFrame;

		unsigned StopFrame;

		bool Loop;

		ShapeFlags_Type ShapeFlags;

		bool AllocLoaded;	// Shape isn't from a cached MIX file, so we delete it.
};


class MSFadeAnim : public MSShapeAnim
{
	public:
		MSFadeAnim(char const * name, int x, int y, ConvertClass * drawer, int rate, ShapeFlags_Type flags, MS_ANIM_LIST * vector);
		virtual ~MSFadeAnim(void) override {}

		virtual bool Advance(Surface * surface, Rect & rect) override;
		virtual void Redraw(Surface * surface, Rect const * rect=NULL) override;

	protected:
		MS_ANIM_LIST * Anims;	// All animations of the engine. Those that overlap are drawn again.
};


class MSOverlayAnim : public MSFadeAnim
{
	public:
		MSOverlayAnim(char const * name, int x, int y, ConvertClass * drawer, int rate, MS_ANIM_LIST * vector, bool persistent=false, unsigned frame=0);
		virtual ~MSOverlayAnim(void) override;

		virtual bool Advance(Surface * surface, Rect & rect) override;
		virtual void Redraw(Surface * surface, Rect const * rect=NULL) override;
		virtual bool Has_Finished(void) const override;
		virtual void Restore(Rect const & rect) override;

		void Restart(void);
		void Set_Frame(int frame);

	protected:
		bool Persistent;	// Stays after it has faded in.

		int Frame;	// The frame of the shape. -1 draws nothing. CurFrame is the stage of the fading here.
};


class MSVQAnim : public MSAnim
{
	public:
		MSVQAnim(char const * name, Surface * surface, MS_ANIM_LIST * vector, bool persistent=false);
		virtual ~MSVQAnim(void) override;

		virtual bool Advance(Surface * surface, Rect & rect) override;
		virtual void Redraw(Surface * surface, Rect const * rect=NULL) override;
		virtual Rect Get_Rect(void) const override;
		virtual bool Has_Finished(void) const override;
		virtual void Restore(Rect const & rect) override;

	protected:
		VQHandle * Movie;

		Surface * TargetSurface;

		MS_ANIM_LIST * Anims;

		Surface * Background;	// Replaces the movie when it ends. Can be NULL.

		bool Persistent;

		bool Done;
};


class MSPrintAnim : public MSAnim
{
	public:
		MSPrintAnim(int text, int x, int y, MSFont * font, Rect const & rect=RECT_NONE, int start_delay=0, int print_delay=4, bool fade_effect=true, bool center=false);
		MSPrintAnim(char const * text, int x, int y, MSFont * font, Rect const & rect=RECT_NONE, int start_delay=0, int print_delay=4, bool fade_effect=true, bool center=false);
		virtual ~MSPrintAnim(void) override {}

		virtual bool Advance(Surface * surface, Rect & rect) override;
		virtual void Redraw(Surface * surface, Rect const * rect=NULL) override;
		virtual Rect Get_Rect(void) const override;
		virtual bool Has_Finished(void) const override;

		void Set_Transient(bool transient);
		static int Word_Wrap(char * string, MSFont * font, int line_width);
		static int Word_Wrap(char * string, int length, MSFont * font, int line_width);
		static int Paginate(char * string, MSFont * font, int page_height);

	protected:
		void Set_Dimensions(Rect const & rect);
		int Get_Line_Width(char const * str) const;
		int Get_Printed_Char_Count(void) const { return(PrintedCharCount); }

	protected:
		char const * String;	// Not copied.

		unsigned LineStart;	// First visible byte. Moves on when the text has to scroll.

		unsigned PrintedCharCount;	// In bytes. For MSWordAnim, the stage of the fading.

		unsigned CompletionCount;	// Calls of Advance since the end was reached.

		int PrintDelay;	// In 1/60 seconds.

		bool FadeEffect;

		MSFont * Font;

		Rect Area;

		bool Transient;	// Stays after it has finished, despite the name.

		bool Centered;

		int Offset;
};


class MSWordAnim : public MSPrintAnim
{
	public:
		MSWordAnim(int text, int x, int y, MSFont * font, Rect const & rect=RECT_NONE, int start_delay=0, int print_delay=4, bool fade_effect=true, bool center=false) :
			MSPrintAnim(text, x, y, font, rect, start_delay, print_delay, fade_effect, center), LineYPos(YPos)
		{
			LineRect.Set(0, 0, 0, 0);
		}

		MSWordAnim(char const * text, int x, int y, MSFont * font, Rect const & rect=RECT_NONE, int start_delay=0, int print_delay=4, bool fade_effect=true, bool center=false) :
			MSPrintAnim(text, x, y, font, rect, start_delay, print_delay, fade_effect, center), LineYPos(YPos)
		{
			LineRect.Set(0, 0, 0, 0);
		}

		virtual ~MSWordAnim(void) override {}

		virtual bool Advance(Surface * surface, Rect & rect) override;
		virtual void Redraw(Surface * surface, Rect const * rect=NULL) override;

	protected:
		int LineYPos;

		Rect LineRect;
};


class MSPCXAnim : public MSAnim
{
	public:
		MSPCXAnim(char const * name, MS_ANIM_LIST * vector, bool transient=true);
		MSPCXAnim(char const * name, MS_ANIM_LIST * vector, Point2D const & position, bool transient=true);
		virtual ~MSPCXAnim(void) override;

		virtual bool Advance(Surface * surface, Rect & rect) override;
		virtual void Redraw(Surface * surface, Rect const * rect=NULL) override;
		virtual Rect Get_Rect(void) const override;
		virtual bool Has_Finished(void) const override;
		virtual void Restore(Rect const & rect) override;

	public:
		Surface * TargetSurface;

		MS_ANIM_LIST * Anims;

		Surface * Image;

		bool Transient;	// Stays after it was drawn, despite the name.

		bool Drawn;

		Rect Area;
};


ConvertClass * Create_Drawer(char const * palette_name);
