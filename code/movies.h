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

#include "theme.hh"

#include <memory>

class VQAClass;
class Surface;
struct VQHandle;
template<class T> class DynamicVectorClass;

void * Movie_Lock_Surface(void);
bool Movie_Unlock_Surface(void);
void Movie_Blit_To_Screen(void);
VQHandle * Movie_Create(char const * name, Surface * surface, Rect initial_rect, Rect stretch_rect, int volume, bool fullscreen);
VQHandle * Movie_Create_Offscreen(char const * name, int bytes_per_pixel, int volume);
void Movie_Destroy(VQHandle * handle);
void Movie_Play(VQHandle *movie, bool hide_mouse, ThemeType theme, bool user_break_not_allowed);
bool Movie_Advance_Frame(VQHandle * handle, bool &finished);
bool Movie_Is_Playing(void);
void Movie_Pause(VQHandle * handle);
void Movie_Resume(VQHandle * handle);
void Movie_Queue_Ingame(VQHandle * handle);
void Movie_Update_Visible_Surface(void);


struct VQHandle
{
	VQHandle(void);
	~VQHandle(void);

	VQAClass *VQA;

	Surface * DrawSurface;

	std::unique_ptr<Surface> OwnedSurface;	// DrawSurface points to it if the movie has a surface to itself.

	bool HasFrame;

	// The loop settings are only used with OPTION_USE_LOOPS. PlayMode 1 loops inside the file, 2
	// plays it again from StartFrame.
	int PlayMode;

	int StartFrame;
	int EndFrame;	// Negative for the last frame.

	int LoopMode;	// 0 uses LoopID, other values StartFrame and EndFrame.

	int Iterations;	// If this is negative, the movie repeats until the player skips it.

	int LoopID;

	Rect InitialRect;
	Rect StretchRect;

	bool IsInitialized;

};


extern VQHandle *CurrentVQ;

extern DynamicVectorClass<VQHandle *> IngameVQ;
