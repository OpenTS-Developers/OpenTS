/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/


#include "always.h"

#include "mappicture.h"

#include "_logic.h"
#include "_map.h"
#include "_rect.h"
#include "_surface.h"
#include "_tactica.h"
#include "ccfile.h"
#include "ccini.h"
#include "dbgprint.h"
#include "dsurface.h"
#include "globals.h"
#include "house.h"
#include "init.h"
#include "launch/gamelaunch.h"
#include "light.h"
#include "logic.h"
#include "png.h"
#include "queue.h"
#include "rawfile.h"
#include "scenario.h"
#include "session.h"
#include "sidebar.h"
#include "tactical.h"
#include "tracker.h"

#include <cstdint>
#include <string>


namespace MapPicture
{
	namespace {

		// Multiplayer maps can have a Player too, so check that it is one of the houses of the map.
		bool Is_Campaign_Map(CCINIClass & ini)
		{
			if (ini.Get_Bool("Basic", "MultiplayerOnly", false)) {
				return(false);
			}

			char player[64];
			ini.Get_String("Basic", "Player", "", player, sizeof(player));
			if (player[0] == '\0' || stricmp(player, "Neutral") == 0 || stricmp(player, "Special") == 0) {
				return(false);
			}

			int const count = ini.Entry_Count("Houses");
			for (int index = 0; index < count; index++) {
				char house[64];
				ini.Get_String("Houses", ini.Get_Entry("Houses", index), "", house, sizeof(house));
				if (stricmp(house, player) == 0) {
					return(true);
				}
			}

			return(false);
		}


		// The simulation steps of Main_Loop. If you change one, change the other too.
		void Run_Logic_Frame(void)
		{
			DisplayClass::Layer[LAYER_GROUND].Sort();
			Logic.AI();
			Queue_AI();
			Frame++;
			Process_Deferred_Deletion();
		}


		bool Draw_And_Write(std::string const & output, std::string & fault)
		{
			Rect const & local = Map.LocalRect;

			// The size that Tactical uses for its scroll limits, so the whole playable area is
			// visible.
			Rect const view(0, 0, ISO_TILE_PIXEL_W * local.Width, ISO_TILE_PIXEL_H * (2 * local.Height + 9) / 2);
			if (!view.Is_Valid()) {
				return(Launch::Fault(fault, "The map's LocalSize %d,%d,%d,%d leaves nothing to draw.", local.X, local.Y, local.Width, local.Height));
			}

			Rect const sidebar(0, 0, SidebarClass::SIDE_WIDTH, VisibleRect.Height);
			if (!Allocate_Surfaces(VisibleRect, view, view, sidebar) || CompositeSurface == NULL || TileSurface == NULL || ((DSurface *)CompositeSurface)->Get_Buffer() == NULL || ((DSurface *)TileSurface)->Get_Buffer() == NULL) {
				return(Launch::Fault(fault, "No %dx%d drawing surface could be allocated.", view.Width, view.Height));
			}

			Map.Set_View_Dimensions(view);

			// These areas are from the logic frames, which used a different view.
			TacticalMap->Reset_Dirty_Rectangles();

			LogicalSurface = CompositeSurface;
			TacticalMap->Render(*CompositeSurface, true, DRAW_PASS_FULL);

			DSurface const * surface = (DSurface const *)CompositeSurface;
			unsigned short const * pixels = (unsigned short const *)surface->Get_Buffer();

			RawFileClass file(output.c_str());
			if (!Write_PNG_File(file, view.Width, view.Height, surface->Stride(), pixels)) {
				file.Delete();
				return(Launch::Fault(fault, "Couldn't write %s.", output.c_str()));
			}

			DebugString("MapPicture: wrote %s, %dx%d, from LocalSize %d,%d,%d,%d.\n", output.c_str(), view.Width, view.Height, local.X, local.Y, local.Width, local.Height);
			return(true);
		}
	}


	bool Read_Map_Kind(std::string const & map, bool & campaign, std::string & fault)
	{
		CCFileClass file(map.c_str());
		if (!file.Is_Available()) {
			return(Launch::Fault(fault, "The map %s was not found.", map.c_str()));
		}

		CCINIClass ini;
		ini.Load(file, false);
		campaign = Is_Campaign_Map(ini);
		return(true);
	}


	/// <summary>
	/// Call Launcher.Apply and Seed_And_Draw_Players first.
	/// </summary>
	bool Draw(Launch::Message::Picture const & picture, std::string & fault)
	{
		DebugString("MapPicture: loading %s.\n", Scen->ScenarioName);

		if (!Read_Scenario(Scen->ScenarioName)) {
			return(Launch::Fault(fault, "The map %s could not be loaded.", picture.MapPath.c_str()));
		}

		if (picture.Area == Launch::PictureArea::FULL) {
			Map.Set_Local_Dimensions(Map.PlayRect);
		}

		for (std::uint32_t frame = 0; frame < picture.Frames && GameActive; frame++) {
			Run_Logic_Frame();
		}

		// The time for lighting is limited in each frame, so finish the rest now.
		LightSourceClass::Process_Lighting(0, true);

		if (picture.Shroud == Launch::PictureShroud::NONE && !PlayerPtr->IsObserver) {
			Map.Reveal_The_Map(PlayerPtr, true);
			Session.ObiWan = 1;
		}

		return(Draw_And_Write(picture.OutPath, fault));
	}
}
