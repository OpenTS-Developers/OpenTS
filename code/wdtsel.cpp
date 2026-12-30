/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"
#include "language/language.h"

#include "_keyboar.h"
#include "_surface.h"
#include "ccfile.h"
#include "convert.h"
#include "data.h"
#include "gametext.h"
#include "globals.h"
#include "ini.h"
#include "keyboard.h"
#include "mschoice.h"
#include "msfont.h"
#include "newmenu.h"
#include "netshare.h"
#include "ownrdraw.h"
#include "pcx.h"
#include "session.h"
#include "theme.h"
#include "vector.h"
#include "wdtnet.h"
#include "worlddom.h"

typedef VectorClass<Point2D> POINT2D_LIST;

typedef VectorClass<Rect> RECT_LIST;


using namespace WorldDominationTour;


Selection::Selection(Campaign * campaign, bool vq_anim) :
	MSEngine(),
	TourCampaign(campaign),
	SelectedConflict(),
	VoicePlayer(campaign->PlayerFaction),
	Brokeout(false),
	LastPoint(-1, -1),
	StartTick(campaign->Properties.Get_Current_Tick()),
	Position(0, 0),
	LastHoverZone(-1),
	WorldMap(campaign->Properties.Get_Map_ID()),
	MapOrigin(0, 0),
	TerritoryDrawer(NULL),
	LogoDrawer(NULL),
	RegionAnim(NULL),
	ClickMapImage(NULL),
	HoveredTerritoryID(-1),
	MousedTerritory(NULL),
	TargetDrawer(NULL),
	ZoomingTarget(NULL),
	ThrobbingTarget(NULL),
	ThrobbingTargetDividingFrame(32),
	CancelButtonRectangle(RECT_NONE),
	CancelButtonAnim(NULL),
	CancelButtonHoverAnim(NULL),
	CancelButtonHovered(false),
	TextRect(500, 100, 600, 350),
	TextAnim(NULL),
	Font(new MSFont(false)),
	CurrentState(),
	ThemeName(NULL),
	SfxEntries()
{
	Add_Animation(WDT_New_Voiced_Animation(VoicePlayer));

	CCFileClass file("WDTMAP.INI");
	INIClass ini;
	ini.Load(file);

	Init_Voices(ini, "VoiceOvers");
	Init_Sounds(ini, "SOUNDS");

	char entry[4];

	char layout[64];
	sprintf(entry, "%d", campaign->Get_Campaign_Properties().Get_Layout());
	ini.Get_String("LAYOUTS", entry, "", layout, sizeof(layout));

	Init_Dimensions(ini, layout);

	char region[64];
	sprintf(entry, "%d", campaign->Get_Campaign_Properties().Get_Map_ID());
	ini.Get_String("MAPS", entry, "", region, sizeof(region));

	Init_Art(ini, layout);
	Init_Regions(ini, region, vq_anim);

	Start();
}


Selection::~Selection(void)
{
	End();

	MousedTerritory = NULL;

	Remove_Target_Anims();
	Remove_Target_Anims2();

	for (MSSfxEntry * entry : SfxEntries) {
		delete entry;
	}

	delete TerritoryDrawer;
	delete LogoDrawer;
	delete ClickMapImage;
	delete TargetDrawer;
	delete ZoomingTarget;
	delete ThrobbingTarget;
	delete Font;

	if (ThemeName != NULL) {
		free(ThemeName);
	}
}


void Selection::Init_Voices(INIClass const & ini, const char * section)
{
	VoicePlayer.Init(ini, section);
	WinningThreshold = ini.Get_Int(section, "WinningThreshold", WinningThreshold);
	MegaWinningThreshold = ini.Get_Int(section, "MegaWinningThreshold", MegaWinningThreshold);
	LosingThreshold = ini.Get_Int(section, "LosingThreshold", LosingThreshold);
	MegaLosingThreshold = ini.Get_Int(section, "MegaLosingThreshold", MegaLosingThreshold);
}

