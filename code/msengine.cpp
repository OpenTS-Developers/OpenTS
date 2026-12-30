/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "msengine.h"

#include "_surface.h"
#include "conquer.h"
#include "dbgprint.h"
#include "audio/audioengine.h"
#include "globals.h"
#include "goptions.h"
#include "video.h"
#include "msanim.h"
#include "msgloop.h"
#include "mssfx.h"
#include "rect.h"
#include "surface.h"
#include "win.h"

#include "color.hh"

#include <algorithm>
#include <chrono>
#include <climits>
#include <thread>


MSEngine::MSEngine(void)
{
	RectCount = 0;

	Rects.Resize(20);
	Anims.Clear();
	Sounds.Clear();
}


MSEngine::~MSEngine(void)
{
	int index;

	for (index = 0; index < Sounds.Count(); index++) {
		delete Sounds[index];
	}
	Sounds.Clear();

	for (index = 0; index < Anims.Count(); index++) {
		delete Anims[index];
	}
	Anims.Clear();

	Rects.Clear();
}


static bool _RebuildFromAlternate = false;


/// <summary>
/// The engine deletes the animation when it ends, or in its destructor. Returns its index, or -1.
/// </summary>
int MSEngine::Add_Animation(MSAnim * anim)
{
	if (anim != NULL) {
		if (Anims.Add(anim)) {
			return(Anims.ID(anim));
		}
	}
	return(-1);
}


void MSEngine::Replace_Anim(MSAnim * new_anim, MSAnim * old_anim)
{
	Anims.Insert_After(Anims.ID(old_anim), new_anim);
	Remove_Anim(old_anim);
}


void MSEngine::Remove_Anim(MSAnim * anim)
{
	if (anim) {
		if (Anims.ID(anim) != -1) {
			Anims.Delete(anim);
			if (anim) {
				delete anim;
			}
		}
	}
}


/// <summary>
/// Returns when the animation has finished or was deleted. There is no timeout: delay is only
/// compared with 0.
/// </summary>
void MSEngine::Wait_For_Anim(MSAnim * anim, unsigned delay)
{
	CDTimerClass<SystemTimerClass> timer = delay;

	while (true) {
		int id = Anims.ID(anim);
		if (id == -1) {
			break;
		}

		if (Anims[id]->Has_Finished()) {
			break;
		}

		if (delay <= 0) {
			break;
		}

		Wait_Delay(1);
	}
}


/// <summary>
/// Call this after you have shown or hidden an animation or changed AlternateSurface.
/// </summary>
void MSEngine::Restore_And_Advance(void)
{
	_RebuildFromAlternate = true;
	Advance(HiddenSurface);
}


void MSEngine::Advance(Surface * surface)
{
	if (_RebuildFromAlternate == true) {
		_RebuildFromAlternate = false;
		surface->Fill(TBLACK);
		Rect rect = AlternateSurface->Get_Rect();
		rect.X = (surface->Get_Width() - rect.Width) / 2;
		rect.Y = (surface->Get_Height() - rect.Height) / 2;
		surface->Blit_From(AlternateSurface->Get_Rect(), *AlternateSurface, rect);
		for (int i = 0; i < Anims.Count(); i++) {
			Anims[i]->Redraw(surface);
		}
		RectCount = 0;
		Add_Update_Rect(surface->Get_Rect());
		Do_Custom_Draw(surface);
	}

	for (int i = 0; i < Anims.Count(); i++) {
		Rect rect;
		if (Anims[i]->Advance(surface, rect) == true) {
			delete Anims[i];
			Anims.Delete_Index(i);
		}
		Add_Update_Rect(rect);
	}
}


inline bool Overlaps(Rect const & rect1, Rect const & rect2)
{
	bool overlapping = false;
	if (rect1.X < rect2.X) {
		if (rect1.X + rect1.Width >= rect2.X) {
			overlapping = true;
		}
	} else {
		if (rect2.X + rect2.Width >= rect1.X) {
			overlapping = true;
		}
	}

	if (rect1.Y < rect2.Y) {
		if (rect1.Y + rect1.Height < rect2.Y) {
			overlapping = false;
		}
	} else {
		if (rect2.Y + rect2.Height < rect1.Y) {
			overlapping = false;
		}
	}
	return(overlapping);
}


