/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "movies.h"

#include "_map.h"
#include "_surface.h"
#include "audio/audioengine.h"
#include "bsurface.h"
#include "dsurface.h"
#include "movieskip.h"
#include "surface.h"
#include "theme.h"
#include "vqa.h"
#include "vqoption.h"
#include "win.h"
#include "video.h"


DynamicVectorClass<char const *> Movies;

VQHandle *CurrentVQ = NULL;
int MovieInt1 = 0;


void * Movie_Lock_Surface(void)
{
	Surface *surf = CurrentVQ->DrawSurface;
	void *buffptr = surf->Lock();
	VQAClass * vqa = CurrentVQ->VQA;

	vqa->Set_Draw_Buffer(0,
		surf->Stride() / surf->Bytes_Per_Pixel(),
		surf->Get_Height(),
		CurrentVQ->InitialRect.X,
		CurrentVQ->InitialRect.Y
	);

	return(buffptr);
}


bool Movie_Unlock_Surface(void)
{
	return(CurrentVQ->DrawSurface->Unlock());
}


void Movie_Blit_To_Screen(void)
{
	if (!Get_Option(OPTION_NO_BUFFER)) {
		Rect area;
		area.Set(CurrentVQ->StretchRect.X, CurrentVQ->StretchRect.Y,
			CurrentVQ->StretchRect.Width, CurrentVQ->StretchRect.Height);

		VisibleSurface->Blit_From(
			area,
			*CurrentVQ->DrawSurface,
			CurrentVQ->InitialRect
		);

		MovieSkip::Draw_Overlay(*VisibleSurface, area);
		Video_Present_If_Dirty();
	}
}


static VQHandle * Open_Movie(char const * name, int volume, bool fullscreen)
{
	if (!CCFileClass(name).Is_Available()) {
		return(NULL);
	}

	VQHandle * handle = new VQHandle;
	int flags = 0;

	if (!AudioEngine.Is_Available()) {
		Set_Option(OPTION_NO_AUDIO);
	}

	if (Get_Option(OPTION_PLAY_FROM_MIXFILE)) {
		flags |= VQACF_PLAY_FROM_MIXFILE;
	}

	if (MovieInt1 == 1) {
		flags |= VQACF_2;
	}

	VQA_SURF_DRAW_CALLBACK callback = NULL;
	if (fullscreen == true) {
		callback = Movie_Blit_To_Screen;
	}

	handle->VQA = new VQAClass(name, flags, Movie_Lock_Surface, Movie_Unlock_Surface, callback, MovieSkip::Idle);
	handle->VQA->Set_VQA_Volume(volume);

	if (!handle->VQA->Open_And_Load_Buffers()) {
		delete handle;
		return(NULL);
	}
	return(handle);
}


static void Bind_Movie_Surface(VQHandle * handle, Surface * surface, Rect initial_rect, Rect stretch_rect)
{
	int width = handle->VQA->Get_VQA_Width();
	int height = handle->VQA->Get_VQA_Height();
	int cmode = handle->VQA->Get_Desired_Color_Mode();

	if (cmode == 4) {
		cmode = 1;
	}

	if (initial_rect == Rect(0,0,0,0)) {
		initial_rect = Rect(Point2D(0, 0), width, height);
	}

	if (stretch_rect == Rect(0,0,0,0)) {
		stretch_rect.Set((surface->Get_Width() - width) / 2, (surface->Get_Height() - height) / 2, width, height);
	}

	Rect irect1(0, 0, width, height);
	Rect irect2(0, 0, surface->Get_Width(), surface->Get_Height());

	handle->InitialRect = Intersect(initial_rect, irect1);
	handle->StretchRect = Intersect(stretch_rect, irect2);

	if (cmode == 1 || cmode == 4) {
		handle->VQA->Set_Primary_Color_Mode(DSurface::Get_Primary_Color_Mode());
	}

	handle->DrawSurface = surface;
	handle->VQA->Set_Draw_Buffer(NULL, surface->Stride() / surface->Bytes_Per_Pixel(), surface->Get_Height());
	handle->IsInitialized = true;
}


VQHandle * Movie_Create(char const * name, Surface * surface, Rect initial_rect, Rect stretch_rect, int volume, bool fullscreen)
{
	VQHandle * handle = Open_Movie(name, volume, fullscreen);
	if (handle != NULL) {
		Bind_Movie_Surface(handle, surface, initial_rect, stretch_rect);
	}
	return(handle);
}