void Selection::Init_Sounds(INIClass const & ini, const char * section)
{
	char buffer[64];

	ThemeName = strdup("MAPS");

	int count = ini.Entry_Count(section);
	for (int i = 0; i < count; i++) {
		char const * entry = ini.Get_Entry(section, i);
		if (entry != NULL) {
			if (ini.Get_String(section, entry, NULL, buffer, sizeof(buffer)) > 0) {
				MSSfxEntry * sfx = new MSSfxEntry(entry, buffer);
				if (sfx->Get_Name() == NULL) {
					delete sfx;
				} else {
					Add_Sfx_Entry(sfx);
				}
			}
		}
	}
}


void Selection::Init_Dimensions(INIClass const & ini, const char * section)
{
	Point2D size(640, 400);
	size = ini.Get_Point(section, "Size", size);
	Position = Point2D((HiddenSurface->Get_Width() - size.X) / 2, (HiddenSurface->Get_Height() - size.Y) / 2);
	MapOrigin = ini.Get_Point(section, "MapOrigin", MapOrigin);
	TextRect = ini.Get_Rect(section, "TextRect", TextRect);
	TextRect += Position;
	CancelButtonRectangle = ini.Get_Rect(section, "CancelButtonRectangle", CancelButtonRectangle);
	CancelButtonRectangle += Position;
}


void Selection::Init_Regions(INIClass const & ini, const char * section, bool vq_anim)
{
	char const * faction_name = TourCampaign->PlayerFaction == 3 ? "NOD" : "GDI";

	char region_name[64];
	ini.Get_String(section, "RegionName", NULL, region_name, sizeof(region_name));

	char buffer[64];
	sprintf(buffer, "%s%s.vqa", faction_name, region_name);
	if (vq_anim) {
		RegionAnim = new MSVQAnim(buffer, AlternateSurface, &Anims, true);
	} else {
		RegionAnim = new MSPCXAnim(buffer, &Anims, true);
	}

	Add_Animation(RegionAnim);

	sprintf(buffer, "%s%s.pal", faction_name, region_name);
	TerritoryDrawer = Create_Drawer(buffer);

	ini.Get_String(section, "ClickMap", 0, buffer, sizeof(buffer));
	CCFileClass click_map_file(buffer);
	ClickMapImage = Read_PCX_File(click_map_file);
	click_map_file.Close();

	char const * faction_prefix = TourCampaign->PlayerFaction == 3 ? "nr" : "gr";

	char region_prefix[64];
	ini.Get_String(section, "RegionPrefix", NULL, region_prefix, sizeof(region_prefix));

	char territory_name[64];
	sprintf(territory_name, "%s%s", region_prefix, faction_prefix);

	WorldMap.Add_Territory(territory_name, ini, section, TourCampaign->PlayerFaction, *this, TerritoryDrawer, &Anims, Position);

	char background_name[64];
	sprintf(background_name, "%sBack.PCX", region_prefix);
	CancelButtonAnim = new MSPCXAnim(background_name, &Anims, CancelButtonRectangle.TopLeft, true);
	CancelButtonAnim->Set_Active(false);
	Add_Animation(CancelButtonAnim);

	sprintf(background_name, "%sBackh.PCX", region_prefix);
	CancelButtonHoverAnim = new MSPCXAnim(background_name, &Anims, CancelButtonRectangle.TopLeft, true);
	CancelButtonHoverAnim->Set_Active(false);
	Add_Animation(CancelButtonHoverAnim);
}


void Selection::Init_Art(INIClass const & ini, const char * section)
{
	Init_Logo(ini, section);
	Init_Target(ini, section);
}


void Selection::Init_Logo(INIClass const & ini, const char * section)
{
	char buffer[64];
	char const * faction_name = TourCampaign->PlayerFaction == 3 ? "NOD" : "GDI";

	sprintf(buffer, "%sLogo.PAL", faction_name);
	LogoDrawer = Create_Drawer(buffer);

	sprintf(buffer, "%sLogo.SHP", faction_name);

	Point2D position(0,0);
	position = ini.Get_Point(section, "Logo", position);
	position += Position;

	Add_Animation(new MSShapeAnim(buffer, position.X, position.Y, LogoDrawer, 5));
}