void MSEngine::Add_Update_Rect(Rect const & rect)
{
	int index;

	if (!rect.Is_Valid()) return;

	for (index = 0; index < RectCount; index++) {
		Rect & update_rect = Rects[index];
		if (Overlaps(rect, update_rect) == true) {
			int rect_right = rect.X + rect.Width;
			int rect_bottom = rect.Y + rect.Height;
			int i_rect_right = update_rect.X + update_rect.Width;
			int i_rect_bottom = update_rect.Y + update_rect.Height;

			Rect new_rect;
			new_rect.X = std::min(rect.X, update_rect.X);
			new_rect.Y = std::min(rect.Y, update_rect.Y);
			new_rect.Width = rect_right > i_rect_right ? rect_right - new_rect.X : i_rect_right - new_rect.X;
			new_rect.Height = rect_bottom > i_rect_bottom ? rect_bottom - new_rect.Y : i_rect_bottom - new_rect.Y;

			RectCount--;
			for (; index < RectCount; index++) {
				Rects[index] = Rects[index + 1];
			}

			Add_Update_Rect(new_rect);
			return;
		}
	}

	if (RectCount < Rects.Length()) {
		Rects[RectCount] = rect;
		RectCount++;
		return;
	}

	// All rectangles are in use, so merge it with the one that gives the smallest result.
	unsigned min_size = UINT_MAX;
	Rect min_rect(0, 0, 0, 0);
	int min_id = 0;

	for (index = 0; index < RectCount; index++) {
		Rect union_rect;

		int i_rect_left = Rects[index].X;
		int i_rect_width = Rects[index].Width;
		int i_rect_right = i_rect_left + i_rect_width;
		int i_rect_top = Rects[index].Y;
		int i_rect_height = Rects[index].Height;
		int i_rect_bottom = i_rect_top + i_rect_height;

		int union_x = std::min(rect.X, i_rect_left);
		int union_y = std::min(rect.Y, i_rect_top);
		int union_width = std::max(rect.X + rect.Width, i_rect_right);
		int union_height = i_rect_bottom;
		union_rect.Width = union_width - union_x;
		union_height = std::max(rect.Y + rect.Height, union_height);
		union_height -= union_y;
		union_rect.Height = union_height;
		union_width = union_rect.Width;
		union_height *= union_width;

		if ((unsigned)union_height < min_size) {
			min_size = union_height;
			min_id = index;
			min_rect.Set(union_x, union_y, union_width, union_rect.Height);
		}
	}

	Rects[min_id] = min_rect;
}


void MSEngine::Blit_All(Surface * surface)
{
	if (RectCount > 0) {

		for (int i = 0; i < RectCount; i++) {
			VisibleSurface->Blit_From(Rects[i], *surface, Rects[i]);
		}

		RectCount = 0;

		Video_Present_If_Dirty();
	}
}


void MSEngine::Blit_Rect(Surface * surface, Rect const & rect)
{
	if (rect.Is_Valid()) {

		VisibleSurface->Blit_From(rect, *surface, rect);

		Video_Present_If_Dirty();
	}
}


/// <summary>
/// The animations continue while this waits.
/// </summary>
/// <param name="delay">In 1/60 seconds, at least 1.</param>
void MSEngine::Wait_Delay(int delay)
{
	CDTimerClass<SystemTimerClass> timer = 1;

	do {
		do {
			Call_Back();
			Process_Idle();
			Advance(HiddenSurface);
			Blit_All(HiddenSurface);
			Windows_Message_Handler();

			if (!GameInFocus) {
				timer.Stop();
				Wait_For_Focus();
				timer.Start();
			}

			std::this_thread::yield();

		} while (timer.Value() > 0);

		timer = 1;
		delay--;

	} while (delay != 0);
}


void MSEngine::Wait_For_Focus(void)
{
	int index;

	if (GameInFocus != true) {

		DebugString("MSEngine - Pausing animations\n");
		for (index = 0; index < Anims.Count(); index++) {
			Anims[index]->Pause();
		}

		while (!GameInFocus) {
			DebugString("MSEngine - Sleeping\n");
			std::this_thread::sleep_for(std::chrono::milliseconds(500));
			Windows_Message_Handler();
		}

		DebugString("MSEngine - Resuming animations\n");
		for (index = 0; index < Anims.Count(); index++) {
			Anims[index]->Resume();
		}
	}
}


bool MSEngine::Add_Sound_Effect(char const * name, char const * file_name)
{
	if (name == NULL || file_name == NULL) {
		return(false);
	}

	if (Sounds.Add(new MSSfx(name, file_name))) {
		return(true);
	}

	return(false);
}


void MSEngine::Play_Sound_Effect(char const * name, int volume)
{
	if (name == NULL || !AudioEngine.Is_Available()) {
		return;
	}

	for (int i = 0; i < Sounds.Count(); i++) {
		MSSfx * sfx = Sounds[i];
		if (stricmp(name, sfx->Get_Name()) == 0) {
			sfx->Play(volume);
			break;
		}
	}
}


void MSEngine::Restore_Anims(Rect const & rect)
{
	for (int i = 0; i < Anims.Count(); i++) {
		Anims[i]->Restore(rect);
	}
}