VQHandle * Movie_Create_Offscreen(char const * name, int bytes_per_pixel, int volume)
{
	VQHandle * handle = Open_Movie(name, volume, false);
	if (handle != NULL) {
		long long const size = (long long)handle->VQA->Get_VQA_Width() * handle->VQA->Get_VQA_Height() * bytes_per_pixel;
		if (size <= 0 || size > INT_MAX) {
			Movie_Destroy(handle);
			delete handle;
			return(NULL);
		}
		handle->OwnedSurface = std::make_unique<BSurface>(handle->VQA->Get_VQA_Width(), handle->VQA->Get_VQA_Height(), bytes_per_pixel);
		handle->OwnedSurface->Fill(0);
		Bind_Movie_Surface(handle, handle->OwnedSurface.get(), Rect(0,0,0,0), Rect(0,0,0,0));
	}
	return(handle);
}


void Movie_Destroy(VQHandle * handle)
{
	if (handle != NULL) {
		if (handle->VQA != NULL) {
			handle->VQA->Close_And_Free_VQA();
			delete handle->VQA;
			handle->VQA = NULL;
		}
		handle->DrawSurface = NULL;
		handle->OwnedSurface.reset();
		handle->HasFrame = false;
		handle->IsInitialized = false;
	}
}


/// <summary>
/// Returns when the movie is over. Does nothing if another movie is playing.
/// </summary>
void Movie_Play(VQHandle *movie, bool hide_mouse, ThemeType theme, bool user_break_not_allowed)
{
	if (CurrentVQ == NULL) {
		movie->IsInitialized = true;
		CurrentVQ = movie;
		int start_frame = 0;
		int end_frame = -1;
		int iterations = 0;
		if (Get_Option(OPTION_USE_LOOPS)) {
			start_frame = movie->StartFrame;
			if (movie->EndFrame >= 0) {
				end_frame = movie->EndFrame;
			}
			iterations = movie->Iterations;
			if (movie->PlayMode == 1) {
				if (movie->LoopMode == 0) {
					movie->VQA->Set_Loop(movie->LoopID, movie->Iterations);
				} else {
					movie->VQA->Set_Loop(start_frame, end_frame, movie->Iterations);
				}
			}
		}

		if (hide_mouse) {
			Hide_Mouse();
		}

		if (theme != THEME_NONE) {
			Theme.Queue_Song(theme);
		}

		while (true) {
			if (movie->PlayMode == 2 || start_frame != 0) {
				movie->VQA->Seek_To_Frame(start_frame);
			}
			int ret = movie->VQA->Play_VQA(end_frame, user_break_not_allowed);
			if (movie->PlayMode == 1) {
				iterations = 0;
			}
			movie->VQA->Reset_VQA();
			// The player skipped the movie.
			if (ret == 1) {
				break;
			}
			if (iterations > 0) {
				iterations--;
			}
			if (iterations == 0) {
				break;
			}
		}

		if (hide_mouse) {
			Show_Mouse();
		}

		CurrentVQ = NULL;
	}
}


/// <summary>
/// Returns true if there is a new frame. While another movie is playing, it always returns false.
/// </summary>
bool Movie_Advance_Frame(VQHandle * handle, bool &finished)
{
	if (CurrentVQ != NULL) {
		return(false);
	}
	CurrentVQ = handle;
	bool res = handle->VQA->Advance_Frame(finished);
	CurrentVQ = NULL;
	if (res) {
		handle->HasFrame = true;
	}
	return(res);
}


bool Movie_Is_Playing(void)
{
	return(CurrentVQ != NULL);
}


void Movie_Pause(VQHandle * handle)
{
	if (handle != NULL) {
		if (handle->VQA != NULL) {
			handle->VQA->Pause_VQA();
		}
	}
}


void Movie_Resume(VQHandle * handle)
{
	if (handle != NULL) {
		if (handle->VQA != NULL) {
			handle->VQA->Resume_VQA();
		}
	}
}


void Movie_Queue_Ingame(VQHandle * handle)
{
	if (handle != NULL && handle->VQA != NULL) {
		IngameVQ.Add(handle);
	}
}


void Movie_Update_Visible_Surface(void)
{
	if (CurrentVQ != NULL) {
		AlternateSurface->Fill(0);
		Update_Visible_Surface(AlternateSurface);
		Movie_Blit_To_Screen();
	}
}


VQHandle::VQHandle(void) :
	VQA(NULL),
	DrawSurface(NULL),
	OwnedSurface(),
	HasFrame(false),
	PlayMode(0),
	StartFrame(0),
	EndFrame(0),
	LoopMode(0),
	Iterations(1),
	LoopID(0),
	InitialRect(0,0,0,0),
	StretchRect(0,0,0,0),
	IsInitialized(false)
{
}


VQHandle::~VQHandle(void)
{
	if (VQA != NULL) {
		VQA->Close_And_Free_VQA();
		if (VQA != NULL) {
			delete VQA;
		}
	}
}