void Selection::Init_Target(INIClass const & ini, const char * section)
{
	char buffer[64];
	char buffer2[64];
	char const * faction_name = TourCampaign->PlayerFaction == 3 ? "NOD" : "GDI";

	sprintf(buffer2, "%sZoomingTarget", faction_name);
	if (ini.Get_String(section, buffer2, NULL, buffer, sizeof(buffer)) > 0) {
		ZoomingTarget = new MSAnimEntry(buffer);
	}

	sprintf(buffer2, "%sTargetPalette", faction_name);
	ini.Get_String(section, buffer2, NULL, buffer, sizeof(buffer));
	TargetDrawer = Create_Drawer(buffer);

	sprintf(buffer2, "%sThrobbingTarget", faction_name);
	ini.Get_String(section, buffer2, NULL, buffer, sizeof(buffer));
	ThrobbingTarget = new MSAnimEntry(buffer);

	sprintf(buffer2, "%sThrobbingTargetDividingFrame", faction_name);
	ThrobbingTargetDividingFrame = ini.Get_Int(section, buffer2, 32);
}


int Get_Click_Map_Pixel(Surface * surface, Point2D const & point, int defval)
{
	return(point.X >= 0 && point.X < surface->Get_Width() && point.Y >= 0 && point.Y < surface->Get_Height() ? surface->Get_Pixel(point) : defval);
}


/// <summary>
/// Returns NULL if the player canceled.
/// </summary>
Territory * Selection::Pick_Territory(void)
{
	CancelButtonAnim->Set_Active(true);
	Set_Text(TourCampaign->Properties.Get_Long_Desc());
	bool canceled = false;
	bool selected = false;

	Keyboard->Clear();

	while (!canceled) {
		Wait_For_Focus();
		Point2D point(MouseCursor->Get_Mouse_X(), MouseCursor->Get_Mouse_Y());

		if (Keyboard->Check() != KN_NONE) {
			int key = Keyboard->Get();
			if (key & KN_LMOUSE) {
				if ((key & WWKEY_RLS_BIT) != 0) {
					if (CancelButtonRectangle.Is_Point_Within(point)) {
						Play_SFX("Canceled");
						canceled = true;
					}
				} else {
					Handle_Click(point, selected);
				}
			}

		} else if (point != LastPoint) {
			LastPoint = point;
			int over_cancel = CancelButtonRectangle.Is_Point_Within(point);

			// 1 is the map, 2 the cancel button.
			int zone = over_cancel ? 2 : 1;

			if (LastHoverZone != zone) {

				switch (LastHoverZone) {

				case 1:
					On_Map_Leave();
					break;

				case 2:
					On_Cancel_Leave();
					break;
				}
			}

			switch (zone) {

			case 1:
				if (LastHoverZone != 1) {
					On_Map_Enter();
				}
				Update_Hovered_Territory(point - MapOrigin - Position);
				break;

			case 2:
				if (LastHoverZone != 2) {
					On_Cancel_Enter();
				}
				break;
			}

			LastHoverZone = zone;
		}

		Wait_Delay(1);
		if (canceled) {
			break;
		}
		if (selected) {
			return(MousedTerritory);
		}
	}

	if (selected) {
		return(MousedTerritory);
	}

	return(0);
}


void Selection::Handle_Click(Point2D const & point, bool & selected)
{
	switch (CancelButtonRectangle.Is_Point_Within(point) ? 2 : 1) {

		case 1:
			selected = Select_Territory_At(point - MapOrigin - Position);
			if (selected) {
				Play_SFX("ConflictSelected");
			}
			break;

		case 2:
			On_Cancel_Enter();
			break;

	}
}


bool Selection::Select_Territory_At(Point2D const & point)
{
	Update_Hovered_Territory(point);

	Territory * territory = Find_Territory_By_ID(WorldMap.Territories, HoveredTerritoryID);
	return(Select_Territory(territory));
}


// The point is relative to the click map. The color of a pixel there is the ID of the territory.
void Selection::Update_Hovered_Territory(Point2D const & point)
{
	int pixel = Get_Click_Map_Pixel(ClickMapImage, point, -1);

	if (pixel != HoveredTerritoryID) {
		Territory * territory = Find_Territory_By_ID(WorldMap.Territories, pixel);
		HoveredTerritoryID = pixel;
		Select_Territory(territory);
	}
}


void Selection::Do_Target_Anim(State const & state, bool show_targets, bool silent)
{
	// Remove the old targets.
	for (Territory * teardown : WorldMap.Territories) {
		MSAnim * anim = teardown->Remove_Target_Anim();
		if (anim != NULL) {
			Remove_Anim(anim);
		}
	}

	MS_ANIM_LIST zoom_anims;
	MS_ANIM_LIST throb_anims;

	// Show the new owners and prepare the targets.
	for (Territory * territory : WorldMap.Territories) {
		unsigned id = territory->ID;
		int old_state = CurrentState.Get_Territory_State(id);
		int new_state = ((State &)state).Get_Territory_State(id);

		if (new_state != old_state) {
			Check_For_Breakout();

			territory->Set_Owner_State(new_state, *this, !Brokeout || silent);

			if (!silent && !Brokeout) {
				switch (new_state) {

				case 3:
					Play_SFX("NODOccupy");
					break;

				case 2:
					Play_SFX("GDIOccupy");
					break;

				case 1:
					Play_SFX("Disputed");
					break;
				}
			}
		}

		if (show_targets) {
			if (new_state == 1) {
				Point2D target = Position + MapOrigin + territory->Target;

				if (ZoomingTarget != NULL) {
					MSFadeAnim * fade = new MSFadeAnim(ZoomingTarget->Get_Filename(), target.X, target.Y, TargetDrawer, 3, SHAPE_CENTER, &Anims);
					zoom_anims.Add(fade);
				}

				MSShapeAnim * shape = new MSShapeAnim(ThrobbingTarget->Get_Filename(), target.X, target.Y, TargetDrawer, 5, true, SHAPE_CENTER);
				shape->Set_Stop_Frame(ThrobbingTargetDividingFrame - 1);
				shape->Set_Start_Frame(0);
				shape->Set_Frame(0);
				territory->Set_Target_Anim(shape);
				throb_anims.Add(shape);
			}
		}
	}

	// Show the targets one after the other, or all at once if the player pressed Escape.
	MSAnim ** zoom_iter = zoom_anims.begin();
	for (MSAnim * throb : throb_anims) {
		Check_For_Breakout();

		if (zoom_iter != zoom_anims.end()) {
			if (Brokeout) {
				MSAnim * anim = *zoom_iter;
				if (anim != NULL) {
					delete anim;
				}
			} else {
				Play_SFX("TargetZoom");
				Add_Animation(*zoom_iter);
				Wait_For_Anim(*zoom_iter, 300000);
			}
			zoom_iter++;
		}

		Add_Animation(throb);
	}

	CurrentState = state;
}


// Highlights the territory, or none if it is NULL. True if the player can fight for it.
bool Selection::Select_Territory(Territory * territory)
{
	bool was_set = SelectedConflict.Is_Territory_Set();

	if (territory == MousedTerritory) {
		return(was_set);
	}

	// Reset the previous territory.
	if (MousedTerritory != NULL) {
		if (SelectedConflict.Is_Territory_Set()) {
			SelectedConflict = Conflict(NULL);
		}
		MousedTerritory->Set_Highlight(false, *this);
		MSShapeAnim * anim = (MSShapeAnim *)MousedTerritory->TargetAnim;
		// The frames before ThrobbingTargetDividingFrame are the normal target, the rest the
		// selected one.
		if (anim != NULL) {
			anim->Set_Stop_Frame(ThrobbingTargetDividingFrame - 1);
			anim->Set_Start_Frame(0);
			anim->Set_Frame(0);
		}
	}

	MousedTerritory = territory;

	if (territory == NULL) {
		Set_Text(TourCampaign->Properties.Get_Long_Desc(), 0);
		VoicePlayer.Queue(Voices::VOICE_TERRITORY_SELECT, false, 30);
		return(was_set);
	}

	bool found = false;
	char * description = NULL;

	// Play a voice that fits the owner.
	int id = territory->ID;
	int territory_state = CurrentState.Get_Territory_State(id);
	int outcome = 2;
	if (territory_state >= 2 && territory_state <= 3) {
		outcome = TourCampaign->PlayerFaction != territory_state;
	}
	VoicePlayer.Queue(Voices::VOICECAT_TERRITORY, (Outcome)outcome, false, false, 30);

	MousedTerritory->Set_Highlight(true, *this);

	char buffer[512];

	// If the territory is disputed, show its game options and change its target.
	if (TourCampaign->Properties.Get_Current_Tick() == StartTick) {
		Conflict * conflict = TourCampaign->FindConflict(MousedTerritory->ID);

		if (conflict != NULL) {
			found = true;
			SelectedConflict = *conflict;
			strcpy(buffer, "\n");
			conflict->Process_Game_Options(&buffer[1], 511);
			description = buffer;
			MSShapeAnim * anim = (MSShapeAnim *)territory->TargetAnim;
			if (anim != NULL) {
				anim->Set_Stop_Frame(-1);
				anim->Set_Start_Frame(ThrobbingTargetDividingFrame);
				anim->Set_Frame(ThrobbingTargetDividingFrame);
			}
		}
	}

	// Show the text.
	char dest[256];
	sprintf(dest, Fetch_String(TXT_WDT_FORMAT_TWO_LINES), MousedTerritory->Name, MousedTerritory->Description);
	if (description != NULL) {
		unsigned int len = strlen(dest);
		if ((int)(256 - len) > 0) {
			strncat(dest, buffer, 256 - len);
		}
	}
	Set_Text(dest, 0);
	return(found);
}


void Selection::Remove_Target_Anims(void)
{
	for (Territory * territory : WorldMap.Territories) {
		MSAnim * anim = territory->Remove_Target_Anim();
		if (anim != NULL) {
			Remove_Anim(anim);
		}
	}
}


void Selection::Remove_Target_Anims2(void)
{
	for (Territory * territory : WorldMap.Territories) {
		MSAnim * anim = territory->Remove_Target_Anim();
		if (anim != NULL) {
			Remove_Anim(anim);
		}
	}
}


void Selection::On_Map_Enter(void)
{
	Play_SFX("MapEnter");
}


void Selection::On_Map_Leave(void)
{
	Play_SFX("MapLeave");
	HoveredTerritoryID = -1;
	Select_Territory(NULL);
}


void Selection::On_Cancel_Enter(void)
{
	if (!CancelButtonHovered) {
		CancelButtonHovered = true;
		Play_SFX("MouseCancel");
		if (CancelButtonAnim != NULL) {
			CancelButtonAnim->Set_Active(false);
		}
		if (CancelButtonHoverAnim != NULL) {
			CancelButtonHoverAnim->Set_Active(true);
		}
		Restore_Anims(CancelButtonRectangle);
		Restore_And_Advance();
	}
}


void Selection::On_Cancel_Leave(void)
{
	if (CancelButtonHovered) {
		CancelButtonHovered = false;
		if (CancelButtonAnim != NULL) {
			CancelButtonAnim->Set_Active(true);
		}
		if (CancelButtonHoverAnim != NULL) {
			CancelButtonHoverAnim->Set_Active(false);
		}
		Restore_Anims(CancelButtonRectangle);
		Restore_And_Advance();
	}
}

void Selection::Do_Target_Selection(void)
{
	Set_Text();

	int current_tick = TourCampaign->Properties.Get_Current_Tick();
	int previous_tick = TourCampaign->PreviousTick;

	bool silent = true;

	// Show at most the last 8 days.
	if (current_tick - previous_tick > 8) {
		previous_tick = current_tick - 8;
	}

	if (previous_tick != current_tick) {
		silent = !Present_History(previous_tick, current_tick);
	} else {
		bool mega;
		Outcome outcome = Get_Outcome(current_tick, mega);
		VoicePlayer.Queue(Voices::VOICECAT_STATUS, outcome, mega, true, 0);
	}

	Set_Text();
	Check_For_Breakout();

	Do_Target_Anim(TourCampaign->CycleHistory.Get_State(current_tick), true, silent);
	TourCampaign->Write_INI();
}


Outcome Selection::Get_Outcome(int tick, bool & mega)
{
	State state = TourCampaign->CycleHistory.Get_State(tick);
	int faction = TourCampaign->PlayerFaction;
	int owned = state.Count_Owned_Territories(faction);

	if (owned <= LosingThreshold) {
		mega = owned <= MegaLosingThreshold;
		return(OUTCOME_LOSE);
	}

	if (owned >= WinningThreshold) {
		mega = owned >= MegaWinningThreshold;
		return(OUTCOME_WIN);
	}

	mega = false;
	return(OUTCOME_DRAW);
}


// Only returns true if no day was shown.
bool Selection::Present_Ticks(int tick_from, int tick_to)
{
	int i = tick_from;
	bool first = true;
	int len = 0;

	while (i <= tick_to) {
		Check_For_Breakout();
		if (!Brokeout) {
			char str1[64];
			char str2[64];
			strncpy(str1, Fetch_String(TXT_WDT_REVIEWING_HISTORY), sizeof(str1));
			if (first) {
				len = strlen(str1);
			}
			sprintf(str2, Fetch_String(TXT_WDT_DAY), i + 1);
			strcat(str1, str2);
			if (first) {
				char *trim = str1 + len;
				while (*trim == ' ') {
					trim++;
				}
				len = trim - str1;
			}
			Set_Text(str1, first == 0 ? len : 0);
			Do_Target_Anim(TourCampaign->CycleHistory.Get_State(i), false, first);
			first = false;
			Wait_For_Anim(TextAnim);
		} else {
			break;
		}
		int loops = 5;
		while (!Brokeout) {
			if (loops-- == 0) {
				break;
			}
			Wait_Delay(5);
			Check_For_Breakout();
		}
		if (Brokeout) {
			first = false;
			break;
		}
		i++;
	}

	return(first);
}

void Selection::Presentation(void)
{
	Set_Text();

	unsigned int current_tick = TourCampaign->Properties.Get_Current_Tick();
	unsigned int previous_tick = TourCampaign->PreviousTick;

	// Show at most the last 8 days.
	if ((int)(current_tick - previous_tick) > 8) {
		previous_tick = current_tick - 8;
	}

	State previous_state = TourCampaign->CycleHistory.Get_State(previous_tick);
	int faction = TourCampaign->PlayerFaction;
	int owned = previous_state.Count_Owned_Territories(faction);

	if (owned >= MegaWinningThreshold) {
		VoicePlayer.Queue(Voices::VOICECAT_OLD_CYCLE, OUTCOME_WIN, owned >= 30, true, 0);
	} else if (owned <= MegaLosingThreshold) {
		VoicePlayer.Queue(Voices::VOICECAT_OLD_CYCLE, OUTCOME_LOSE, owned <= 0, true, 0);
	} else {
		VoicePlayer.Queue(Voices::VOICECAT_OLD_CYCLE, OUTCOME_DRAW, true, true, 0);
	}

	Present_Ticks(previous_tick, current_tick);

	while (VoicePlayer.Playing() && !Brokeout) {
		Wait_Delay(5);
		Check_For_Breakout();
	}
}

bool Selection::Present_History(int tick_from, int tick_to)
{
	// The names are reversed: current_ is the start and previous_ the end of the period.
	State current_state = TourCampaign->CycleHistory.Get_State(tick_from);
	int faction = TourCampaign->PlayerFaction;
	int current_terr = current_state.Count_Owned_Territories(faction);
	State previous_state = TourCampaign->CycleHistory.Get_State(tick_to);
	faction = TourCampaign->PlayerFaction;
	int previous_terr = previous_state.Count_Owned_Territories(faction);
	int d_terr = previous_terr - current_terr;

	Outcome outcome;
	bool emphasis;

	if (d_terr < -1) {
		outcome = OUTCOME_LOSE;
		emphasis = d_terr < -3 || previous_terr <= MegaLosingThreshold;
	} else if (d_terr > 1) {
		outcome = OUTCOME_WIN;
		emphasis = d_terr > 3 || previous_terr >= MegaWinningThreshold;
	} else {
		outcome = OUTCOME_DRAW;
		bool mega;
		emphasis = Get_Outcome(tick_to, mega) == OUTCOME_LOSE && mega;
	}

	VoicePlayer.Queue(Voices::VOICECAT_HISTORY, outcome, emphasis, true, 0);

	bool interrupted = Present_Ticks(tick_from, tick_to) == false;

	return(interrupted);
}


void Selection::Check_For_Breakout(void)
{
	Wait_For_Focus();
	while (Keyboard->Check()) {
		if (Keyboard->Get() == VK_ESCAPE) {
			Brokeout = true;
		}
	}
}


void Selection::Set_Text(char const * text, int start_delay)
{
	if (TextAnim != NULL) {
		Remove_Anim(TextAnim);
		HiddenSurface->Blit_From(TextRect, *AlternateSurface, TextRect);
		Add_Update_Rect(TextRect);
		TextAnim = NULL;
	}

	if (text != NULL) {
		strncpy(Text, text, sizeof(Text));
		Text[sizeof(Text) - 1] = '\0';
		Game_Text_Lines_In_Place(Text);
		MSPrintAnim::Word_Wrap(Text, sizeof(Text), Font, TextRect.Width);
		TextAnim = new MSPrintAnim(Text, TextRect.X, TextRect.Y, Font, TextRect, start_delay, 1, true, true);;
		TextAnim->Set_Transient(true);
		Add_Animation(TextAnim);
	}
}


void Selection::Play_SFX(char const * name)
{
	if (name != NULL) {
		for (MSSfxEntry * entry : SfxEntries) {
			if (stricmp(entry->Get_Name(), name) == 0) {
				entry->Play();
				break;
			}
		}
	}
}


void Selection::Set_Long_Description(void)
{
	Set_Text(TourCampaign->Properties.Get_Long_Desc());
}


void WDT_Review_Campaign(Campaign * campaign)
{
	Keyboard->Clear();
	Selection sel(campaign, false);
	sel.Presentation();
}


/// <summary>
/// Sets the game options for the territory that the player chose. Returns false if the player
/// canceled.
/// </summary>
bool WDT_Select_Campaign(Campaign * campaign, bool vq_anim)
{
	Selection sel(campaign, vq_anim);
	sel.Set_Long_Description();
	sel.Do_Target_Selection();
	Territory *selterr = sel.Pick_Territory();
	bool valid = selterr != NULL;
	if (valid) {
		int index = selterr->ID;
		Session.WDTTerritory = index;
		WDTTerritory *terr = WDT_Get_Territory(index);
		if (terr != NULL) {
			Session.Options.UnitCount = terr->UnitCount;
			BuildLevel = terr->TechLevel;
			Session.Options.Credits = terr->StartingCredits;
			Session.Options.AlliesAllowed = terr->AlliesAllowed;
			Session.Options.HarvTruce = terr->HarvTruce;
			Session.Options.Bases = terr->Bases;
			Session.Options.MCVRedeploy = terr->MCVRedeploy;
			Session.Options.FogOfWar = terr->FogOfWar;
			Session.Options.BridgeDestruction = terr->BridgeDestruction;
			Session.Options.Goodies = terr->Goodies;
			Session.Options.ShortGame = terr->ShortGame;
			Session.Options.AIPlayers = 0;
			Session.Options.AIDifficulty = DIFF_NORMAL;
		} else {
			valid = false;
		}
	}

	return(valid);
}


void Selection::Start(void)
{
	OwnerDraw::Capture_Mouse();
	if (ThemeName != NULL) {
		Theme.Play_Song(Theme.From_Name(ThemeName));
		Theme.Set_Repeat(true);
	}
	Hide_Mouse();
	AlternateSurface->Fill(0);
	HiddenSurface->Fill(0);
	VisibleSurface->Blit_From(*HiddenSurface);
	Keyboard->Clear();
	if (RegionAnim != NULL) {
		VoicePlayer.Queue(Voices::VOICE_STARTUP, true, 0);
		Wait_For_Anim(RegionAnim, 300000);
	}
	Show_Mouse();
}


void Selection::End(void)
{
	Hide_Mouse();
	Theme.Fade_Out();
	AlternateSurface->Fill(0);
	Draw_Menu_Background();
	Show_Mouse();
	OwnerDraw::Release_Mouse();
}


// Two territories have a color that isn't their index. 0xFF means that there is no territory.
unsigned int Territory_Index_From_Click_Map_Color(unsigned int color)
{
	if (color != 32) {
		if (color != 198) {
			if (color > 0x1D) {
				return(0xFF);
			}
			return(color);
		}
		return(23);
	}
	return(18);
}


Centroid::Centroid(void) :
	Position(0,0),
	Count(0)
{
	//nothing
}


Centroid const & Centroid::operator+=(Point2D const & pt)
{
	Position += pt;
	Count++;
	return(*this);
}


Point2D Centroid::Center_Point(void) const
{
	return(Count > 0 ? Point2D(Position.X / Count, Position.Y / Count) : Point2D(0,0));
}


bool Centroid::operator==(Centroid const & that) const
{
	return(Position == that.Position && Count == that.Count);
}


/// <summary>
/// Unused. Writes the positions of the territories to WDTMap.ini, with placeholders for the texts.
/// </summary>
/// <param name="pcx1_file_name">The last pixel in the color of a territory is its origin.</param>
/// <param name="pcx2_file_name">The click map. The center of each area becomes the target.</param>
void WorldDominationTour::Write_Map_INI(char const * map_name, char const * pcx1_file_name, char const * pcx2_file_name)
{
	// Load the files.
	CDFileClass ifile;
	int ok = ifile.Open("WDTMap.ini", 1);
	INIClass ini;
	int ok2 = ini.Load(ifile);
	ifile.Close();
	CDFileClass pfile1(pcx1_file_name);
	Surface *surf1 = Read_PCX_File(pfile1);
	CDFileClass pfile2(pcx2_file_name);
	Surface *surf2 = Read_PCX_File(pfile2);

	int height = surf2->Get_Height();
	int width = surf2->Get_Width();

	RECT_LIST rects(30);
	POINT2D_LIST points(30);
	CENTROID_LIST centroids(30);

	for (Rect & rect : rects) {
		rect.X = 0;
		rect.Y = 0;
		rect.Width = 0;
		rect.Height = 0;
	}

	for (Point2D & pt : points) {
		pt = Point2D(0,0);
	}

	// Find the area and the center of each territory.
	Point2D point;
	for (point.Y = 0; point.Y < height; point.Y++) {
		for (point.X = 0; point.X < width; point.X++) {
			unsigned n = Territory_Index_From_Click_Map_Color(surf2->Get_Pixel(point));
			if (n >= 0xFF) {
				continue;
			}

			if ((unsigned)centroids.Length() < n + 1) {
				centroids.Resize(n + 1);
			}
			centroids[n] += point;

			if ((unsigned)rects.Length() < n + 1) {
				int length = rects.Length();
				rects.Resize(n + 1);
				for (Rect * blank = rects.begin() + length; blank != rects.end(); blank++) {
					blank->X = 0;
					blank->Y = 0;
					blank->Width = 0;
					blank->Height = 0;
				}
			}
			Rect & rect = rects[n];
			if (rect.Width == 0) {
				rect.Height = 0;
			}
			if (point.X < rect.X || point.X >= rect.X + rect.Width || point.Y < rect.Y || point.Y >= rect.Y + rect.Height) {
				rect = Union(rect, Rect(point.X, point.Y, 1, 1));
			}
		}
	}

	// Find the origins.
	for (point.Y = 0; point.Y < height; point.Y++) {
		for (point.X = 0; point.X < width; point.X++) {
			unsigned n = Territory_Index_From_Click_Map_Color(surf1->Get_Pixel(point));
			if (n >= 0xFF) {
				continue;
			}

			if ((unsigned)points.Length() < n + 1) {
				int length = points.Length();
				points.Resize(n + 1);
				for (Point2D * blank = points.begin() + length; blank != points.end(); blank++) {
					*blank = Point2D(0,0);
				}
			}
			points[n] = point;
		}
	}

	// Write the sections.
	Rect * riter = rects.begin();
	Point2D * piter = points.begin();

	char section[256];
	char string[256];
	char idx1[8];
	char idx2[8];
	int ti = 0;
	int ci = 0;
	while (riter != rects.end()) {
		if (piter == points.end()) {
			break;
		}
		sprintf(string, "Territory%02d", ti);
		sprintf(idx1, "%02d", ti);
		ti++;
		sprintf(idx2, "%02d", ti);
		strncpy(section, map_name, 255u);
		strncat(section, idx1, 255u);
		ini.Put_String(map_name, string, section);
		ini.Put_Point(section, "Origin", *piter);
		ini.Put_String(section, "Name", string);
		ini.Put_String(section, "Description", string);
		ini.Put_Point(section, "Target", centroids[ci].Center_Point());
		riter++;
		piter++;
		ci++;
	}

	ifile.Open("WDTMap.ini", 2);
	ini.Save(ifile);
}
