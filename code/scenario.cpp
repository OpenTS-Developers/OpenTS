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

//Mono_Printf("%d %s\n",__LINE__,__FILE__);
/* $Header: /CounterStrike/SCENARIO.CPP 15    3/13/97 2:06p Steve_tall $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : SCENARIO.CPP                                                 *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : September 10, 1993                                           *
 *                                                                                             *
 *                  Last Update : October 21, 1996 [JLB]                                       *
 *                                                                                             *
 * This module handles the scenario reading and writing. Scenario related                      *
 * code that is executed between scenario play can also be here.                               *
 *                                                                                             *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#include "always.h"

#include "scenario.h"
#include "cell.h"

#include "_bench.h"
#include "_deploymentconfig.h"
#include "_keyboar.h"
#include "_logic.h"
#include "_map.h"
#include "_palette.h"
#include "_rect.h"
#include "_rtti.h"
#include "_rules.h"
#include "_surface.h"
#include "_tactica.h"
#include "_timer.h"
#include "_tooltip.h"
#include "_ui.h"
#include "_wsproto.h"
#include "addon.h"
#include "aircraft.h"
#include "aitrig.h"
#include "anim.h"
#include "astar.h"
#include "bench.h"
#include "building.h"
#include "builtype.h"
#include "campaign.h"
#include "ccfile.h"
#include "ccrand.h"
#include "cell.h"
#include "chat.h"
#include "conquer.h"
#include "convert.h"
#include "crc.h"
#include "ctrlgroup.h"
#include "data.h"
#include "dbgprint.h"
#include "deploymentconfig.h"
#include "egos.h"
#include "empulse.h"
#include "enviro.h"
#include "getcpu.h"
#include "globals.h"
#include "goptions.h"
#include "houstype.h"
#include "incdec.h"
#include "infantry.h"
#include "infatype.h"
#include "init.h"
#include "inline.h"
#include "intro.h"
#include "ion.h"
#include "ipxmgr.h"
#include "isotype.h"
#include "language/language.h"
#include "launch/launcher.h"
#include "light.h"
#include "logic.h"
#include "mainopt.h"
#include "mapgen.h"
#include "mapsel.h"
#include "misc.h"
#include "mouse.h"
#include "movie.h"
#include "movieskip.h"
#include "mplayer.h"
#include "mpu.h"
#include "msgbox.h"
#include "netdlg.h"
#include "newmenu.h"
#include "overlay.h"
#include "overtype.h"
#include "partsys.h"
#include "pcx.h"
#include "preview.h"
#include "progress.h"
#include "psystype.h"
#include "queue.h"
#include "restate.h"
#include "revent.h"
#include "rndstraw.h"
#include "rules.h"
#include "savemgr.h"
#include "savestream.h"
#include "scheme.h"
#include "score.h"
#include "script.h"
#include "sdl/sdlwindow.h"
#include "session.h"
#include "smudge.h"
#include "spawnhouse.h"
#include "statehash.h"
#include "stats.h"
#include "surface.h"
#include "swizzle.h"
#include "syncrechook.h"
#include "syncreport.h"
#include "tactical.h"
#include "tag.h"
#include "tagtype.h"
#include "taskforc.h"
#include "teamtype.h"
#include "terrain.h"
#include "theme.h"
#include "tiberium.h"
#include "tracker.h"
#include "trigger.h"
#include "trigtype.h"
#include "trim.h"
#include "tube.h"
#include "tutorial.h"
#include "ui/screens/diplomacy/uidiplomacy.h"
#include "ui/uishell.h"
#include "uitooltip.h"
#include "unit.h"
#include "unittype.h"
#include "vein.h"
#include "voc.h"
#include "vox.h"
#include "wave.h"
#include "waypoint.h"
#include "win.h"
#include "wsproto.h"
#include "xstraw.h"

#include "bench.hh"
#include "waypoint.hh"

#include <algorithm>
#include <utility>
#include <vector>

CDTimerClass<SystemTimerClass> ScenUnusedTimer;


static void Assign_Start_Positions(bool official);
static void Read_Spawn_Houses(CCINIClass const & ini);
static void Create_Units(bool official);
static Cell const Clip_Scatter(Cell const & cell, int maxdist);
static Cell const Clip_Move(Cell const & cell, FacingType facing, int dist);
static void Multiplayer_Last_Minute_Fixups(bool official = true);
static char const * Pick_Load_Background_Name(Point2D & text_pos);
static int Load_Scenario_File(CCINIClass & ini, char const * name, bool withdigest);


/***********************************************************************************************
 * ScenarioClass::ScenarioClass -- Constructor for the scenario control object.                *
 *                                                                                             *
 *    This constructs the default scenario control object. Normally, all the default values    *
 *    are meaningless since the act of starting a scenario will fill in all of the values with *
 *    settings retrieved from the scenario control file.                                       *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/03/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
ScenarioClass::ScenarioClass(void)
{
	Reset();
	IsReadingScenario = false;
	IsRandom = false;
	Special.Init();

	Scenario = 1;
	Campaign = CAMPAIGN_NONE;
	NextScenarioName[0] = '\0';
	AltNextScenarioName[0] = '\0';

	int i;
	strcpy(Description, "");
	strcpy(ScenarioName, "");
	strcpy(BriefingText, "");
	for (i = 0; i < ARRAY_SIZE(GlobalFlags); i++) {
		GlobalFlags[i].VariableName[0] = '\0';
		Set_Global_To(i, false);
	}
	for (i = 0; i < ARRAY_SIZE(LocalFlags); i++) {
		LocalFlags[i].VariableName[0] = '\0';
		Set_Local_To(i, false);
	}
	memset(Views, '\0', sizeof(Views));
}


void ScenarioClass::Reset(void)
{
	Home = WAYPT_HOME;
	AltHome = WAYPT_HOME;
	UniqueID = 1000 * 1000;
	Difficulty = DIFF_NORMAL;
	CDifficulty = DIFF_NORMAL;
	ElapsedTimer = 0;
	ElapsedTimer.Stop();
	MissionTimer = 0;
	MissionTimer.Stop();
	ShroudTimer = 0;
	FogTimer = 0;
	IceGrowthTimer = 0;
	AmbientChangeTimer = 0;
	Theater = THEATER_NONE;
	IntroMovie = VQ_NONE;
	BriefMovie = VQ_NONE;
	WinMovie = VQ_NONE;
	LoseMovie = VQ_NONE;
	ActionMovie = VQ_NONE;
	PostScoreMovie = VQ_NONE;
	PreMapSelectMovie = VQ_NONE;
	TransitTheme = THEME_NONE;
	PlayerHouse = HOUSE_FIRST;
	PlayerSide = SIDE_FIRST;
	LoadScreen[0] = '\0';
	LoadScreenX = 0;
	LoadScreenY = 0;
	CarryOverPercent = 0;
	CarryOverCap = 0;
	Percent = 0;
	BridgeCount = 0;
	IsFreeRadar = false;
	IsFreeRadarOnLowPower = false;
	IsTrainCargo = false;
	IsTibGrowth = true;
	IsVeinGrowth = true;
	IsIceGrowth = true;
	IsBridgeChanged = false;
	IsGlobalChanged = false;
	IsAmbientLightChanged = false;
	IsEndOfGame = false;
	IsInheritTimer = false;
	IsSkipScore = false;
	IsOneTimeOnly = false;
	IsNoMapSel = false;
	IsTruckCrate = false;
	IsMoneyTiberium = false;
	IsIgnoreGlobalAITriggers = false;
	IsMultiplayerOnly = false;
	IsMPAIBaseNodes = false;
	IsCrateBeenPickedUp = false;
	FadeTimer = 0;
	StartingDropships = 0;
	AmbientLight = 100;
	CurrentAmbientLight = 100;
	DesiredAmbientLight = 100;
	RedTint = 100;
	GreenTint = 100;
	BlueTint = 100;
	GroundLight = NORMAL_LIGHT / 10;
	LevelLight = NORMAL_LIGHT / 60;
	IonAmbientLight = 100;
	IonRedTint = 0;
	IonGreenTint = 0;
	IonBlueTint = 0;
	IonGroundLight = NORMAL_LIGHT / 10;
	IonLevelLight = NORMAL_LIGHT / 60;
	InitTime = 10000;
	Stage = 0;
	IsInputLocked = false;
	IsTiberiumDeathToVisceroid = true;
	Special.Init();

	AllowableUnits.Clear();
	AllowableUnitMaximums.Clear();
	AllowableUnitCounts.Clear();

	RequiredAddOn = ADDON_BASE_GAME;
	SpeechSide = SIDE_NONE;
}


/***********************************************************************************************
 * Start_Scenario -- Starts the scenario.                                                      *
 *                                                                                             *
 *    This routine will start the scenario. In addition to loading the scenario data, it will  *
 *    play the briefing and action movies.                                                     *
 *                                                                                             *
 * INPUT:   root     -- Pointer to the filename root for this scenario (e.g., "SCG01EA").      *
 *                                                                                             *
 *          briefing -- Should the briefing be played? Normally this is true except when the   *
 *                      scenario is restarting.                                                *
 *                                                                                             *
 * OUTPUT:  Was the scenario started without error?                                            *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/04/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
bool Start_Scenario(char const * name, bool briefing, CampaignType campaign)
{
	if ((name == NULL || strlen(name) == 0) && campaign != CAMPAIGN_NONE) {
		if (Debug_ForceScenario == true) {
			name = Debug_ScenarioName;
		} else {
			name = Campaigns[campaign]->ScenarioName;
		}
	}

	Scen->Campaign = campaign;

	if (Session.Type != GAME_NORMAL) {
		Scen->Scenario = 1;
	}

	if (!Session.Is_Network_Game()) {
		Session.Options.GameSpeed = Session.Pending_Game_Speed();
		OutList.clear();
		DoList.clear();
	}

	DebugString("\n----- Starting scnenario: %s -----\n", name);
	DebugString("Player Count: %d\n", Session.Players.Count());

	strcpy(Scen->ScenarioName, name);
	strupr(Scen->ScenarioName);

	Theme.Stop();

	if ((briefing == true) && (campaign != CAMPAIGN_NONE) && (Scen->Scenario == 1) && (Campaigns[Scen->Campaign]->CDNumber < 2)) {
		Choose_Side(Campaigns[Scen->Campaign]->CDNumber);
	}

	DebugString("Reading scenario: %s\n", name);

	Reset_Float_State();

	if (!Read_Scenario(name)) {
		return(false);
	}

	Theme.Stop();

	if (briefing) {
		Play_Movie(Scen->IntroMovie);
		Play_Movie(Scen->BriefMovie);
	}

	/*
	**	If there's no briefing movie, restate the mission at the beginning.
	*/
	char buffer[25];
	bool has_briefing_movie = Scen->BriefMovie != VQ_NONE;

	if (has_briefing_movie) {
		snprintf(buffer, sizeof(buffer), "%s.VQA", Movies[Scen->BriefMovie]);
		has_briefing_movie = CCFileClass(buffer).Is_Available();
	}

	bool transit_playing = false;

	if (briefing && Session.Type == GAME_NORMAL && !has_briefing_movie) {
		if (Scen->TransitTheme != THEME_NONE) {
			Theme.Play_Song(Scen->TransitTheme);
			transit_playing = true;
		}

		Restate_Mission(Scen);
	}

	if (transit_playing && briefing && Scen->ActionMovie != VQ_NONE) {
		Theme.Stop(true);
	}

	if (Scen->StartingDropships > 0 && Session.Type == GAME_NORMAL) {
		Dropship_Screen();
	}

	if (briefing) {
		Play_Movie(Scen->ActionMovie, Scen->TransitTheme);
	}

	if (Scen->ActionMovie == VQ_NONE && Scen->TransitTheme != THEME_NONE) {
		Theme.Queue_Song(transit_playing ? THEME_PICK_ANOTHER : Scen->TransitTheme);
	} else {
		Theme.Queue_Song(THEME_PICK_ANOTHER);
	}

	/*
	**	Set the options values, since the palette has been initialized by Read_Scenario
	*/
	Options.Set();

	HiddenSurface->Fill(0);
	Update_Visible_Surface();

	Scen->ElapsedTimer.Start();
	SaveManager.Autosave.Schedule(Frame);

	if (Session.Type == GAME_NORMAL) {
		// Indexed by the difficulty of the AI, so the names are reversed.
		static int const _difficulty_names[DIFF_COUNT] = { TXT_HARD, TXT_MEDIUM, TXT_EASY };

		char message[64];
		char const * named = Session.DifficultyName;

		if (named[0] == '\0') {
			named = Fetch_String(_difficulty_names[std::clamp((int)Scen->CDifficulty, 0, DIFF_COUNT - 1)]);
		}

		sprintf(message, Fetch_String(TXT_DIFFICULTY_LEVEL), named);
		Session.Messages.Add_Message(NULL, 0, message, PlayerPtr->Scheme,
			TextPrintType(TPF_6PT_GRAD|TPF_USE_GRAD_PAL|TPF_FULLSHADOW),
			int(Rule->MessageDelay * TICKS_PER_MINUTE));
	}

	// The caller restores the carried-over money and globals after this, so the start is recorded
	// at the first frame.
	StateHash::Arm_Start();

	ScenarioActive = true;
	TacticalActive = true;

	return(true);
}


void Pause_Scenario(void)
{
	if ((Session.Type == GAME_NORMAL) || (Session.Type == GAME_SKIRMISH)) {
		DebugString("Paused ElapsedTimer = %d\n", (int)Scen->ElapsedTimer);
		Scen->ElapsedTimer.Stop();
	}

	Pause_Ingame_Movie(true);

	if (ToolTips != NULL) {
		ToolTips->Activate(false);
	}

	Map.Abort_Drag_Select();

	Map.Override_Mouse_Shape(MOUSE_NORMAL, false);

	Hide_Mouse();
	Map.Flag_To_Redraw(GS_REDRAW_ALL);
	Map.Render();
	Show_Mouse();
}


void Resume_Scenario(void)
{
	Map.Revert_Mouse_Shape();

	Scen->ElapsedTimer.Start();
	DebugString("Resume ElapsedTimer = %d\n", (int)Scen->ElapsedTimer);

	if (ToolTips != NULL) {
		ToolTips->Activate(Options.ToolTips);
	}

	Pause_Ingame_Movie(false);
}


/// <summary>
/// Hides the mouse pointer. Call Unlock_Scenario_Input to undo this.
/// </summary>
void Lock_Scenario_Input(void)
{
	Map.Abort_Drag_Select();

	if (!Scen->IsInputLocked) {
		Hide_Mouse();
	}

	Scen->IsInputLocked = true;
	IgnoreInput = true;
}


void Unlock_Scenario_Input(void)
{
	if (Scen->IsInputLocked == true) {
		Show_Mouse();
	}

	Scen->IsInputLocked = false;
	IgnoreInput = false;
	Keyboard->Clear();
}


/// <summary>
/// Call this after loading a saved game.
/// </summary>
void Restore_Scenario_Input_Lock(void)
{
	IgnoreInput = Scen->IsInputLocked;
	if (!MouseCursor->Is_Hidden() && Scen->IsInputLocked) {
		Hide_Mouse();
	} else if (MouseCursor->Is_Hidden() && !Scen->IsInputLocked) {
		Show_Mouse();
	}
}


/// <summary>
/// Returns false if the other players didn't load in time. They have been dropped then.
/// </summary>
bool Wait_For_Players_To_Load(void)
{
	if (!Session.Is_Connected()) {
		return(true);
	}

	CDTimerClass<SystemTimerClass> wait_timeout;
	CDTimerClass<SystemTimerClass> timer = TIMER_SECOND * 5;

	wait_timeout = Session.ConnTimeout;
	double last_progress = Progress.Get_Current_Progress();

	for (;;) {
		Keyboard->Check();
		Call_Back();

		if (wait_timeout <= 0) {
			for (int i = 1; i < Session.Players.Count(); i++) {
				if (Progress.Get_Current_Progress(i) != 1.0) {
					DebugString("Player %s failed to make it into the game. Dropping %s\n", Session.Players[i]->Name, Session.Players[i]->Name);
					Destroy_Connection(Session.Players[i]->Player.ID, 1);
					i--;
				}
			}
			return(false);
		}

		double current_progress = Progress.Get_Current_Progress();
		if (current_progress >= 0.9995) {
			// A random map counts from 0 to 200, because it is generated first.
			Session.Update_Progress(100 + (Scen->IsRandom ? 100 : 0));
			break;
		}

		if (current_progress != last_progress) {
			wait_timeout = Session.ConnTimeout;
			last_progress = current_progress;
		}

		if (timer <= 0) {
			timer = TIMER_SECOND;
			Session.Update_Progress(100 + (Scen->IsRandom ? 100 : 0));
		}
	}
	return(true);
}


// Returns a text for the log, or NULL if there is no load screen.
static char const * Apply_Custom_Load_Screen(char const * & background, Point2D & bar)
{
	bool launched = Session.LoadScreen[0] != '\0';
	char const * name = launched ? Session.LoadScreen : Scen->LoadScreen;
	int x = launched ? Session.LoadScreenX : Scen->LoadScreenX;
	int y = launched ? Session.LoadScreenY : Scen->LoadScreenY;
	if (name[0] == '\0') {
		return(NULL);
	}

	CCFileClass file(name);
	if (!file.Is_Available()) {
		DebugString("The load screen %s is missing.\n", name);
		return(NULL);
	}

	background = name;

	int width = 0;
	int height = 0;
	// The position in the file is relative to the picture, which is centered on the screen.
	if (x > 0 && y > 0 && Read_PCX_Size(file, width, height)) {
		bar = Point2D(x, y) + Point2D((VisibleRect.Width - width) / 2, (VisibleRect.Height - height) / 2);
	}
	return(launched ? "from the launch file" : "kept by the scenario");
}


/***********************************************************************************************
 * Read_Scenario -- Reads a scenario from disk.                                                *
 *                                                                                             *
 *    This will read a scenario from disk. Use this to begin a scenario.                       *
 *    It doesn't perform any rendering, it merely sets up the system                           *
 *    with the proper data. Setting of the right game state will start                         *
 *    the scenario running.                                                                    *
 *                                                                                             *
 * INPUT:   root     -- Scenario root filename                                                 *
 *                                                                                             *
 * OUTPUT:     none                                                                            *
 *                                                                                             *
 * WARNINGS:   You must clear out the system variables before calling                          *
 *             this function. Use the Clear_Scenario() function.                               *
 *               It is assumed that Scenario is set to the current scenario number.            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/22/1991     : Created.                                                                 *
 *   02/03/1992 JLB : Uses house identification.                                               *
 *=============================================================================================*/
bool Read_Scenario(char const * fname)
{
	char name[_MAX_PATH];

	strcpy(name, fname);

	Frame = 0;

	if (TournamentTime > 0) {
		TournamentTimer = TournamentTime * TICKS_PER_MINUTE;
	}

	BStart(BENCH_SCENARIO);

	// Load the scenario file. Random maps are either .SED files or have RandomMap=yes.
	Scen->IsReadingScenario = true;
	ScenarioInit++;

	std::size_t const length = strlen(name);

	CCINIClass requested;
	bool const is_seed_file = length >= 4 && stricmp(name + length - 4, ".SED") == 0;
	bool file_read = false;
	bool random_map = false;
	if (!is_seed_file) {
		file_read = Load_Scenario_File(requested, name, true) != 0;
		if (file_read) {
			random_map = requested.Get_Bool("Basic", "RandomMap", false);
		}
	}

	Scen->IsRandom = is_seed_file || random_map;
	DebugString("Scen->IsRandom = %s\n", Scen->IsRandom ? "true" : "false");

	// Show the loading screen.
	if (!Debug_Map) {

		int players = 1;

		if (Session.Type != GAME_NORMAL && Session.Type != GAME_SKIRMISH) {
			players = Session.Players.Count();
		}

		Point2D prog_bar_pos;
		char const * background = Pick_Load_Background_Name(prog_bar_pos);
		char const * source = Apply_Custom_Load_Screen(background, prog_bar_pos);
		DebugString("Loading screen %s%s%s%s\n", background, source != NULL ? " (" : "", source != NULL ? source : "", source != NULL ? ")" : "");
		Progress.Initialize(100, players);

		char * prog_msg = NULL;
		char prog_msg_buffer[129];

		if (Session.Type == GAME_INTERNET && WestwoodOnline_Tournament) {
			sprintf(prog_msg_buffer, Fetch_String(TXT_GAME_ID), WestwoodOnline_GameID);
			prog_msg = prog_msg_buffer;
		}

		Progress.Set_Graphic_Data((players > 1) ? "PROGBARM.SHP" : "PROGBAR.SHP", background, prog_msg, prog_bar_pos);
		Progress.Display_Progress();

		if (PacketTransport != NULL && Ipx.Transport_Mode() == IPXManagerClass::TRANSPORT_DIRECT && Session.Players.Count() > 1) {
			DebugString("Setting addresses for UDP broadcast\n");
			PacketTransport->Clear_Broadcast_Addresses();

			for (int p = 1; p < Session.Players.Count(); p++) {
				DebugString("Adding broadcast address %s\n", Session.Players[p]->Address.As_String());
				PacketTransport->Set_Broadcast_Address (Session.Players[p]->Address);
			}
		}
	}

	ScenarioState state = ScenarioState::Ok;

	// Generate the random map or read the scenario.
	if (Scen->IsRandom) {
		bool loaded = true;
		if (random_map) {
			RandomMapGen.SeedData.Read_INI(requested);
		} else {
			loaded = RandomMapGen.SeedData.Load(name);
		}

		if (loaded) {
			RandomMapGen.SeedData.Fixup_Settings();

			if (random_map) {
				RandomMapGen.SeedData.Seed = Seed;
			}

			state = RandomMapGen.Generate_Random_Map(false, random_map ? &requested : NULL);
			if (state == ScenarioState::Ok) {
				Multiplayer_Last_Minute_Fixups();
			}
		} else {
			state = ScenarioState::NotRead;
		}
		strcpy(Scen->ScenarioName, name);
	} else if (file_read) {
		strcpy(Scen->ScenarioName, name);
		state = Read_Scenario_INI(requested);
	} else {
		DebugString("Scenario ini load failed!\n");
		state = ScenarioState::NotRead;
	}

	// Show the error.
	if (state != ScenarioState::Ok) {
		char message[_MAX_PATH + 256];
		char const * text = NULL;

		if (state == ScenarioState::TerrainDamaged) {
			char const * damaged = Fetch_String(TXT_SCENARIO_DATA_DAMAGED);
			if (damaged[0] != '\0') {
				snprintf(message, sizeof(message), damaged, name);
				text = message;
			}
		}

		if (text == NULL) {
			text = Fetch_String(TXT_UNABLE_READ_SCENARIO);
		}

		DebugString("Error - %s\n", text);
		WWMessageBox().Process(text, TXT_OK);

		BEnd(BENCH_SCENARIO);
		ScenarioInit--;
		Scen->IsReadingScenario = false;
		return(false);
	}


	/*
	**	For multiplayer games, initialize the inter-player message system.
	**	Do this after loading the scenario, so the map's upper-left corner is
	**	properly set.
	*/
	Session.Messages.Init(
		TacticalRect.X, TacticalRect.Y,	// x,y for messages
		6, 										// max # msgs
		MAX_MESSAGE_LENGTH - 14,			// max msg length
		7 * 2,									// font height in pixels
		-1, -1, 									// x,y for edit line (appears above msgs)
		0,//BG		1,							// enable edit overflow
		20,										// min,
		MAX_MESSAGE_LENGTH - 14,			// max for trimming overflow
		TacticalRect.Width);					// Width in pixels of buffer

	Fill_In_Data();

	Session.Update_Progress(100 + (Scen->IsRandom ? 100 : 0));

	Session.SawGameCompletion = false;
	Session.OutOfSync = false;
	Sync_Report_Reset();
	Sync_Recorder_Arm();

	bool all_loaded = Wait_For_Players_To_Load();

	if (Session.Type == GAME_INTERNET) {
		Session.Init_Fixed_Alliances();
	}

	ScenarioInit--;

	if (!Debug_Map) {
		if (all_loaded) {

			Call_Back();
			double progress = Progress.Get_Current_Progress();

			while (progress < 1.0) {
				for (int i = 0; i < Session.Players.Count(); i++) {
					Progress.Set_Progress_Percent(i, 100);
				}
				progress = Progress.Get_Current_Progress();
			}
		}
	}

	Scen->IsReadingScenario = false;

	Progress.End();

	BEnd(BENCH_SCENARIO);

	return(true);
}


/***********************************************************************************************
 * Fill_In_Data -- Recreate all data that is not loaded with scenario.                         *
 *                                                                                             *
 *    This routine is called after the INI file for the scenario has been processed. It will   *
 *    infer the game state from the scenario INI data.                                         *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   10/07/1992 JLB : Created.                                                                 *
 *=============================================================================================*/
void Fill_In_Data(void)
{
	/*
	**	The basic scenario data load does not contain the full set of
	**	game data. We now must fill in the missing pieces.
	*/
	ScenarioInit++;
	int index;
	for (index = 0; index < Buildings.Count(); index++) {
		Buildings[index]->Update_Buildables();
	}

	Map.Flag_To_Redraw(GS_REDRAW_ALL);

	/*
	**	Since the sidebar starts up activated, adjust the home start position so that
	**	the right edge of the map will still be visible.
	*/
	if (!Debug_Map) {
		Map.SidebarClass::Activate(1);

		if (Session.Type == GAME_NORMAL) {
			bool flag = Environment.Globals[0];
			Cell view = Scen->Get_Waypoint_Cell(flag ? Scen->AltHome : Scen->Home);
			if (view == CELL_NONE) {
				view = Cell((Map.PlayRect.Width + Map.PlayRect.Height) / 2, (Map.PlayRect.Width + Map.PlayRect.Height) / 2);
			}

			Scen->Views[0] = Scen->Views[1] = Scen->Views[2] = Scen->Views[3] = view;
			Coord coord = Coord(view);
			coord.Z = Map.Get_Height_GL(coord);
			Map.Set_Tactical_Position(coord);
		}
	}

	/*
	**	Handle any data resetting that can be safely inferred from the actual
	**	data that has been loaded.
	*/
	/*
	**	Distribute the trigger pointers to the appropriate working lists.
	*/
	for (index = 0; index < TagTypes.Count(); index++) {
		TagTypeClass * tp = TagTypes[index];

		if (tp->Attaches_To() & ATTACH_MAP) {
			MapTags.Add(Find_Or_Make(tp));
		}

		if (tp->Attaches_To() & ATTACH_GENERAL) {
			LogicTags.Add(Find_Or_Make(tp));
		}

		if (tp->Attaches_To() & ATTACH_HOUSE) {
			TagClass * tt = Find_Or_Make(tp);
			HouseClass * owner = tt->Class->FirstTrigger->House;
			if (owner != NULL) {
				owner->HouseTags.Add(tt);
			}
		}
	}

	ScenarioInit--;

#ifdef DO_CARRYOVERS
	/*
	**	If inheriting from a previous scenario was indicated, then create the carry over
	**	objects at this time.
	*/
	if (Scen->IsToInherit) {
		CarryoverClass * cptr = Carryover;

		while (cptr != NULL) {
			cptr->Create();
			cptr = (CarryoverClass *)cptr->Get_Next();
		}
	}
#endif

	/*
	**	The "allow win" action is a special case that is handled here. The total number
	**	of triggers that have this action must be recorded.
	*/
	for (index = 0; index < TagTypes.Count(); index++) {
		TagTypeClass * tp = TagTypes[index];
		if (tp->Is_Allow_Win() && tp->FirstTrigger->House != NULL) {
			tp->FirstTrigger->House->Blockage++;
		}
	}

	/*
	**	Move available money to silos, if the scenario flag so indicates.
	*/
	if (Scen->IsMoneyTiberium) {
		for (int house = 0; house < Houses.Count(); house++) {
			HouseClass * hptr = Houses[house];

			if (hptr != NULL) {
				int money = hptr->Available_Money();
				TiberiumClass const * tib = Tiberiums[0];

				while (money > tib->CreditValue && hptr->Available_Storage() > 0) {
					hptr->Harvested(1, TiberiumType(0), INCOME_STARTING_FILL_SILOS);
					money -= tib->CreditValue;
				}
			}
		}
	}

	Map.All_To_Look(true);
	WaveClass::Init_Statics();

	/*
	**	Reset the movement zones according to the terrain passability.
	*/
	Map.Reset_Iterator();
	CellClass * cellptr = Map.Iterate();

	while (cellptr) {
		cellptr->Recalc_Attributes();
		cellptr = Map.Iterate();
	}

	Map.Compute_Zone_Connections();
	Map.Zone_Reset();
	Map.Reset_All_Subzones();
	Map.Set_WasUnderBridge_Flags();

	if (GasSystem == NULL) {
		GasSystem = new ParticleSystemClass(ParticleSystemTypes[ParticleSystemTypeClass::From_Name("GasCloudSys")], Cell(10, 10));
	}
}


/***********************************************************************************************
 * Post_Load_Game -- Fill in an inferred data from the game state.                             *
 *                                                                                             *
 *    This routine is typically called after a game has been loaded. Some working data lists   *
 *    can be rebuild from the game state. This working data is rebuilt rather than being       *
 *    stored with the game data file.                                                          *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   Although it is safe to call this routine whenever, it is only needed after a    *
 *             game load.                                                                      *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   11/30/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void Post_Load_Game(void)
{
	BuildingTypeClass::Post_Load_Game();
	WaveClass::Init_Statics();
	TiberiumClass::Post_Load_Game();
	VeinholeMonsterClass::Init(Scen->Theater);

	Map.Post_Load_Radar_Fixup();

	TechnoClass::ActionLineTimer.Stop();
	TechnoClass::ActionLineTimer.Start();

	Search.Update_Map_Dimensions(Map.PlayRect);

	IonStormClass::Apply_Secondary_Effect(false);

	AnimClass::Post_Load_Game();

	Map.Flag_To_Redraw(GS_REDRAW_ALL);
	Main_Window_Request_Repaint();
}


/***********************************************************************************************
 * Clear_Scenario -- Clears all data in preparation for scenario load.                         *
 *                                                                                             *
 *    This routine will clear out all data specific to a scenario in                           *
 *    preparation for a subsequent scenario data load. This will free                          *
 *    all units, animations, and icon maps.                                                    *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/22/1991     : Created.                                                                 *
 *   03/21/1992 JLB : Changed buffer allocations, so changes memset code.                      *
 *   07/13/1995 JLB : End count down moved here.                                               *
 *=============================================================================================*/
void Clear_Scenario(void)
{
	Stop_All_Sound_Effects();
	Sync_Recorder_Disarm();
	StateHash::Clear_Start();
	Launcher.Finish_Recording(Launch::ScenarioEnd::LEFT);
	UI_Diplomacy_Close();
	OptionsMenuRequested = false;

	int index;

	Scen->UniqueID = 1000 * 1000;

	PlayerPtr = NULL;

	Scen->Reset();
	TutorialText.Clear_Overrides();

	IonStormClass::Ion_Storm_End();

	// Delete_All_Objects deletes everything in AbstractTypes. The tile types stay loaded, so take
	// them out first.
	for (index = AbstractTypes.Count() - 1; index >= 0; index--) {
		AbstractTypeClass * abstype = AbstractTypes[index];
		if (abstype->What_Am_I() == RTTI_ISOTILETYPE) {
			AbstractTypes.Delete_Index(index);
		}
	}
	Delete_All_Objects();
	Reset_Selection_Filters();
	Chat_Reset_Filters();
	for (index = 0; index < IsometricTileTypes.Count(); index++) {
		AbstractTypes.Add(IsometricTileTypes[index]);
	}

	Map.Free_Cells();

	Map.ZoneConnections.Clear();

	TagClass::Delete_All();

	for (index = 0; index < ARRAY_SIZE(Scen->GlobalFlags); index++) {
		Scen->Set_Global_To(index, false);
	}

	Scen->IsGlobalChanged = false;

	delete TacticalMap;
	TacticalMap = new Tactical;
	TacticalMap->Reset_Dirty_Rectangles();

	LightSourceClass::Recalc = false;
	while (Objects.Count()) {
		delete Objects[0];
	}

	LightSourceClass::Recalc = true;

	while (TagTypes.Count()) {
		delete TagTypes[0];
	}

	MapTags.Clear();
	LogicTags.Clear();
	UnitRepairFacilities.Clear();


	LightSourceClass::Reset();
	IonStormClass::Init();
	EMPulseClass::Reset();
	VeinholeMonsterClass::Reset();
	CellClass::Reset_Clear_Icon_Pattern();

	TiberiumClass::Deinit_Tiberium_Spread_System();
	TiberiumClass::Deinit_Tiberium_Growth_System();

	/*
	**	Call everyone's Init routine, except the Map's; for the Map, only call
	**	MapClass::Init, which clears the Cell array.  The Display::Init requires
	**	a Theater argument, and the theater is not known at this point; also, it
	**	would reload MixFiles, which isn't desired.  Display::Read_INI calls its
	**	own Init, which will Init the entire Map hierarchy.
	*/
	Map.PlayRect = Rect(0, 0, 0, 0);
	DebugString("Map.Init_Clear()\n");
	Map.Init_Clear();
	DebugString("Logic.Init()\n");
	Logic.Init();

	DebugString("CurrentObjects.Clear()\n");
	CurrentObject.Clear();
	ControlGroups.Clear();

	DebugString("Scen->Clear_All_Waypoints()\n");
	Scen->Clear_All_Waypoints();

	DebugString("Init_Campaigns()\n");
	Init_Campaigns();

	if (GasSystem) {
		GasSystem->Clear_System();
		delete GasSystem;
		GasSystem = NULL;
	}

	Scen->UniqueID = 1000 * 1000;

	Set_Speech_State(true);
}


/***********************************************************************************************
 * Do_Win -- Display winning congratulations.                                                  *
 *                                                                                             *
 *    Perform the win the mission process. This will display any winning movies and the score  *
 *    screen. Followed by the map selection screen and then the load of the new scenario.      *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   08/05/1992 JLB : Created.                                                                 *
 *   01/01/1995 JLB : Carries money forward into next scenario.                                *
 *=============================================================================================*/
void Do_Win(void)
{
	if (Session.Is_Connected()) {
		Wait_For_End_Of_Queue();
	}

	ScenarioActive = false;
	TacticalActive = false;

	Scen->ElapsedTimer.Stop();
	Stop_Ingame_Movie();

	Map.Set_Default_Mouse(MOUSE_NORMAL);
	Hide_Mouse();
	IonStormClass::Stop_Audio();
	Theme.Queue_Song(THEME_QUIET);

	/*
	**	If this is a multiplayer game, clear the game's name so we won't respond
	**	to game queries any more (in Call_Back)
	*/
	if (Session.Type != GAME_NORMAL) {
		Session.GameName[0] = 0;
	}

	/*
	**	Stop here if this is a multiplayer game.
	*/
	if (Session.Type != GAME_NORMAL) {
		Session.GamesPlayed++;

		if (Session.SkipScoreScreen || Scen->IsSkipScore) {
			DebugString("Passing over the score screen.\n");
		} else {
			Multi_Score_Presentation();
		}

		Session.CurGame++;
		if (Session.CurGame >= MAX_MULTI_GAMES) {
			Session.CurGame = MAX_MULTI_GAMES - 1;
		}

		// Skipping this movie only skips it for this player.
		MovieSkip::LocalScope local;
		Play_Movie(Scen->WinMovie);

		GameActive = false;
		Show_Mouse();
		return;
	}

	Play_Movie(Scen->WinMovie);

	/*
	**	If the score presentation should be performed, then do
	**	so now.
	*/
	Keyboard->Clear();

	if (!Scen->IsSkipScore) {
		ScoreClass().Presentation();
	}

	if (Scen->PostScoreMovie != VQ_NONE) {
		Play_Movie(Scen->PostScoreMovie);
	}
	if (Scen->PreMapSelectMovie != VQ_NONE) {
		Play_Movie(Scen->PreMapSelectMovie);
	}

	if (Scen->IsOneTimeOnly) {
		GameActive = false;
		Show_Mouse();
		return;
	}

	/*
	**	If this scenario is flagged as ending the game then print the credits and exit.
	*/
	if (Scen->IsEndOfGame) {
		if (Scen->Campaign != CAMPAIGN_NONE) {
			Play_Movie(Campaigns[Scen->Campaign]->FinalMovie);
		}
		Show_Who_Was_Responsible();
#ifdef _DEMO
		Load_Title_Page("tsdemoss.pcx", true);
		Keyboard->Clear();
		Keyboard->Get();
#endif
		GameActive = false;
		Show_Mouse();
		return;
	}

	/*
	** Hack section.  If it's allied scenario 10, variation A, then skip the
	** score and map selection, don't increment scenario, and set it to
	** variation B.
	*/
	char const * next = Scen->ScenarioName;
	if (Scen->IsNoMapSel) {
#ifdef _DEMO
		if (Scen->GlobalFlags[1].Value) {
			strcpy(Scen->ScenarioName, Scen->AltNextScenarioName);
		} else {
			strcpy(Scen->ScenarioName, Scen->NextScenarioName);
		}
#else
		if (Scen->GlobalFlags[1].Value) {
			next = Map_Select_Advance(Scen, Scen->AltNextScenarioName);
		} else {
			next = Map_Select_Advance(Scen, Scen->NextScenarioName);
		}
#endif
	} else {
		Show_Mouse();
		next = Map_Selection(Scen);
		Hide_Mouse();
	}

	Keyboard->Clear();

	Show_Mouse();

	// Without a campaign, there is no first mission to go back to.
	if (next == NULL && Scen->Campaign == CAMPAIGN_NONE) {
		GameActive = false;
		return;
	}

	Environment.Store();

	Scen->Scenario++;

	/*
	**	Generate a new scenario filename
	*/
	Start_Scenario(Scen->ScenarioName, true, Scen->Campaign);
	Environment.Restore();

	Map.Render();
}


/***********************************************************************************************
 * Do_Lose -- Display losing comments.                                                         *
 *                                                                                             *
 *    Performs the lose mission processing. This will generally display a "would you like      *
 *    to replay" dialog and then either reload the scenario or set flags such that the main    *
 *    menu will appear.                                                                        *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   08/05/1992 JLB : Created.                                                                 *
 *=============================================================================================*/
void Do_Lose(void)
{
	if (Session.Is_Connected()) {
		Wait_For_End_Of_Queue();
	}

	ScenarioActive = false;
	TacticalActive = false;

	Scen->ElapsedTimer.Stop();
	Stop_Ingame_Movie();

	Map.Set_Default_Mouse(MOUSE_NORMAL);
	Hide_Mouse();

	IonStormClass::Stop_Audio();
	Theme.Queue_Song(THEME_QUIET);

	/*
	**	If this is a multiplayer game, clear the game's name so we won't respond
	**	to game queries any more (in Call_Back)
	*/
	if (Session.Type != GAME_NORMAL) {
		Session.GameName[0] = 0;
	}

	/*
	**	Announce win to player.
	*/
	int timeout = TickCount + (TIMER_SECOND * 5);

	while (Is_Speaking() && (timeout > TickCount)) {
		Call_Back();
	}

	Stop_Speaking();

	/*
	**	Stop here if this is a multiplayer game.
	*/
	if (Session.Type != GAME_NORMAL) {
		Session.GamesPlayed++;

		if (Session.SkipScoreScreen || Scen->IsSkipScore) {
			DebugString("Passing over the score screen.\n");
		} else {
			Multi_Score_Presentation();
		}

		Session.CurGame++;

		if (Session.CurGame >= MAX_MULTI_GAMES) {
			Session.CurGame = MAX_MULTI_GAMES - 1;
		}

		MovieSkip::LocalScope local;
		Play_Movie(Scen->LoseMovie);
		GameActive = false;
		Show_Mouse();
		return;
	}

	Play_Movie(Scen->LoseMovie);

	/*
	**	Start same scenario again
	*/
	Draw_Menu_Background();
	Show_Mouse();

	if (!WWMessageBox().Process(TXT_TO_REPLAY, TXT_YES, TXT_NO)) {
		Keyboard->Clear();
		Start_Scenario(Scen->ScenarioName, false, Scen->Campaign);
		Environment.Restore();

		Map.Render();
	} else {
		GameActive = false;
	}
}


/***********************************************************************************************
 * Do_Restart -- Handle the restart mission process.                                           *
 *                                                                                             *
 *    This routine is called in the main game loop when the mission must be restarted. This    *
 *    routine will throw away the current game and reload the appropriate mission. The         *
 *    game will "resume" at the start of the mission.                                          *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   08/24/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
void Do_Restart(void)
{
	ScenarioActive = false;
	TacticalActive = false;

	Scen->ElapsedTimer.Stop();
	Stop_Ingame_Movie();

	/*
	**	Start a timer going, before we restart the scenario
	*/
	CDTimerClass<SystemTimerClass> timer;
	timer = TICKS_PER_SECOND * 4;
	IonStormClass::Stop_Audio();
	Theme.Queue_Song(THEME_QUIET);

	Map.Set_Default_Mouse(MOUSE_NORMAL);
	Keyboard->Clear();

	Start_Scenario(Scen->ScenarioName, false, Scen->Campaign);
	Environment.Restore();

	/*
	**	Make sure the message stays displayed for at least 1 second
	*/
	while (timer > 0) {
		Call_Back();
	}
	Keyboard->Clear();

	Map.Render();
}


void Do_Abort(void)
{
	ScenarioActive = false;
	TacticalActive = false;

	Scen->ElapsedTimer.Stop();
	Scen->Scenario = 1;

	Stop_Ingame_Movie();
	Keyboard->Clear();

	Map.Set_Default_Mouse(MOUSE_NORMAL);
	IonStormClass::Stop_Audio();
	Theme.Queue_Song(THEME_QUIET);

	Stop_Speaking();
	Speak(VOX_CONTROL_EXIT);

	// Wait up to 20 seconds for the speech to end.
	int timeout = TickCount + (TICKS_PER_SECOND * 20);

	while (Is_Speaking() && timeout > TickCount) {
		Call_Back();
	}

	Stop_Speaking();
	GameActive = false;
}


void ScenarioClass::Set_Scenario_Name(char const * name)
{
	if (name != NULL) {
		strncpy(ScenarioName, name, sizeof(ScenarioName));
		ScenarioName[ARRAY_SIZE(ScenarioName) - 1] = '\0';
	}
}


static int Load_Held_Scenario_File(CCINIClass & ini, char const * name, bool withdigest)
{
	DebugString("Load_Held_Scenario_File - %s read from the held copy (%d bytes)\n", name, Scen->SourceFile.Size());

	BufferStraw straw(Scen->SourceFile.Data(), Scen->SourceFile.Size());
	return(ini.Load(straw, withdigest, false, name));
}


/// <summary>
/// Returns false if the file is missing or empty.
/// </summary>
bool Read_Map_File(char const * name, std::vector<char> & bytes)
{
	bytes.clear();

	CCFileClass file(name);
	if (!file.Is_Available() || !file.Open(FileClass::READ)) {
		return(false);
	}

	int const size = file.Size();
	if (size > 0) {
		bytes.resize(size);
		int const read = file.Read(bytes.data(), size);
		bytes.resize(read > 0 ? read : 0);
	}
	file.Close();
	return(!bytes.empty());
}


// Keeps the file in Scen->SourceFile. Later loads of the same scenario use that copy.
static int Load_Scenario_File(CCINIClass & ini, char const * name, bool withdigest)
{
	if (Scen->SourceFile.Matches(name)) {
		return(Load_Held_Scenario_File(ini, name, withdigest));
	}

	std::vector<char> bytes;
	if (!Read_Map_File(name, bytes)) {
		DebugString("Load_Scenario_File - %s is not available\n", name);
		return(0);
	}
	DebugString("Load_Scenario_File - %s read from the file (%d bytes)\n", name, (int)bytes.size());

	BufferStraw straw(bytes.data(), (int)bytes.size());
	int result = ini.Load(straw, withdigest, false, name);
	if (result != 0) {
		Scen->SourceFile.Assign(name, std::move(bytes));
	}
	return(result);
}


SideType Side_For_Player(void)
{
	HousesType house = Scen->PlayerHouse;
	if (house >= HOUSE_FIRST && house < HouseTypes.Count() && HouseTypes[house]->Side != SIDE_NONE) {
		return(HouseTypes[house]->Side);
	}
	return(SIDE_FIRST);
}


char const * Pick_Load_Background_Name(Point2D & pos)
{
	// Two for GDI and two for Nod in each resolution: 400, 480 and 600.
	static char _backgrounds[12][13] = {
		"LOAD400C.PCX",
		"LOAD400D.PCX",
		"LOAD400A.PCX",
		"LOAD400B.PCX",
		"LOAD480C.PCX",
		"LOAD480D.PCX",
		"LOAD480A.PCX",
		"LOAD480B.PCX",
		"LOAD600C.PCX",
		"LOAD600D.PCX",
		"LOAD600A.PCX",
		"LOAD600B.PCX"
	};

	int player = 0;

	if (Session.Type == GAME_NORMAL) {
		if (Scen->Campaign != CAMPAIGN_NONE) {
			CampaignClass * campaign = Campaigns[Scen->Campaign];
			player = campaign->CDNumber;

			if (player > 1) {
				player = 0;
				if (strstr(campaign->ScenarioName, "GDI") == 0) {
					player = 1;
				}
			}
		}
	} else if (Session.PlayerHouse >= HOUSE_FIRST && Session.PlayerHouse < HouseTypes.Count()) {
		player = HouseTypes[Session.PlayerHouse]->Side;
	}

	if (player < 0 || player > 1) {
		player = 0;
	}

	int choice = (player << 1) + Sim_Random_Pick(0, 1);

	if (VisibleRect.Width == 640) {
		if (VisibleRect.Height == 480) {
			if (Session.Type == GAME_NORMAL || Session.Type == GAME_SKIRMISH) {
				pos = Point2D(440, 189);
			} else {
				pos = Point2D(570, 180);
			}
			if (player == 1) {
				pos += Point2D(-4, 10);
			} else {
				pos += Point2D(-4, 3);
			}

			return(_backgrounds[choice + 4]);
		}
	}

	if (VisibleRect.Width >= 800 && VisibleRect.Height >= 600) {
		if (Session.Type == GAME_NORMAL || Session.Type == GAME_SKIRMISH) {
			pos = Point2D(550, 236);
		} else {
			pos = Point2D(715, 230);
		}

		int x_adjust = (VisibleRect.Width - 800) / 2;
		int y_adjust = (VisibleRect.Height- 600) / 2;

		pos += Point2D(x_adjust, y_adjust);

		if (player == 1) {
			pos += Point2D(-4, 10);
		} else {
			pos += Point2D(-4, 3);
		}

		return(_backgrounds[choice + 8]);
	}

	if (Session.Type == GAME_NORMAL || Session.Type == GAME_SKIRMISH) {
		pos = Point2D(440, 158);
	} else {
		pos = Point2D(570, 155);
	}

	if (player == 1) {
		pos += Point2D(-4, 10);
	} else {
		pos += Point2D(-4, 3);
	}

	return(_backgrounds[choice]);
}


void Multiplayer_Last_Minute_Fixups(bool official)
{
	Call_Back();

	/*
	**	Units must be created for each house.  If bases are ON, this routine
	**	will create an MCV along with the units; otherwise, it will just create
	**	a whole bunch of units.  Session.Options.UnitCount is the total # of units
	**	to create.
	*/
	if (!Debug_Map) {
		int save_init = ScenarioInit;			// turn ScenarioInit off
		ScenarioInit = 0;
		Create_Units(official);
		ScenarioInit = save_init;				// turn ScenarioInit back on
	}
	Session.Update_Progress(93);
	Call_Back();

	/*
	**	Place crates if random crates are enabled for
	**	this scenario.
	*/
	if (Session.Options.Goodies) {
		int count = std::max(Rule->CrateMinimum, Session.NumPlayers);
		count = std::min(count, Rule->CrateMaximum);
		for (int index = 0; index < count; index++) {
			Map.Place_Random_Crate();
		}
	}
	Call_Back();

	/*
	**	Compute my starting location as the average Coord of all my stuff.
	*/
	Map.Compute_Start_Pos();

	HouseClass * special_hptr = House_From_HousesType(HouseTypeClass::From_Name("Special"));

	for (int i = 0; i < Houses.Count(); i++) {
		Houses[i]->Base.House = Houses[i];

		if (!Houses[i]->IsHuman && !Houses[i]->Class->IsMultiplayPassive) {

			Houses[i]->PickEnemyTimer = Rule->AIHateDelays[Houses[i]->Difficulty];

			int available_money = Houses[i]->Available_Money();
			Houses[i]->Refund_Money((int)((Rule->MultiplayerAICreditMultipliers[Houses[i]->Difficulty] / 100.0) * available_money), INCOME_STARTING_MULTIPLIER);
		}

		if (Houses[i]->Class->IsMultiplayPassive) {
			Houses[i]->Class->IsWallOwner = false;
		} else {
			Houses[i]->Class->IsWallOwner = true;
		}

		if (Houses[i] != special_hptr) {
			Houses[i]->Make_Ally(special_hptr);
			special_hptr->Make_Ally(Houses[i]);
		}
	}
}


ScenarioState Read_Scenario_INI(CCINIClass const & ini, bool is_mapgen)
{
	char buffer[32];

	ScenarioInit++;

	DebugString("Clearing old scenario\n");
	Clear_Scenario();

	if (is_mapgen) {
		Scen->SourceFile.Clear();
	}

	if (Session.Type == GAME_NORMAL) {
		Scen->Difficulty = Session.CampaignDifficulty;
		Scen->CDifficulty = Session.CampaignCDifficulty;
		Scen->Special.IsFogOfWar = false;
		Special.IsFogOfWar = false;
	} else {
		Scen->Difficulty = (DiffType)Session.Options.AIDifficulty;
		Scen->CDifficulty = (DiffType)(DIFF_COUNT - 1 - Scen->Difficulty);
		Scen->Special.IsFogOfWar = Session.Options.FogOfWar;
		Special.IsFogOfWar = Session.Options.FogOfWar;
	}

	Scen->Special.IsScrapMetal = Session.Options.ScrapMetal;
	Special.IsScrapMetal = Session.Options.ScrapMetal;

	char const * const BASIC = "Basic";
	Scen->InitTime = ini.Get_Int(BASIC, "InitTime", 10000);
	bool official = ini.Get_Bool(BASIC, "Official", false);

	if (Session.Type == GAME_NORMAL) {
		Disable_Addon(ADDON_ANY);
		Scen->RequiredAddOn = (AddonType)ini.Get_Int(BASIC, "RequiredAddOn", ADDON_BASE_GAME);
		Set_Required_Addon(Scen->RequiredAddOn);
		if (!Addon_Installed(Scen->RequiredAddOn)) {
			ScenarioInit--;
			return(ScenarioState::NotRead);
		}
		Enable_Addon(Scen->RequiredAddOn);
	} else {
		Scen->RequiredAddOn = Get_Required_Addon();
	}

	/*
	**
	*/
	Session.Update_Progress(3);
	Swizzler.Discard();

	/*
	**
	*/
	DebugString("Creating new tactical map\n");
	if (TacticalMap != NULL) {
		delete TacticalMap;
	}

	TacticalMap = new Tactical;
	TacticalMap->Set_View_Dimensions(TacticalRect);

	/*
	**
	*/
	DebugString("Initializing Theater\n");
	Scen->Theater = ini.Get_TheaterType("Map", "Theater", THEATER_FIRST);
	Init_Theater(Scen->Theater);

	Session.Update_Progress(30);

	// Clear_Scenario deleted the countries and sides, but the player's side is needed before the
	// rules are read.
	Prepare_Side_Roster();

	if (Session.Type == GAME_NORMAL) {
		ini.Get_String(BASIC, "Player", "GDI", buffer, sizeof(buffer));
		HousesType player = HouseTypeClass::From_Name(buffer);
		Scen->PlayerHouse = player != HOUSE_NONE ? player : HOUSE_FIRST;
	} else {
		Scen->PlayerHouse = Session.PlayerHouse;
	}

	SideType playerside = Side_For_Player();
	DebugString("Calling Prep_For_Side()\n");
	if (Prep_For_Side_Or_First(playerside) == SIDE_NONE) {
		ScenarioInit--;
		return(ScenarioState::NotRead);
	}
	Scen->PlayerSide = playerside;

	if (Session.LoadScreen[0] != '\0') {
		strncpy(Scen->LoadScreen, Session.LoadScreen, sizeof(Scen->LoadScreen));
		Scen->LoadScreen[ARRAY_SIZE(Scen->LoadScreen) - 1] = '\0';
		Scen->LoadScreenX = Session.LoadScreenX;
		Scen->LoadScreenY = Session.LoadScreenY;
	}
	Scen->SpeechSide = playerside;

	/*
	**
	*/
	DebugString("Initializeing Rules\n");
	Rule->Initialize(*RuleINI);
	Session.Update_Progress(35);
	Call_Back();

	/*
	**
	*/
	if (Session.Type == GAME_NORMAL) {
		Scen->SpeechSide = ini.Get_Side("Basic", "SpeechSide", Scen->SpeechSide);
	}

	/*
	**
	*/
	DebugString("Calling Prep_Speech_For_Side()\n");
	Scen->SpeechSide = Prep_Speech_For_Side_Or_First(Scen->SpeechSide);
	if (Scen->SpeechSide == SIDE_NONE) {
		ScenarioInit--;
		return(ScenarioState::NotRead);
	}

	/*
	**
	*/
	DebugString("Calling Scen->Read_Global_INI(*RuleINI);\n");
	Scen->Read_Global_INI(*RuleINI);
	Call_Back();

	/*
	**
	*/
	DebugString("Calling Rule->Addition() with scenario overrides\n");
	Rule->Addition(ini);
	DebugString("Finished Rule->Addition() with scenario overrides\n");
	TutorialText.Read_Overrides(ini);
	Session.Update_Progress(45);

	/*
	**	Init the Scenario CRC value
	*/
	ScenarioCRC = 0;
#ifdef TOFIX
	len = strlen(buffer);
	for (int i = 0; i < len; i++) {
		val = (unsigned char)buffer[i];
		Add_CRC(&ScenarioCRC, (unsigned int)val);
	}
#endif

	/*
	**	Read in the specific information for each of the house types.  This creates
	**	the houses of different types.
	*/
	if (Session.Type == GAME_NORMAL) {
		DebugString("Reading in scenario house types\n");
		HouseClass::Read_All(ini);
	}
	Session.Update_Progress(50);

	/*
	**
	*/
	if (Scen->Read_INI(ini) == false) {
		ScenarioInit--;
		return(ScenarioState::NotRead);
	}

	Session.Update_Progress(58);

	/*
	**
	*/
	if (Session.Type != GAME_NORMAL && !Session.Options.BridgeDestruction) {
		Special.IsDestroyBridges = Session.Options.BridgeDestruction;
	}
	Special.Apply_To_Game();

	Call_Back();

	/*
	**	Read the Waypoint entries.
	*/
	Scen->Read_Waypoints(ini);

	if (Session.Type != GAME_NORMAL && !is_mapgen && !Debug_Map) {
		Assign_Start_Positions(official);
		Read_Spawn_Houses(ini);
	}

	/*
	**	Read in the team-type data. The team types must be created before any
	**	triggers can be created.
	*/
	TeamTypeClass::Read_All(AIINI, SCOPE_GLOBAL);
	if (Addon_Enabled(ADDON_FIRESTORM) == true) {
		TeamTypeClass::Read_All(FSAIINI, SCOPE_GLOBAL);
	}
	TeamTypeClass::Read_All(ini, SCOPE_LOCAL);

	/*
	**
	*/
	ScriptTypeClass::Read_All(AIINI, SCOPE_GLOBAL);
	if (Addon_Enabled(ADDON_FIRESTORM) == true) {
		ScriptTypeClass::Read_All(FSAIINI, SCOPE_GLOBAL);
	}
	ScriptTypeClass::Read_All(ini, SCOPE_LOCAL);

	/*
	**
	*/
	TaskForceClass::Read_All(AIINI, SCOPE_GLOBAL);
	if (Addon_Enabled(ADDON_FIRESTORM) == true) {
		TaskForceClass::Read_All(FSAIINI, SCOPE_GLOBAL);
	}
	TaskForceClass::Read_All(ini, SCOPE_LOCAL);

	/*
	**	Read in the trigger data. The triggers must be created before any other
	**	objects can be initialized.
	*/
	TriggerTypeClass::Read_All(ini);
	TagTypeClass::Read_All(ini);

	AITriggerTypeClass::Read_All(AIINI, SCOPE_GLOBAL);
	if (Addon_Enabled(ADDON_FIRESTORM) == true) {
		AITriggerTypeClass::Read_All(FSAIINI, SCOPE_GLOBAL);
	}
	AITriggerTypeClass::Read_All(ini, SCOPE_LOCAL);

	Session.Update_Progress(60);

	/*
	**	Read in the map control values. This includes dimensions
	**	as well as theater information.
	*/
	if (!Map.Read_INI(ini)) {
		ScenarioInit--;
		return(ScenarioState::TerrainDamaged);
	}
	Call_Back();

	/*
	**
	*/
	TubeClass::Read_INI(ini);

	BuildingTypeClass::Post_Read_Tile_Fixup();

	Map.Flag_To_Redraw(GS_REDRAW_ALL);

	Session.Update_Progress(70);

	Call_Back();

	/*
	**	Read in any normal overlay objects.
	*/
	OverlayClass::Read_INI(ini);
	Call_Back();

	/*
	**
	*/
	Map.Reset_Iterator();
	CellClass * cptr = Map.Iterate();
	while (cptr) {
		cptr->Remove_Steep_Slope_Tiberium();
		cptr->Recalc_Attributes();
		cptr = Map.Iterate();
	}

	/*
	**
	*/
	OverlayClass::Post_Read_Vein_Fixups();

	/*
	**	Read in and place the 3D terrain objects.
	*/
	TerrainClass::Read_INI(ini);
	Call_Back();

	/*
	**
	*/
	VeinholeMonsterClass::Init_Vein_Growth_System(true);
	TiberiumClass::Init_Tiberium_Growth_System();
	TiberiumClass::Init_Tiberium_Spread_System();
	Session.Update_Progress(72);

	/*
	**
	*/
	Map.Compute_Radar_Image();

	/*
	**	Read in and place the units (all sides).
	*/
	UnitClass::Read_INI(ini);
	Call_Back();
	Session.Update_Progress(74);

	AircraftClass::Read_INI(ini);
	Call_Back();

	/*
	**	Read in and place the infantry units (all sides).
	*/
	InfantryClass::Read_INI(ini);
	Call_Back();
	Session.Update_Progress(76);

	LightSourceClass::Recalc = false;

	/*
	**	Read in and place all the buildings on the map.
	*/
	BuildingClass::Read_INI(ini);
	Call_Back();
	Session.Update_Progress(78);

	LightSourceClass::Recalc = true;

	Call_Back();

	/*
	**	Read in any smudge overlays.
	*/
	SmudgeClass::Read_INI(ini);
	Call_Back();

	/*
	**
	*/
	// Apply the rules of the map again and read its name and briefing from MISSION.INI.
	CCINIClass mini;
	CCFileClass cfile;
	bool rules_reread = false;

	if (Session.Type == GAME_NORMAL) {
		_splitpath(Scen->ScenarioName, NULL, NULL, buffer, NULL);
		strcat(buffer, ".INI");
		cfile.Set_Name(buffer);

		if (Scen->SourceFile.Matches(buffer)) {
			Load_Held_Scenario_File(mini, buffer, false);
			Rule->Addition(mini);
			rules_reread = true;
		} else if (cfile.Is_Available() == true) {
			mini.Load(cfile, false);
			Rule->Addition(mini);
			rules_reread = true;
		}

		cfile.Close();
		if (Scen->RequiredAddOn > ADDON_FIRST) {
			char fname[32];
			sprintf(fname, "MISSION%1d.INI", Scen->RequiredAddOn);
			cfile.Set_Name(fname);
		} else {
			cfile.Set_Name("MISSION.INI");
		}

		if (cfile.Is_Available() == true) {
			mini.Load(cfile, false);

			if (mini.Is_Present(Scen->ScenarioName, "Name")) {
				mini.Get_String(Scen->ScenarioName, "Name", "", Scen->Description, sizeof(Scen->Description));
			}

			if (mini.Is_Present(Scen->ScenarioName, "Briefing")) {
				mini.Get_String(Scen->ScenarioName, "Briefing", "", buffer, sizeof(buffer));

				if (strlen(buffer) > 0) {
					mini.Get_TextBlock(buffer, Scen->BriefingText, sizeof(Scen->BriefingText));
				}
			}
		}
	}

	if (Session.Type == GAME_SKIRMISH) {
		if (Just4Fun) {
			cfile.Close();
			cfile.Set_Name("TMCJ4F.INI");

			if (cfile.Is_Available() == true) {
				mini.Load(cfile, false);
				Rule->Addition(mini);
				rules_reread = true;
			}
		}
	}

	// The rules may have added new types.
	if (rules_reread) {
		OverlayTypeClass::Init(Scen->Theater);
		BuildingTypeClass::Init(Scen->Theater);
		AnimTypeClass::Init(Scen->Theater);
	}

	Session.Update_Progress(82);
	Call_Back();

	/*
	**	Perform a final overpass of the map. This handles smoothing of certain
	**	types of terrain (tiberium).
	*/
	Map.Overpass();

	Session.Update_Progress(86);
	Call_Back();

	Session.Update_Progress(90);
	Call_Back();

	/*
	**	Multi-player last-minute fixups:
	**	- If bases are disabled, create the scenario dynamically
	**	- Remove any flag spot overlays lying around
	**	- If capture-the-flag is enabled, assign flags to cells.
	*/
	if (Session.Type != GAME_NORMAL && !is_mapgen) {
		Multiplayer_Last_Minute_Fixups(ini.Get_Bool(BASIC, "Official", false));
	}

	Call_Back();

	Swizzler.Resolve();

	Session.Update_Progress(96);
	Call_Back();

	Process_Deferred_Deletion();

	if (Session.Type != GAME_NORMAL) {
		Scen->Special = Special;
	}

	/*
	**	Return with flag saying that the scenario file was read.
	*/
	ScenarioInit--;

	int save_init = ScenarioInit;
	ScenarioInit = 0;
	BuildingClass::Init_All_Laser_Fences();
	ScenarioInit = save_init;

	Session.Update_Progress(98);
	Call_Back();

	Map.Clear_Background_Stack();

	if (Scen->Special.IsFogOfWar) {
		Map.Init_Fog_System();
	}

	for (int index = 0; index < Houses.Count(); index++) {
		if (Houses[index]->IsObserver) {
			Map.Reveal_The_Map(Houses[index], true);
		}
	}

	if (Session.Type != GAME_NORMAL && PlayerPtr->IsObserver) {
		PlayerPtr->Become_ObiWan();
	}

	RadarEventClass::Clear();

	Map.Complete_Radar_Refresh();

	return(ScenarioState::Ok);
}


/***********************************************************************************************
 * Write_Scenario_INI -- Write the scenario INI file.                                          *
 *                                                                                             *
 * INPUT:                                                                                      *
 *      root      root filename for the scenario                                               *
 *                                                                                             *
 * OUTPUT:                                                                                     *
 *      none.                                                                                  *
 *                                                                                             *
 * WARNINGS:                                                                                   *
 *      none.                                                                                  *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   10/07/1992 JLB : Created.                                                                 *
 *   05/11/1995 JLB : Updates movie data.                                                      *
 *=============================================================================================*/
void Write_Scenario_INI(char const * fname, bool mplayer)
{
	CCINIClass ini;

	/*
	**	Preload the old scenario if it is present because there may
	**	be some fields in the INI that are processed but not written
	**	out. Preloading the scenario will preserve these manually
	**	maintained entries.
	*/
	if (Debug_Map) {
		if (CCFileClass(fname).Is_Available()) {
			CCFileClass cfile(fname);
			ini.Load(cfile, true);
		}
	}

	Scen->Write_INI(ini, mplayer);

	if (mplayer) {
		if (RandomMapGen.MapPreview != NULL && RandomMapGen.MapPreview->Get_Preview_Surface() != NULL) {
			RandomMapGen.MapPreview->Write_INI(ini);
		} else {
			MapPreviewClass map_preview;
			map_preview.Create_Preview();
			map_preview.Write_INI(ini);
		}
	} else {
		HouseClass::Write_All(ini);
	}
	Map.Write_INI(ini);
	TerrainClass::Write_INI(ini);
	UnitClass::Write_INI(ini);
	InfantryClass::Write_INI(ini);
	AircraftClass::Write_INI(ini);
	BuildingClass::Write_All(ini);
	OverlayClass::Write_INI(ini);
	SmudgeClass::Write_INI(ini);
	TubeClass::Write_INI(ini);

	if (!mplayer || Debug_Map) {
		ScriptTypeClass::Write_All(ini, SCOPE_LOCAL);
		TaskForceClass::Write_All(ini, SCOPE_LOCAL);
		TeamTypeClass::Write_All(ini, SCOPE_LOCAL);
		AITriggerTypeClass::Write_All(ini, SCOPE_LOCAL);
	}

	TriggerTypeClass::Write_All(ini);
	TagTypeClass::Write_All(ini);

	RawFileClass rawfile(fname);
	ini.Save(rawfile, true);
}


static NodeNameType * Seated_Node(int seat)
{
	for (int i = 0; i < Session.Players.Count(); i++) {
		if (Session.Players[i]->Player.ID == seat) {
			return(Session.Players[i]);
		}
	}

	for (int i = 0; i < Session.Computers.Count(); i++) {
		if (Session.Computers[i]->Player.ID == seat) {
			return(Session.Computers[i]);
		}
	}

	return(NULL);
}


// Colors that nobody has. If all are taken, every color is returned.
static std::vector<int> Open_Colors(std::vector<bool> const & taken)
{
	int const colors = int(taken.size());
	std::vector<int> open;
	for (int choice = 0; choice < MAX_MPLAYER_COLORS; choice++) {
		int const color = Session.Color_Choice(choice);
		if (color < colors && !taken[color]) {
			open.push_back(color);
		}
	}

	if (open.empty()) {
		for (int color = 0; color < colors; color++) {
			if (!taken[color]) {
				open.push_back(color);
			}
		}
	}

	if (open.empty()) {
		for (int color = 0; color < colors; color++) {
			open.push_back(color);
		}
	}
	return(open);
}


// Replaces random countries and colors (-1) with real ones. The result depends on the order of the
// players, which must be the same on every PC.
static void Draw_Player_Choices(void)
{
	if (Session.LocalPlayer == -1) {
		Clear_Vector(&Session.Computers);
	}
	while (Session.Computers.Count() < Session.Options.AIPlayers) {
		NodeNameType * node = new NodeNameType;
		node->Player.House = -1;
		node->Player.Color = -1;
		Session.Computers.Add(node);
	}

	std::vector<int> countries;
	for (int country = HOUSE_FIRST; country < HouseTypes.Count(); country++) {
		if (HouseTypes[country]->IsMultiplay) {
			countries.push_back(country);
		}
	}
	if (countries.empty()) {
		countries.push_back(HOUSE_FIRST);
	}

	std::vector<NodeNameType *> players = Session.Humans_In_House_Order();
	int const humans = int(players.size());
	for (int index = 0; index < Session.Options.AIPlayers; index++) {
		players.push_back(Session.Computers[index]);
	}

	std::vector<bool> taken(std::max(Session.Color_Count(), 0), false);
	for (NodeNameType const * node : players) {
		if (node->Player.Color >= 0 && node->Player.Color < int(taken.size())) {
			taken[node->Player.Color] = true;
		}
	}

	for (int position = 0; position < int(players.size()); position++) {
		NodeNameType * node = players[position];

		bool const draw_country = node->Player.House == -1;
		if (draw_country) {
			node->Player.House = countries[Random_Pick(0, int(countries.size()) - 1)];
		}

		bool const draw_color = node->Player.Color == -1 && !taken.empty();
		if (draw_color) {
			std::vector<int> const open = Open_Colors(taken);
			node->Player.Color = open[Random_Pick(0, int(open.size()) - 1)];
			taken[node->Player.Color] = true;
		}

		DebugString("[Players] Player %d, %s%s%s: country %d %s (%s), color %d (%s)\n", position,
			position < humans ? "human" : "computer", node->Name[0] != '\0' ? " " : "", node->Name,
			node->Player.House, HouseTypes[node->Player.House]->Name(), draw_country ? "drawn" : "given",
			node->Player.Color, draw_color ? "drawn" : "given");
	}

	if (Session.LocalPlayer != -1 && humans > 0) {
		NodeNameType const * local = Session.Players[0];
		Session.House = local->Player.House;
		Session.ColorIdx = local->Player.Color;
		Session.PrefColor = Session.ColorIdx;
	}
}


/***************************************************************************
 * Init_Random -- Initializes the random-number generator                  *
 *                                                                         *
 * INPUT:                                                                  *
 *      none.                                                              *
 *                                                                         *
 * OUTPUT:                                                                 *
 *      none.                                                              *
 *                                                                         *
 * WARNINGS:                                                               *
 *      none.                                                              *
 *                                                                         *
 * HISTORY:                                                                *
 *   12/04/1995 BRR : Created.                                             *
 *=========================================================================*/
void Init_Random(void)
{
	DebugString("Init random number\n");
	/*
	**	Do nothing if we've loaded a multiplayer game; the random number
	**	generator is initialized by loading the game.
	*/
	if (Session.LoadGame) {
		return;
	}

	/*
	**	Initialize the random number Seed.  For multiplayer, this will have been done
	**	in the connection dialogs.  For single-player games, init the Seed to a
	**	random value.
	*/
	if (Session.Type == GAME_NORMAL || Session.Type == GAME_SKIRMISH) {

	#ifdef WIN32
		/*
		**	Gather some "random" bits from the system timer. Actually, only the
		**	low order millisecond bits are secure. The other bits could be
		**	easily guessed from the system clock (most clocks are fairly accurate
		**	and thus predictable).
		*/
		SYSTEMTIME t;
		GetSystemTime(&t);
		CryptRandom.Seed_Byte(t.wMilliseconds);
		CryptRandom.Seed_Bit(t.wSecond);
		CryptRandom.Seed_Bit(t.wSecond>>1);
		CryptRandom.Seed_Bit(t.wSecond>>2);
		CryptRandom.Seed_Bit(t.wSecond>>3);
		CryptRandom.Seed_Bit(t.wSecond>>4);
		CryptRandom.Seed_Bit(t.wMinute);
		CryptRandom.Seed_Bit(t.wMinute>>1);
		CryptRandom.Seed_Bit(t.wMinute>>2);
		CryptRandom.Seed_Bit(t.wMinute>>3);
		CryptRandom.Seed_Bit(t.wMinute>>4);
		CryptRandom.Seed_Bit(t.wHour);
		CryptRandom.Seed_Bit(t.wDay);
		CryptRandom.Seed_Bit(t.wDayOfWeek);
		CryptRandom.Seed_Bit(t.wMonth);
		CryptRandom.Seed_Bit(t.wYear);
	#else

		/*
		**	Gather some "random" bits from the DOS mode timer.
		*/
		struct timeb t;
		ftime(&t);
		CryptRandom.Seed_Byte(t.millitm);
		CryptRandom.Seed_Byte(t.time);
	#endif

		/*
		**	Set the optional user-specified seed
		*/
		if (CustomSeed) {
			Seed = int(*CustomSeed);
		} else {
			CryptRandom.Get(&Seed, sizeof(Seed));
			Seed = GetTickCount();
			//srand(time(NULL));
			//Seed = rand();
		}
	}

	/*
	**	Initialize the random-number generators
	*/
	DebugString("Seed is %08x\n", Seed);
	Scen->RandomNumber = Seed;
	NonCriticalRandomNumber = Seed;
}


/// <summary>
/// Call this after the session is set up and before the scenario is read.
/// </summary>
void Seed_And_Draw_Players(void)
{
	Init_Random();

	if (Session.Type != GAME_NORMAL) {
		Draw_Player_Choices();
		Session.PlayerHouse = (HousesType)Session.Players[0]->Player.House;
	}
}


/***********************************************************************************************
 * Assign_Houses -- Assigns multiplayer houses to various players                              *
 *                                                                                             *
 * This routine assigns all players to a multiplayer house slot; it forms network connections  *
 * to each player.  The Connection ID used is the value for that player's HousesType.          *
 *                                                                                             *
 * PlayerPtr is also set here.                                                                 *
 *                                                                                             *
 * INPUT:                                                                                      *
 *      none.                                                                                  *
 *                                                                                             *
 * OUTPUT:                                                                                     *
 *      none.                                                                                  *
 *                                                                                             *
 * WARNINGS:                                                                                   *
 *      This routine assumes the 'Players' vector has been properly filled in with players'    *
 *      names, addresses, color, etc.                                                          *
 *      Also, it's assumed that the HouseClass's have all been created & initialized.          *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/09/1995 BRR : Created.                                                                 *
 *   07/14/1995 JLB : Records name of player in house structure.                               *
 *=============================================================================================*/
void Assign_Houses(void)
{
	int i;

//	DebugString( "Assign_Houses()\n" );
	for (NodeNameType * player : Session.Humans_In_House_Order()) {

		HouseClass * housep = new HouseClass(HouseTypes[player->Player.House]);

		housep->IniName = player->Name;
		housep->IsHuman = true;
		housep->Init_Data(player->Player.Color, (HousesType)player->Player.House, Session.Options.Credits);

		housep->Scheme = Session.Color_Index_To_Scheme(player->Player.Color);
		housep->Initialize_Radar_Color();

		if (player == Session.Players[0]) {
			PlayerPtr = housep;
			PlayerPtr->IsPlayerControl = true;
		}

		/*
		**	Convert the build level into an actual tech level to assign to the house.
		**	There isn't a one-to-one correspondence.
		*/
		housep->Control.TechLevel = BuildLevel;

		housep->Assign_Handicap(DIFF_NORMAL);

		housep->SpawnWaypoint = player->Player.SpawnChoice;

		if (player->Player.IsObserver) {
			housep->IsObserver = true;
			housep->IsDefeated = true;
		}

		//.....................................................................
		// Record where we placed this player
		//.....................................................................
		player->Player.ID = housep->HeapID;

//		DebugString( "Assigned ID of %i to %s\n", house, player->Name );
	}

	Session.AIOnly = true;
	for (i = 0; i < Session.Players.Count(); i++) {
		if (!Session.Players[i]->Player.IsObserver) {
			Session.AIOnly = false;
		}
	}

	//------------------------------------------------------------------------
	// Now assign computer players to the remaining houses.
	//------------------------------------------------------------------------
	for (i = 0; i < Session.Options.AIPlayers; i++) {
		NodeNameType * seat = Session.Computers[i];
		HousesType const house = (HousesType)seat->Player.House;
		int const color = seat->Player.Color;

		/*
		**	Set up the house
		*/
		HouseClass * housep = new HouseClass(HouseTypes[house]);

		housep->Control.TechLevel = BuildLevel;
		housep->IsHuman = false;

		housep->Init_Data(color, house, Session.Options.Credits);
		housep->Scheme = Session.Color_Index_To_Scheme(color);
		housep->Initialize_Radar_Color();
		housep->IniName = (seat->Name[0] != '\0') ? seat->Name : Fetch_String(TXT_COMPUTER);

		if (Session.Type != GAME_NORMAL) {
			housep->IQ = Rule->MaxIQ;
		}

		// A lower difficulty makes the AI stronger.
		DiffType difficulty = Scen->CDifficulty;
		if (Session.Players.Count() > 1 && Rule->IsCompEasyBonus && difficulty > DIFF_EASY) {
			difficulty = (DiffType)(difficulty - 1);
		}
		if (seat->Player.Handicap >= 0) {
			difficulty = (DiffType)seat->Player.Handicap;
		}
		housep->Assign_Handicap(difficulty);

		housep->SpawnWaypoint = seat->Player.SpawnChoice;
		seat->Player.ID = housep->HeapID;
	}

	// Form the alliances from the launch file. AlliesMask has one bit per seat.
	int seated = Session.Players.Count() + Session.Computers.Count();
	for (int seatnum = 0; seatnum < seated; seatnum++) {
		NodeNameType * node = Seated_Node(seatnum);
		if (node == NULL || node->Player.AlliesMask == 0 || node->Player.IsObserver) {
			continue;
		}

		for (int target = 0; target < seated; target++) {
			if (target == seatnum || (node->Player.AlliesMask & (1u << target)) == 0) {
				continue;
			}

			NodeNameType * other = Seated_Node(target);
			if (other != NULL && !other->Player.IsObserver) {
				Houses[node->Player.ID]->Make_Ally(Houses[other->Player.ID]);
			}
		}
	}

	for (char const * name : {"Neutral", "Special"}) {
		// The official maps use Grey and LightGrey for the same thing.
		HouseClass * housep = new HouseClass(HouseTypes[HouseTypeClass::From_Name(name)]);
		if (stricmp(ColorSchemes[housep->Scheme]->Name, "Grey") == 0) {
			housep->Scheme = Fetch_Scheme_Index_By_Name("LightGrey", NUM_INTENSITY_LEVELS);
		}
		housep->Initialize_Radar_Color();
	}
}


static Cell Random_Playable_Cell(void)
{
	// These X and Y follow the screen. Two rows of cells are as high as one cell is wide.
	int x = Map.LocalRect.X + Random_Pick(0, Map.LocalRect.Width - 1);
	int y = 2 * Map.LocalRect.Y + Random_Pick(0, 2 * Map.LocalRect.Height - 1);
	return(Cell(x + y / 2 + 1, Map.PlayRect.Width - x + (y + 1) / 2));
}


// Finds a start position for each house that has none, as far as possible from the other houses.
static DynamicVectorClass<Cell> Open_Start_Positions(void)
{
	constexpr int CANDIDATES = 20;

	DynamicVectorClass<Cell> taken;
	int wanted = 0;
	for (int index = 0; index < Houses.Count(); index++) {
		HouseClass * housep = Houses[index];
		if (housep->IsObserver || housep->Class->IsMultiplayPassive) {
			continue;
		}
		if (housep->SpawnWaypoint >= 0) {
			taken.Add(Scen->Get_Waypoint_Cell(housep->SpawnWaypoint));
		} else {
			wanted++;
		}
	}

	DynamicVectorClass<Cell> positions;
	while (positions.Count() < wanted) {
		Cell best = CELL_NONE;
		int bestdistance = -1;

		for (int attempt = 0; attempt < CANDIDATES; attempt++) {
			// No overlays, such as Tiberium, and not under a bridge.
			Cell trycell = Map.Nearby_Location(Random_Playable_Cell(), SPEED_TRACK, -1, MZONE_NORMAL, false, Point2D(8, 8), true, false, false, false);
			if (trycell == CELL_NONE || Map[trycell].Cell_Terrain() != NULL) {
				continue;
			}

			int distance = INT_MAX;
			for (int index = 0; index < taken.Count(); index++) {
				distance = std::min(distance, Distance(trycell, taken[index]));
			}
			if (distance > bestdistance) {
				bestdistance = distance;
				best = trycell;
			}
		}

		// The map has no room for a base. The units look for free cells around this one.
		if (best == CELL_NONE) {
			for (int attempt = 0; attempt < CANDIDATES; attempt++) {
				best = Random_Playable_Cell();
				if (Map.In_Local_Radar(best)) {
					break;
				}
			}
		}

		positions.Add(best);
		taken.Add(best);
		DebugString("Random multiplayer start position at cell %d,%d\n", best.X, best.Y);
	}
	return(positions);
}


// Allies lists countries and the names of spawn houses.
static void Read_Spawn_House_Allies(CCINIClass const & ini, char const * hname, HouseClass * housep)
{
	char buffer[128];
	if (ini.Get_String(hname, "Allies", "", buffer, sizeof(buffer)) == 0) {
		return;
	}

	for (char * name = strtok(buffer, ","); name != nullptr; name = strtok(nullptr, ",")) {
		name = strtrim(name);

		int spawn_waypoint = Spawn_House_Waypoint(name);
		if (spawn_waypoint != -1) {
			HouseClass * ally = House_At(spawn_waypoint);
			if (ally != nullptr && ally != housep) {
				housep->Make_Ally(ally);
			}
			continue;
		}

		HousesType country = HouseTypeClass::From_Name(name);
		if (country == HOUSE_NONE) {
			DebugString("[%s] Allies names %s, which is neither a country nor a spawn house\n", hname, name);
			continue;
		}
		for (int index = 0; index < Houses.Count(); index++) {
			HouseClass * ally = Houses[index];
			if (ally != housep && !ally->IsObserver && ally->Class->House == country) {
				housep->Make_Ally(ally);
			}
		}
	}
}


static void Read_Spawn_Houses(CCINIClass const & ini)
{
	for (int spawn_waypoint = 0; spawn_waypoint < SPAWN_HOUSE_COUNT; spawn_waypoint++) {
		char const * section = Spawn_House_Name(spawn_waypoint);
		HouseClass * housep = House_At(spawn_waypoint);
		if (housep == nullptr || !ini.Section_Present(section)) {
			continue;
		}

		if (Scen->IsMPAIBaseNodes) {
			housep->Base.Read_INI(ini, section);
			housep->Base.House = housep;
			DebugString("House %s at waypoint %d follows the [%s] base plan (%d nodes)\n", (char const *)housep->IniName, spawn_waypoint, section, housep->Base.Nodes.Count());
		}

		Read_Spawn_House_Allies(ini, section, housep);
	}
}


// Houses that find no start position keep SpawnWaypoint -1.
static void Assign_Start_Positions(bool official)
{
	static_assert(SPAWN_HOUSE_COUNT == MAX_PLAYERS, "a spawn house names a multiplayer start position");

	// Count the houses that need a start position.
	int playing = 0;
	for (int index = 0; index < Houses.Count(); index++) {
		HouseClass * housep = Houses[index];
		if (housep->IsObserver || housep->Class->IsMultiplayPassive) {
			housep->SpawnWaypoint = -1;
		} else {
			playing++;
		}
	}

	// Check if anybody chose a start position.
	bool choices = false;
	for (int i = 0; i < Session.Players.Count(); i++) {
		if (!Session.Players[i]->Player.IsObserver && Session.Players[i]->Player.SpawnChoice >= 0) {
			choices = true;
		}
	}
	for (int i = 0; i < Session.Computers.Count(); i++) {
		if (!Session.Computers[i]->Player.IsObserver && Session.Computers[i]->Player.SpawnChoice >= 0) {
			choices = true;
		}
	}

	// Official maps only use their consecutive waypoints, unless somebody chose a position.
	int look_for = MAX_PLAYERS;
	if (official && !choices) {
		int placed = 0;
		while (placed < MAX_PLAYERS && Scen->Is_Valid_Waypoint(placed)) {
			placed++;
		}
		look_for = std::max(placed, playing);
	}

	bool open[MAX_PLAYERS];
	bool held[MAX_PLAYERS];
	for (int spot = 0; spot < MAX_PLAYERS; spot++) {
		open[spot] = spot < look_for && Scen->Is_Valid_Waypoint(spot);
		held[spot] = false;
	}

	// Give the players the positions that they chose. If two chose the same one, the first gets it.
	for (int index = 0; index < Houses.Count(); index++) {
		HouseClass * housep = Houses[index];
		int spot = housep->SpawnWaypoint;
		if (spot < 0) {
			continue;
		}
		if (spot < MAX_PLAYERS && open[spot]) {
			open[spot] = false;
			held[spot] = true;
		} else {
			housep->SpawnWaypoint = -1;
		}
	}

	// The first house gets a random position, the others the one farthest from all houses.
	for (int index = 0; index < Houses.Count(); index++) {
		HouseClass * housep = Houses[index];
		if (housep->IsObserver || housep->Class->IsMultiplayPassive || housep->SpawnWaypoint >= 0) {
			continue;
		}

		bool anyone = false;
		for (int spot = 0; spot < MAX_PLAYERS; spot++) {
			anyone = anyone || held[spot];
		}

		int best = -1;
		if (!anyone) {
			int candidates[MAX_PLAYERS];
			int count = 0;
			for (int spot = 0; spot < MAX_PLAYERS; spot++) {
				if (open[spot]) {
					candidates[count++] = spot;
				}
			}
			if (count > 0) {
				best = candidates[Random_Pick(0, count - 1)];
			}
		} else {
			int bestvalue = 0;
			for (int spot = 0; spot < MAX_PLAYERS; spot++) {
				if (!open[spot]) {
					continue;
				}
				int score = 0;
				for (int other = 0; other < MAX_PLAYERS; other++) {
					if (held[other]) {
						score += Distance(Scen->Get_Waypoint_Cell(spot), Scen->Get_Waypoint_Cell(other));
					}
				}
				if (best == -1 || score > bestvalue) {
					bestvalue = score;
					best = spot;
				}
			}
		}

		if (best == -1) {
			break;
		}

		housep->SpawnWaypoint = best;
		open[best] = false;
		held[best] = true;
		DebugString("House %s starts at waypoint %d\n", (char const *)housep->IniName, best);
	}
}


/***********************************************************************************************
 * Create_Units -- Creates infantry & units, for non-base multiplayer                          *
 *                                                                                             *
 * This routine uses data tables to determine which units to create for either                 *
 * a GDI or NOD house, and how many of each.                                                   *
 *                                                                                             *
 * It also sets each house's FlagHome & FlagLocation to the Waypoint selected                  *
 * as that house's "home" cell.                                                                *
 *                                                                                             *
 * INPUT:   official -- Directs the placement logic to use the full set of waypoints rather    *
 *                      than biasing toward the first four.                                    *
 *                                                                                             *
 * OUTPUT:                                                                                     *
 *      none.                                                                                  *
 *                                                                                             *
 * WARNINGS:                                                                                   *
 *      none.                                                                                  *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/09/1995 BRR : Created.                                                                 *
 *=============================================================================================*/
static void Create_Units(bool official)
{
	// Leaves room for the construction yard.
	constexpr int MIN_PLACEMENT_DISTANCE = 3;
	constexpr int MAX_PLACEMENT_DISTANCE = 32;

	Cell centroid;			// centroid of this house's stuff
	int unit_count = Session.Options.UnitCount;

	if (Session.Options.Bases && Rule->BaseUnit.Count() > 0) {
		unit_count--;
	}

	DebugString ("Creating %d units\n", unit_count);
	DebugString ("UniqueID is %08x\n", Scen->UniqueID);

	int total_cost = 0;
	int total_objs = 0;
	for (int u = 0; u < UnitTypes.Count(); u++) {
		UnitTypeClass * utype = UnitTypes[u];
		if (utype->IsAllowedToStartInMultiplayer) {
			if (!Rule->BaseUnit.Is_In_List(utype)) {
				total_cost += utype->Raw_Cost();
				total_objs++;
			}
		}
	}

	for (int inf = 0; inf < InfantryTypes.Count(); inf++) {
		InfantryTypeClass * itype = InfantryTypes[inf];
		if (itype->IsAllowedToStartInMultiplayer) {
			total_cost += itype->Raw_Cost();
			total_objs++;
		}
	}

	int average_cost = total_objs > 0 ? total_cost / total_objs : 0;
	int max_value = unit_count * average_cost;

	Assign_Start_Positions(official);

	DynamicVectorClass<Cell> open_ground = Open_Start_Positions();
	int next_open = 0;

	DynamicVectorClass<Cell> homes;

	/*
	**	Loop through all houses.  Computer-controlled houses, with Session.Options.Bases
	**	ON, are treated as though bases are OFF (since we have no base-building
	**	AI logic.)
	*/
	for (HousesType house = HOUSE_FIRST; house < Houses.Count(); house++) {

		/*
		**	Get a pointer to this house; if there is none, go to the next house
		*/
		HouseClass * hptr = Houses[house];

		if (hptr->Class->IsMultiplayPassive || hptr->IsObserver) continue;

		DebugString("Generating units for house %d (%s)\n", (int)house, (char const *)hptr->Class->IniName);

		DynamicVectorClass<UnitTypeClass*> units;
		DynamicVectorClass<InfantryTypeClass*> infantry;
		unsigned int mask = 1 << hptr->Class->HeapID;

		for (int unit = 0; unit < UnitTypes.Count(); unit++) {
			UnitTypeClass * utype = UnitTypes[unit];
			if (utype->IsAllowedToStartInMultiplayer) {
				if (utype->Level <= hptr->Control.TechLevel && (utype->Ownable & mask)) {
					if (!Rule->BaseUnit.Is_In_List(utype)) {
						units.Add(utype);
					}
				}
			}
		}

		for (int inf = 0; inf < InfantryTypes.Count(); inf++) {
			InfantryTypeClass * itype = InfantryTypes[inf];
			if (itype->IsAllowedToStartInMultiplayer) {
				if (itype->Level <= hptr->Control.TechLevel && (itype->Ownable & mask)) {
					infantry.Add(itype);
				}
			}
		}


		if (hptr->SpawnWaypoint >= 0) {
			centroid = Scen->Get_Waypoint_Cell(hptr->SpawnWaypoint);
		} else {
			centroid = open_ground[next_open++];
		}
		homes.Add(centroid);

		/*
		**	Assign the center of this house to the waypoint location.
		*/
		hptr->Center = Coord(Cell(centroid));

		/*
		**	If Bases are ON, human & computer houses are treated differently
		*/
		if (Session.Options.Bases) {

			/*
			**	- For a human-controlled house:
			**	- Set 'scaleval' to 1
			**	- Create an MCV
			**	- Attach a flag to it for capture-the-flag mode
			*/
//			scaleval = 1;
			UnitTypeClass const * baseunit = hptr->Get_Preferred(Rule->BaseUnit);
			TechnoClass * obj = baseunit != NULL ? new UnitClass(baseunit, hptr) : NULL;
			if (obj != NULL && !obj->Unlimbo(Coord(centroid))) {
				if (!Scan_Place_Object(obj, centroid)) {
					delete obj;
					obj = NULL;
				}
			}
			if (obj != NULL) {
				hptr->FlagHome = CELL_NONE;
				hptr->FlagLocation = NULL;
				if (Scen->Special.IsCaptureTheFlag) {
					hptr->Flag_Attach((UnitClass *)obj, true);
				}
				if (Session.Options.AutoDeployMCV) {
					obj->Set_Mission(MISSION_UNLOAD);
				}
			}
		} else {

			/*
			**	If bases are OFF, set 'scaleval' to 1 & create a Mobile HQ for
			**	capture-the-flag mode.
			*/
//			scaleval = 1;
#ifdef TOFIX
			if (Special.IsCaptureTheFlag) {
				obj = new UnitClass(UNIT_TRUCK, house);
				obj->Unlimbo(Coord(centroid).As_Coord());
				hptr->FlagHome = 0;					// turn house's flag off
				hptr->FlagLocation = 0;
			}
#endif
		}

		int deployed_value = 0;
		int failures = 0;

		/*
		**	Place objects; loop through all unit in this category
		*/
		// Two thirds of the value are units, the rest is infantry.
		// If nothing more fits near the start position, start with fewer units.
		while (deployed_value < max_value && failures < 100) {

			TechnoTypeClass const * tech = NULL;

			if (deployed_value < (max_value * 2) / 3 && units.Count() > 0) {
				tech = units[Random_Pick(0, units.Count() - 1)];
			} else if (infantry.Count() > 0) {
				tech = infantry[Random_Pick(0, infantry.Count() - 1)];
			}

			if (tech == NULL) {
				DebugString("House %s has nothing left to draw\n", (char const *)hptr->Class->IniName);
				break;
			}

			/*
			 * Create units (Note: Unlimbo calls Enter_Idle_Mode(), which
			 * assigns the unit to HUNT; we must use Set_Mission() to override
			 * this state.)
			 */
			ObjectClass * obj = tech->Create_One_Of(hptr);
			TechnoClass * tobj = Dynamic_Cast<TechnoClass *>(obj);

			if (!Scan_Place_Object(obj, centroid, MIN_PLACEMENT_DISTANCE, MAX_PLACEMENT_DISTANCE)) {
				delete obj;
				failures++;
			} else {
				DebugString("House %s deployed object %s\n", (char const *)hptr->Class->IniName, (char const *)tech->IniName);

				failures = 0;
				deployed_value += tech->Raw_Cost();

				if (Scen->Special.IsInitialVeteran) {
					tobj->Veterancy.Set_Elite(false);
				}

				if (!hptr->Is_Human_Player()) {
					tobj->Set_Mission(MISSION_GUARD_AREA);
				} else {
					tobj->Set_Mission(MISSION_GUARD);
				}
			}
		}
	}

	// Observers start with a view of a random house.
	for (HousesType house = HOUSE_FIRST; house < Houses.Count(); house++) {
		HouseClass * hptr = Houses[house];
		if (hptr == NULL || !hptr->IsObserver) continue;

		centroid = Cell(Map.MapRect.X + Map.MapRect.Width / 2, Map.MapRect.Y + Map.MapRect.Height / 2);
		if (homes.Count() > 0) {
			centroid = homes[Random_Pick(0, homes.Count() - 1)];
		}

		hptr->Center = Coord(centroid);
	}
	DebugString("Finished unit generation. Random number is %d\n", Random_Pick(0, 65535));

}


/***********************************************************************************************
 * Scan_Place_Object -- places an object >near< the given cell                                 *
 *                                                                                             *
 * INPUT:                                                                                      *
 *      obj      ptr to object to Unlimbo                                                      *
 *      cell      center of search area                                                        *
 *      min_dist  nearest ring of cells around the center to try                               *
 *      max_dist  farthest ring of cells around the center to try                              *
 *                                                                                             *
 * OUTPUT:                                                                                     *
 *      true = object was placed; false = it wasn't                                            *
 *                                                                                             *
 * WARNINGS:                                                                                   *
 *      none.                                                                                  *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/09/1995 BRR : Created.                                                                 *
 *=============================================================================================*/
int Scan_Place_Object(ObjectClass * obj, Cell const & cell, int min_dist, int max_dist)
{
	int dist;               // for object placement
	FacingType rot;         // for object placement
	FacingType fcounter;    // for object placement
	int tryval;
	Cell newcell;
	TechnoClass * techno;
	int skipit;

	/*
	**	First try to unlimbo the object in the given cell.
	*/
	if (Map.In_Radar(cell)) {
		techno = Map[cell].Cell_Techno();
		if (!techno || (techno->RTTI == RTTI_INFANTRY &&
			obj->RTTI == RTTI_INFANTRY)) {
			if (obj->Unlimbo(Coord(cell, Map.Get_Height_GL(Coord(cell))))) {
				return(true);
			}
		}
	}

	/*
	**	Loop through distances from the given center cell; skip the center cell.
	**	For each distance, try placing the object along each rotational direction;
	**	if none are available, try each direction with a random scatter value.
	**	If that fails, go to the next distance.
	**	This ensures that the closest coordinates are filled first.
	*/
	for (dist = min_dist; dist <= max_dist; dist++) {

		/*
		**	Pick a random starting direction
		*/
		rot = Random_Pick(FACING_N, FACING_NW);

		/*
		**	Try all directions twice
		*/
		for (tryval = 0; tryval < 2; tryval++) {

			/*
			**	Loop through all directions, at this distance.
			*/
			for (fcounter = FACING_N; fcounter <= FACING_NW; fcounter++) {

				skipit = false;

				/*
				**	Pick a coordinate along this directional axis
				*/
				newcell = Clip_Move(cell, rot, dist);

				/*
				**	If this is our second try at this distance, add a random scatter
				**	to the desired cell, so our units aren't all aligned along spokes.
				*/
				if (tryval > 0) {
					newcell = Clip_Scatter(newcell, 1);
				}

				/*
				**	If, by randomly scattering, we've chosen the exact center, skip
				**	it & try another direction.
				*/
				if (newcell == cell) {
					skipit = true;
				}

				if (Map.In_Radar(newcell) && !skipit) {
					/*
					**	Only attempt to Unlimbo the object if:
					**	- there is no techno in the cell
					**	- the techno in the cell & the object are both infantry
					*/
					techno = Map[newcell].Cell_Techno();
					if (techno == NULL || (techno->RTTI == RTTI_INFANTRY &&
						obj->RTTI == RTTI_INFANTRY)) {
						if (obj->Unlimbo(Coord(newcell, Map.Get_Height_GL(Coord(newcell))))) {
							return(true);
						}
					}
				}

				rot++;
				if (rot > FACING_NW) {
					rot = FACING_N;
				}
			}
		}
	}

	return(false);
}


/***********************************************************************************************
 * Clip_Scatter -- randomly scatters from given cell; won't fall off map                       *
 *                                                                                             *
 * INPUT:                                                                                      *
 *      cell      cell to scatter from                                                         *
 *      maxdist   max distance to scatter                                                      *
 *                                                                                             *
 * OUTPUT:                                                                                     *
 *      new cell number                                                                        *
 *                                                                                             *
 * WARNINGS:                                                                                   *
 *      none.                                                                                  *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/30/1995 BRR : Created.                                                                 *
 *=============================================================================================*/
static Cell const Clip_Scatter(Cell const & cell, int maxdist)
{
	int x, y;
	int xdist;
	int ydist;
	int xmin, xmax;
	int ymin, ymax;

	/*
	**	Get X & Y coords of given starting cell
	*/
	x = cell.X;
	y = cell.Y;

	/*
	**	Compute our x & y limits
	*/
	xmin = Map.MapRect.X;
	xmax = xmin + Map.MapRect.Width - 1;
	ymin = Map.MapRect.Y;
	ymax = ymin + Map.MapRect.Height - 1;

	/*
	**	Adjust the x-coordinate
	*/
	xdist = Random_Pick(0, maxdist);
	if (Percent_Chance(50)) {
		x += xdist;
		if (x > xmax) {
			x = xmax;
		}
	} else {
		x -= xdist;
		if (x < xmin) {
			x = xmin;
		}
	}

	/*
	**	Adjust the y-coordinate
	*/
	ydist = Random_Pick(0, maxdist);
	if (Percent_Chance(50)) {
		y += ydist;
		if (y > ymax) {
			y = ymax;
		}
	} else {
		y -= ydist;
		if (y < ymin) {
			y = ymin;
		}
	}

	return(Cell(x, y));
}


/***********************************************************************************************
 * Clip_Move -- moves in given direction from given cell; clips to map                         *
 *                                                                                             *
 * INPUT:                                                                                      *
 *      cell      cell to start from                                                           *
 *      facing   direction to move                                                             *
 *      dist      distance to move                                                             *
 *                                                                                             *
 * OUTPUT:                                                                                     *
 *      new cell number                                                                        *
 *                                                                                             *
 * WARNINGS:                                                                                   *
 *      none.                                                                                  *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/30/1995 BRR : Created.                                                                 *
 *=============================================================================================*/
static Cell const Clip_Move(Cell const & cell, FacingType facing, int dist)
{
	int x, y;
	int xmin, xmax;
	int ymin, ymax;

	/*
	**	Get X & Y coords of given starting cell
	*/
	x = cell.X;
	y = cell.Y;

	/*
	**	Compute our x & y limits
	*/
	xmin = Map.MapRect.X;
	xmax = xmin + Map.MapRect.Width - 1;
	ymin = Map.MapRect.Y;
	ymax = ymin + Map.MapRect.Height - 1;

	/*
	**	Adjust the x-coordinate
	*/
	switch (facing) {
		case FACING_N:
			y -= dist;
			break;

		case FACING_NE:
			x += dist;
			y -= dist;
			break;

		case FACING_E:
			x += dist;
			break;

		case FACING_SE:
			x += dist;
			y += dist;
			break;

		case FACING_S:
			y += dist;
			break;

		case FACING_SW:
			x -= dist;
			y += dist;
			break;

		case FACING_W:
			x -= dist;
			break;

		case FACING_NW:
			x -= dist;
			y -= dist;
			break;
	}

	/*
	**	Clip to the map
	*/
	if (x > xmax) {
		x = xmax;
	}
	if (x < xmin) {
		x = xmin;
	}

	if (y > ymax) {
		y = ymax;
	}
	if (y < ymin) {
		y = ymin;
	}

	return(Cell(x, y));
}


void ScenarioClass::Save(SaveStreamClass & stream) const
{
	DebugString("Scenario Save: ElapsedTimer = %d\n", (int)ElapsedTimer);
	ElapsedTimer.Stop();


	const_cast<ScenarioClass *>(this)->Serialize(stream);

	ElapsedTimer.Start();
}


void ScenarioClass::Load(SaveStreamClass & stream)
{
	ElapsedTimer.Stop();

	stream.Set_Context("ScenarioClass");
	Serialize(stream);

	ElapsedTimer.Start();
	DebugString("Scenario Load: ElapsedTimer = %d\n", (int)ElapsedTimer);
}


void ScenarioClass::Serialize(SaveStreamClass & stream)
{
	stream.Serialize(Special);
	stream.Serialize(NextScenarioName);
	stream.Serialize(AltNextScenarioName);
	stream.Serialize(Home);
	stream.Serialize(AltHome);
	stream.Serialize(UniqueID);
	stream.Serialize(RandomNumber);
	stream.Serialize(Difficulty);
	stream.Serialize(CDifficulty);
	stream.Serialize(ElapsedTimer);
	stream.Serialize(Waypoint);
	stream.Serialize(MissionTimer);
	stream.Serialize(ShroudTimer);
	stream.Serialize(FogTimer);
	stream.Serialize(IceGrowthTimer);
	stream.Serialize(AmbientChangeTimer);
	stream.Serialize(Scenario);
	stream.Serialize(Theater);
	stream.Serialize(ScenarioName);
	stream.Serialize(Description);
	stream.Serialize(IntroMovie);
	stream.Serialize(BriefMovie);
	stream.Serialize(WinMovie);
	stream.Serialize(LoseMovie);
	stream.Serialize(ActionMovie);
	stream.Serialize(PostScoreMovie);
	stream.Serialize(PreMapSelectMovie);
	stream.Serialize(BriefingText);
	stream.Serialize(TransitTheme);
	stream.Serialize(PlayerHouse);
	stream.Serialize(PlayerSide);
	stream.Serialize(LoadScreen);
	stream.Serialize(LoadScreenX);
	stream.Serialize(LoadScreenY);
	stream.Serialize(CarryOverPercent);
	stream.Serialize(CarryOverCap);
	stream.Serialize(Percent);
	stream.Serialize(GlobalFlags);
	stream.Serialize(LocalFlags);
	stream.Serialize(Views);
	stream.Serialize(BridgeCount);
	stream.Serialize(IsFreeRadar);
	stream.Serialize(IsFreeRadarOnLowPower);
	stream.Serialize(IsTrainCargo);
	stream.Serialize(IsTibGrowth);
	stream.Serialize(IsVeinGrowth);
	stream.Serialize(IsIceGrowth);
	stream.Serialize(IsBridgeChanged);
	stream.Serialize(IsGlobalChanged);
	stream.Serialize(IsAmbientLightChanged);
	stream.Serialize(IsEndOfGame);
	stream.Serialize(IsInheritTimer);
	stream.Serialize(IsSkipScore);
	stream.Serialize(IsOneTimeOnly);
	stream.Serialize(IsNoMapSel);
	stream.Serialize(IsTruckCrate);
	stream.Serialize(IsMoneyTiberium);
	stream.Serialize(IsTiberiumDeathToVisceroid);
	stream.Serialize(IsIgnoreGlobalAITriggers);
	stream.Serialize(IsMultiplayerOnly);
	stream.Serialize(IsRandom);
	stream.Serialize(IsCrateBeenPickedUp);
	stream.Serialize(FadeTimer);
	stream.Serialize(Campaign);
	stream.Serialize(StartingDropships);
	stream.Serialize(AllowableUnits);
	stream.Serialize(AllowableUnitMaximums);
	stream.Serialize(AllowableUnitCounts);
	stream.Serialize(AmbientLight);
	stream.Serialize(CurrentAmbientLight);
	stream.Serialize(DesiredAmbientLight);
	stream.Serialize(RedTint);
	stream.Serialize(GreenTint);
	stream.Serialize(BlueTint);
	stream.Serialize(GroundLight);
	stream.Serialize(LevelLight);
	stream.Serialize(IonAmbientLight);
	stream.Serialize(IonRedTint);
	stream.Serialize(IonGreenTint);
	stream.Serialize(IonBlueTint);
	stream.Serialize(IonGroundLight);
	stream.Serialize(IonLevelLight);
	stream.Serialize(IsReadingScenario);
	stream.Serialize(InitTime);
	stream.Serialize(RequiredAddOn);
	stream.Serialize(SpeechSide);
	stream.Serialize(Stage);
	stream.Serialize(IsInputLocked);
	stream.Serialize(IsMPAIBaseNodes);
	if (stream.Is_Loading() || DeploymentConfig.CarryScenarioFile) {
		stream.Serialize(SourceFile);
	} else {
		ScenarioFileClass none;
		stream.Serialize(none);
	}
}


bool ScenarioClass::Is_Campaign_Base_AI(void) const
{
	return(Session.Type == GAME_NORMAL || IsMPAIBaseNodes);
}


/***********************************************************************************************
 * ScenarioClass::Set_Global_To -- Set scenario global to value specified.                     *
 *                                                                                             *
 *    This routine will set the global flag to the falue (true/false) specified. It will       *
 *    also scan for and spring any triggers that are dependant upon that global.               *
 *                                                                                             *
 * INPUT:   global   -- The global flag to change.                                             *
 *                                                                                             *
 *          value    -- The value to change the global flag to.                                *
 *                                                                                             *
 * OUTPUT:  Returns with the previous value of the flag.                                       *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/26/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
bool ScenarioClass::Set_Global_To(int global, bool value)
{
	if ((unsigned)global < ARRAY_SIZE(Scen->GlobalFlags)) {

		bool previous = GlobalFlags[global].Value;
		if (previous != value) {
			GlobalFlags[global].Value = value;
			IsGlobalChanged = true;

			/*
			**	Special case to scan through all triggers and if any are found that depend on this
			**	global being set/cleared, then if there is an elapsed time event associated, it
			**	will be reset at this time.
			*/
			TagClass::All_Timer_Global_Reset(global);
		}
		return(previous);
	}
	return(false);
}


bool ScenarioClass::Set_Global_To(char const * variable_name, bool value)
{
	int index = Global_From_Name(variable_name);
	if (index != -1) {
		return(Set_Global_To(index, value));
	}
	return(true);
}


bool ScenarioClass::Fetch_Global_Value(int global, bool & value)
{
	if (global >= 0 && global < ARRAY_SIZE(GlobalFlags)) {
		value = GlobalFlags[global].Value;
		return(true);
	}
	return(false);
}


bool ScenarioClass::Fetch_Global_Value(char const * variable_name, bool & value)
{
	int index = Global_From_Name(variable_name);
	if (index != -1) {
		return(Fetch_Global_Value(index, value));
	}
	return(false);
}


int ScenarioClass::Global_From_Name(char const * variable_name)
{
	for (int i = 0; i < ARRAY_SIZE(GlobalFlags); i++) {
		if (!strcmp(variable_name, GlobalFlags[i].VariableName)) {
			return(i);
		}
	}
	return(-1);
}


bool ScenarioClass::Read_Global_INI(CCINIClass const & ini)
{
	char const * const SECTION = "VariableNames";
	int length = std::min(ini.Entry_Count(SECTION), ARRAY_SIZE(GlobalFlags));
	for (int i = 0; i < length; i++) {
		char const * entry = ini.Get_Entry(SECTION, i);
		int index = atoi(entry);

		ini.Get_String(SECTION, entry, NULL, GlobalFlags[index].VariableName, sizeof(GlobalFlags[index].VariableName));
	}
	return(true);
}


bool ScenarioClass::Set_Local_To(int index, bool value)
{
	if ((unsigned)index < ARRAY_SIZE(Scen->LocalFlags)) {

		bool previous = LocalFlags[index].Value;
		if (previous != value) {
			LocalFlags[index].Value = value;
			IsGlobalChanged = true;

			/*
			**	Special case to scan through all triggers and if any are found that depend on this
			**	global being set/cleared, then if there is an elapsed time event associated, it
			**	will be reset at this time.
			*/
			TagClass::All_Timer_Local_Reset(index);
		}
		return(previous);
	}
	return(false);
}


bool ScenarioClass::Set_Local_To(char const * variable_name, bool value)
{
	int index = Local_From_Name(variable_name);
	if (index != -1) {
		return(Set_Local_To(index, value));
	}
	return(true);
}


bool ScenarioClass::Fetch_Local_Value(int index, bool & value)
{
	if (index >= 0 && index < ARRAY_SIZE(LocalFlags)) {
		value = LocalFlags[index].Value;
		return(true);
	}
	return(false);
}


bool ScenarioClass::Fetch_Local_Value(char const * variable_name, bool & value)
{
	int index = Local_From_Name(variable_name);
	if (index != -1) {
		return(Fetch_Local_Value(index, value));
	}
	return(false);
}


int ScenarioClass::Local_From_Name(char const * variable_name)
{
	for (int i = 0; i < ARRAY_SIZE(LocalFlags); i++) {
		if (strcmp(variable_name, LocalFlags[i].VariableName) == 0) {
			return(i);
		}
	}
	return(-1);
}


bool ScenarioClass::Read_Local_INI(CCINIClass const & ini)
{
	char buffer[128];
	int index;

	for (index = 0; index < ARRAY_SIZE(LocalFlags); index++) {
		LocalFlags[index].VariableName[0] = '\0';
		LocalFlags[index].Value = false;
	}

	char const * const SECTION = "VariableNames";
	int length = std::min(ini.Entry_Count(SECTION), ARRAY_SIZE(LocalFlags));
	for (index = 0; index < length; index++) {
		char const * entry = ini.Get_Entry(SECTION, index);
		int index = atoi(entry);

		ini.Get_String(SECTION, entry, NULL, buffer, sizeof(buffer));
		char * token = strtok(buffer, ",");
		strcpy(LocalFlags[index].VariableName, token);

		token = strtok(NULL, ",");
		if (token != NULL) {
			LocalFlags[index].Value = (atoi(token) == 0) ? false : true;
		}
	}

	return(true);
}


bool ScenarioClass::Write_Local_INI(CCINIClass & ini) const
{
	static char const * const SECTION = "VariableNames";
	char index_buffer[10];
	char buffer[128];

	ini.Clear(SECTION);
	int length = ARRAY_SIZE(LocalFlags);
	for (int index = 0; index < length; index++) {
		if (LocalFlags[index].VariableName[0] != '\0') {
			snprintf(index_buffer, sizeof(index_buffer), "%d", index);
			snprintf(buffer, sizeof(buffer), "%s,%d", LocalFlags[index].VariableName, LocalFlags[index].Value ? 1 : 0);
			ini.Put_String(SECTION, index_buffer, buffer);
		}
	}
	return(true);
}


int ScenarioClass::Used_Local_Count(void)
{
	int count = 0;
	for (int i = 0; i < ARRAY_SIZE(LocalFlags); i++) {
		if (LocalFlags[i].VariableName[0] != '\0') {
			count++;
		}
	}
	return(count);
}


int ScenarioClass::First_Unused_Local(void) const
{
	for (int index = 0; index < ARRAY_SIZE(LocalFlags); index++) {
		if (LocalFlags[index].VariableName[0] == '\0') {
			return(index);
		}
	}
	return(-1);
}


bool ScenarioClass::Read_INI(CCINIClass const & ini)
{
	char const * const BASIC = "Basic";

	int i;

	Special.Read_INI(ini);
	ini.Get_String(BASIC, "Name", "<none>", Description, sizeof(Description));
	ini.Get_TextBlock("Briefing", BriefingText, sizeof(BriefingText));
	ini.Get_String(BASIC, "NextScenario", NextScenarioName, NextScenarioName, sizeof(NextScenarioName));
	ini.Get_String(BASIC, "AltNextScenario", AltNextScenarioName, AltNextScenarioName, sizeof(AltNextScenarioName));
	IntroMovie = ini.Get_VQType(BASIC, "Intro", IntroMovie);
	BriefMovie = ini.Get_VQType(BASIC, "Brief", BriefMovie);
	WinMovie = ini.Get_VQType(BASIC, "Win", WinMovie);
	LoseMovie = ini.Get_VQType(BASIC, "Lose", LoseMovie);
	ActionMovie = ini.Get_VQType(BASIC, "Action", ActionMovie);
	PostScoreMovie = ini.Get_VQType(BASIC, "PostScore", PostScoreMovie);
	PreMapSelectMovie = ini.Get_VQType(BASIC, "PreMapSelect", PreMapSelectMovie);

	IsMultiplayerOnly = ini.Get_Bool(BASIC, "MultiplayerOnly", IsMultiplayerOnly);
	IsInheritTimer = ini.Get_Bool(BASIC, "TimerInherit", IsInheritTimer);
	IsEndOfGame = ini.Get_Bool(BASIC, "EndOfGame", IsEndOfGame);
	TransitTheme = ini.Get_ThemeType(BASIC, "Theme", TransitTheme);
	NewINIFormat = ini.Get_Int(BASIC, "NewINIFormat", 0);
	CarryOverPercent = ini.Get_Float(BASIC, "CarryOverMoney", CarryOverPercent);
	CarryOverPercent = std::min(CarryOverPercent, 1.0);
	CarryOverCap = ini.Get_Int(BASIC, "CarryOverCap", CarryOverCap);
	IsSkipScore = ini.Get_Bool(BASIC, "SkipScore", IsSkipScore);
	IsOneTimeOnly = ini.Get_Bool(BASIC, "OneTimeOnly", IsOneTimeOnly);
	IsNoMapSel = ini.Get_Bool(BASIC, "SkipMapSelect", IsNoMapSel);
	IsTruckCrate = ini.Get_Bool(BASIC, "TruckCrate", IsTruckCrate);
	IsTrainCargo = ini.Get_Bool(BASIC, "TrainCrate", IsTrainCargo);
	IsMoneyTiberium = ini.Get_Bool(BASIC, "FillSilos", IsMoneyTiberium);
	IsIgnoreGlobalAITriggers = ini.Get_Bool(BASIC, "IgnoreGlobalAITriggers", IsIgnoreGlobalAITriggers);
	Percent = ini.Get_Int(BASIC, "Percent", Percent);
	StartingDropships = ini.Get_Int(BASIC, "StartingDropships", StartingDropships);
	AllowableUnits = ini.Get_TechnoType_List(BASIC, "AllowableUnits", AllowableUnits);
	AllowableUnitMaximums = ini.Get_IntList(BASIC, "AllowableUnitMaximums", AllowableUnitMaximums);
	IsTibGrowth = ini.Get_Bool(BASIC, "TiberiumGrowthEnabled", IsTibGrowth);
	IsVeinGrowth = ini.Get_Bool(BASIC, "VeinGrowthEnabled", IsVeinGrowth);
	IsIceGrowth = ini.Get_Bool(BASIC, "IceGrowthEnabled", IsIceGrowth);
	IsMPAIBaseNodes = ini.Get_Bool(BASIC, "UseMPAIBaseNodes", IsMPAIBaseNodes);
	IsTiberiumDeathToVisceroid = ini.Get_Bool(BASIC, "TiberiumDeathToVisceroid", IsTiberiumDeathToVisceroid);
	IsFreeRadar = ini.Get_Bool(BASIC, "FreeRadar", IsFreeRadar);
	IsFreeRadarOnLowPower = ini.Get_Bool(BASIC, "FreeRadarOnLowPower", IsFreeRadarOnLowPower);
	Home = ini.Get_Int(BASIC, "HomeCell", Home);
	AltHome = ini.Get_Int(BASIC, "AltHomeCell", AltHome);
	RequiredAddOn = (AddonType)ini.Get_Int(BASIC, "RequiredAddOn", RequiredAddOn);

	// Unused, but still read.
	ini.Get_Bool(BASIC, "CivEvac", false);

	for (i = 0; i < AllowableUnits.Count() - AllowableUnitMaximums.Count(); i++) {
		AllowableUnitMaximums.Add(-1);
	}

	for (i = 0; i < AllowableUnitMaximums.Count(); i++) {
		AllowableUnitCounts.Add(0);
	}

	Read_Local_INI(ini);
	Call_Back();

	char const * const LIGHTING = "Lighting";

	AmbientLight        = (int)(100.0 * ini.Get_Float(LIGHTING, "Ambient", AmbientLight / 100.0));
	CurrentAmbientLight = AmbientLight;
	DesiredAmbientLight = AmbientLight;
	RedTint         = (int)(100.0 * ini.Get_Float(LIGHTING, "Red", RedTint / 100.0));
	GreenTint       = (int)(100.0 * ini.Get_Float(LIGHTING, "Green", GreenTint / 100.0));
	BlueTint        = (int)(100.0 * ini.Get_Float(LIGHTING, "Blue", BlueTint / 100.0));
	GroundLight     = (int)(NORMAL_LIGHT * ini.Get_Float(LIGHTING, "Ground", GroundLight / NORMAL_LIGHT));
	LevelLight      = (int)(NORMAL_LIGHT * ini.Get_Float(LIGHTING, "Level", LevelLight / NORMAL_LIGHT));
	IonAmbientLight = (int)(100.0 * ini.Get_Float(LIGHTING, "IonAmbient", AmbientLight / 100.0));
	IonRedTint      = (int)(100.0 * ini.Get_Float(LIGHTING, "IonRed", RedTint / 100.0));
	IonGreenTint    = (int)(100.0 * ini.Get_Float(LIGHTING, "IonGreen", GreenTint / 100.0));
	IonBlueTint     = (int)(100.0 * ini.Get_Float(LIGHTING, "IonBlue", BlueTint / 100.0));
	IonGroundLight  = (int)(NORMAL_LIGHT * ini.Get_Float(LIGHTING, "IonGround", GroundLight / NORMAL_LIGHT));
	IonLevelLight   = (int)(NORMAL_LIGHT * ini.Get_Float(LIGHTING, "IonLevel", LevelLight / NORMAL_LIGHT));

	Session.Update_Progress(55);
	Call_Back();

	/*
	**	Assign PlayerPtr by reading the player's house from the INI;
	**	Must be done before any TechnoClass objects are created.
	*/
	if (Session.Type == GAME_NORMAL) {
		HousesType house = ini.Get_HousesType(BASIC, "Player", HOUSE_NONE);
		PlayerPtr = house != HOUSE_NONE ? House_From_HousesType(house) : NULL;
		if (PlayerPtr == NULL) {
			PlayerPtr = Houses[0];
			DebugString("Player house not set or doesn't exist; using %s.\n", PlayerPtr->Class->Name());
		}
		PlayerHouse = PlayerPtr->Class->House;

	} else {
		Assign_Houses();
	}

	PlayerPtr->IsHuman = true;
	PlayerPtr->IsPlayerControl = true;
	PlayerPtr->CurrentDropship = 0;

	Session.Update_Progress(58);
	Call_Back();

	if (Debug_Map) {
		IsometricTileTypeClass::Init_Drawers();
	}

	Session.Update_Progress(60);
	Call_Back();

	return(true);
}


bool ScenarioClass::Write_INI(CCINIClass & ini, bool mplayer) const
{
	static char const * const BASIC = "Basic";
	ini.Clear(BASIC);

	ini.Clear(BASIC, "CivEvac");

	if (strlen(Scen->BriefingText)) {
		ini.Put_TextBlock("Briefing", Scen->BriefingText);
	}

	Special.Write_INI(ini);

	ini.Put_Int(BASIC, "RequiredAddOn", RequiredAddOn, ADDON_BASE_GAME);
	ini.Put_Side(BASIC, "SpeechSide", Scen->SpeechSide);
	ini.Put_String(BASIC, "NextScenario", NextScenarioName);
	ini.Put_String(BASIC, "AltNextScenario", AltNextScenarioName);
	ini.Put_String(BASIC, "Name", Description);
	ini.Put_Int(BASIC, "NewINIFormat", 4);
	ini.Put_Int(BASIC, "CarryOverCap", CarryOverCap / 100);
	ini.Put_Bool(BASIC, "EndOfGame", IsEndOfGame);
	ini.Put_Bool(BASIC, "SkipScore", IsSkipScore);
	ini.Put_Bool(BASIC, "OneTimeOnly", IsOneTimeOnly);
	ini.Put_Bool(BASIC, "SkipMapSelect", IsNoMapSel);
	ini.Put_Bool(BASIC, "Official", true);
	ini.Put_Bool(BASIC, "IgnoreGlobalAITriggers", IsIgnoreGlobalAITriggers);
	ini.Put_Bool(BASIC, "TruckCrate", IsTruckCrate);
	ini.Put_Bool(BASIC, "TrainCrate", IsTrainCargo);
	ini.Put_Int(BASIC, "Percent", Percent);
	ini.Put_TechnoType_List(BASIC, "AllowableUnits", AllowableUnits);
	ini.Put_IntList(BASIC, "AllowableUnitMaximums", AllowableUnitMaximums);

	if (!mplayer) {
		ini.Put_HousesType(BASIC, "Player", PlayerPtr->Class->House);
		ini.Put_VQType(BASIC, "Intro", IntroMovie);
		ini.Put_VQType(BASIC, "Brief", BriefMovie);
		ini.Put_VQType(BASIC, "Win", WinMovie);
		ini.Put_VQType(BASIC, "Lose", LoseMovie);
		ini.Put_VQType(BASIC, "Action", ActionMovie);
		ini.Put_VQType(BASIC, "PostScore", PostScoreMovie);
		ini.Put_VQType(BASIC, "PreMapSelect", PreMapSelectMovie);
		ini.Put_ThemeType(BASIC, "Theme", TransitTheme);
		ini.Put_Float(BASIC, "CarryOverMoney", CarryOverPercent);
		ini.Put_Bool(BASIC, "TimerInherit", IsInheritTimer);
		ini.Put_Bool(BASIC, "FillSilos", IsMoneyTiberium);
		ini.Put_Int(BASIC, "StartingDropships", StartingDropships);
		ini.Put_Int(BASIC, "HomeCell", Home);
		ini.Put_Int(BASIC, "AltHomeCell", AltHome);
	}

	ini.Put_Int(BASIC, "MultiplayerOnly", IsMultiplayerOnly);
	ini.Put_Bool(BASIC, "TiberiumGrowthEnabled", IsTibGrowth);
	ini.Put_Bool(BASIC, "VeinGrowthEnabled", IsVeinGrowth);
	ini.Put_Bool(BASIC, "IceGrowthEnabled", IsIceGrowth);
	ini.Put_Bool(BASIC, "UseMPAIBaseNodes", IsMPAIBaseNodes);
	ini.Put_Bool(BASIC, "TiberiumDeathToVisceroid", IsTiberiumDeathToVisceroid);
	ini.Put_Bool(BASIC, "FreeRadar", IsFreeRadar);
	ini.Put_Bool(BASIC, "FreeRadarOnLowPower", IsFreeRadarOnLowPower);

	ini.Put_Int(BASIC, "InitTime", InitTime);

	Write_Local_INI(ini);

	char const * const LIGHTING = "Lighting";
	ini.Clear(LIGHTING);
	ini.Put_Float(LIGHTING, "Ambient", ((double)AmbientLight) / 100.0);
	ini.Put_Float(LIGHTING, "Red",     ((double)RedTint)      / 100.0);
	ini.Put_Float(LIGHTING, "Green",   ((double)GreenTint)    / 100.0);
	ini.Put_Float(LIGHTING, "Blue",    ((double)BlueTint)     / 100.0);
	ini.Put_Float(LIGHTING, "Ground",  ((double)GroundLight)  / NORMAL_LIGHT);
	ini.Put_Float(LIGHTING, "Level",   ((double)LevelLight)   / NORMAL_LIGHT);
	ini.Put_Float(LIGHTING, "IonAmbient", ((double)IonAmbientLight) / 100.0);
	ini.Put_Float(LIGHTING, "IonRed",     ((double)IonRedTint)      / 100.0);
	ini.Put_Float(LIGHTING, "IonGreen",   ((double)IonGreenTint)    / 100.0);
	ini.Put_Float(LIGHTING, "IonBlue",    ((double)IonBlueTint)     / 100.0);
	ini.Put_Float(LIGHTING, "IonGround",  ((double)IonGroundLight)  / NORMAL_LIGHT);
	ini.Put_Float(LIGHTING, "IonLevel",   ((double)IonLevelLight)   / NORMAL_LIGHT);
	return(true);
}


int Adjust_To_CPU_Timing(int time)
{
	static const double P_SIX_TWEAK = .8;
	static const double TIME_SCALE = 200;

	int cpu_type;

	int speed = 0;

	Get_CPU_Type(cpu_type, NULL, 0);

	if (cpu_type > PROC_PENTIUM_PRO) {
		time = (int)(time * P_SIX_TWEAK);
	}

	double hiscale = ((__int64)2 << 31);

	unsigned int lo;
	unsigned int hi;
	lo = Get_CPU_Rate(hi);

	if (lo != 0 || hi != 0) {
		speed = (int)(((double)lo + ((double)hi * hiscale)) / (double)1000000);
	}

	time = (int)(time * TIME_SCALE / speed);
	return(time);
}


void ScenarioClass::Compute_CRC(CRCEngine & crc, std::vector<StateHash::Checkpoint> * checkpoints) const
{
	auto checkpoint = [&](char const * label) {
		if (checkpoints != nullptr) {
			checkpoints->push_back({label, (unsigned int)crc()});
		}
	};

	// The movies and the theme are left out. Their numbers depend on the ART.INI and THEME.INI of
	// each PC.
	crc(Percent);
	crc(CarryOverPercent);
	crc(IsMultiplayerOnly);
	crc(IsMPAIBaseNodes);
	crc(IsInheritTimer);
	crc(CarryOverCap / 100);
	crc(BridgeCount);
	crc(IsEndOfGame);
	crc(Campaign);
	crc(IsSkipScore);
	crc(IsOneTimeOnly);
	crc(IsNoMapSel);
	crc(IsMoneyTiberium);
	crc(IsIgnoreGlobalAITriggers);
	crc(IsTruckCrate);
	crc(Percent);
	crc(StartingDropships);
	checkpoint("settings");
	crc((int)MissionTimer);
	crc((int)ShroudTimer);
	crc((int)FogTimer);
	crc((int)IceGrowthTimer);
	checkpoint("timers");
	crc(Difficulty);
	crc(CDifficulty);
	crc(Theater);
	crc(GroundLight);
	crc(LevelLight);
	crc(IsFreeRadar);
	crc(IsFreeRadarOnLowPower);
	crc(IonAmbientLight);
	crc(IonRedTint);
	crc(IonGreenTint);
	crc(IonBlueTint);
	crc(IonGroundLight);
	crc(IonLevelLight);
	crc(AmbientLight);
	crc(CurrentAmbientLight);
	crc(DesiredAmbientLight);
	checkpoint("difficulty and lighting");

	crc((bool)Special.IsCaptureTheFlag);
	crc((bool)Special.IsInert);
	crc((bool)Special.IsTGrowth);
	crc((bool)Special.IsTSpread);
	crc((bool)Special.IsMCVDeploy);
	crc((bool)Special.IsInitialVeteran);
	crc((bool)Special.IsAllianceFixed);
	crc((bool)Special.IsHarvesterImmune);
	crc((bool)Special.IsFogOfWar);
	crc((bool)Special.IsDestroyBridges);
	crc((bool)Special.IsScrapMetal);
	checkpoint("special options");
	crc(UniqueID);
	crc(RandomNumber.Index_1());
	crc(RandomNumber.Index_2());
	crc(RandomNumber.Peek());
	checkpoint("unique ID and generator");
	for (auto const & waypoint : Waypoint) {
		crc(waypoint.Number);
		crc(waypoint.Position.X);
		crc(waypoint.Position.Y);
	}
	checkpoint("waypoints");
	crc((int)AmbientChangeTimer);
	crc(Scenario);
	checkpoint("light timer and number");
	for (int i = 0; i < SCEN_GLOBAL_COUNT; i++) {
		crc(GlobalFlags[i].Value);
	}
	checkpoint("globals");
	for (int i = 0; i < SCEN_LOCAL_COUNT; i++) {
		crc(LocalFlags[i].Value);
	}
	checkpoint("locals");
	crc(IsTrainCargo);
	crc(IsTibGrowth);
	crc(IsVeinGrowth);
	crc(IsIceGrowth);
	crc(IsBridgeChanged);
	crc(IsGlobalChanged);
	crc(IsAmbientLightChanged);
	crc(IsTiberiumDeathToVisceroid);
	crc(IsRandom);
	crc(IsCrateBeenPickedUp);
	crc((int)RequiredAddOn);
	checkpoint("flags");
}


int ScenarioClass::Get_Unique_ID(void)
{
	UniqueID++;

	return(UniqueID);
}


/// <summary>
/// Returns CELL_NONE if the waypoint isn't on the map.
/// </summary>
Cell ScenarioClass::Get_Waypoint_Cell(WAYPOINT waypoint) const
{
	auto it = std::ranges::lower_bound(Waypoint, waypoint, {}, &MapWaypoint::Number);
	if (it != Waypoint.end() && it->Number == waypoint) {
		return(it->Position);
	}
	return(CELL_NONE);
}


AbstractClass * ScenarioClass::Get_Waypoint_Target(WAYPOINT waypoint) const
{
	return(&Map[Get_Waypoint_Cell(waypoint)]);
}


/// <summary>
/// If there is a bridge over the cell, the coordinate is on the bridge.
/// </summary>
Coord ScenarioClass::Get_Waypoint_Coord(WAYPOINT waypoint) const
{
	CellClass const * cell = &Map[Get_Waypoint_Cell(waypoint)];
	Coord coord = cell->Center_Coord();

	if (cell->IsUnderBridge || cell->WasUnderBridge) {
		coord.Z += BRIDGE_LEPTON_HEIGHT;
	}
	return(coord);
}


void ScenarioClass::Clear_All_Waypoints(void)
{
	Waypoint.clear();
}


bool ScenarioClass::Is_Valid_Waypoint(WAYPOINT waypoint) const
{
	return(Get_Waypoint_Cell(waypoint) != CELL_NONE);
}


void ScenarioClass::Read_Waypoints(CCINIClass const & ini)
{
	char buf[20];

	Clear_All_Waypoints();

	for (int i = 0; i < WAYPT_COUNT; i++) {
		snprintf(buf, sizeof(buf), "%d", i);
		int val = ini.Get_Int("Waypoints", buf, 0);
		if (val != 0) {
			Set_Waypoint(i, Cell_From_INI_Value(val));
		}
	}
}


void ScenarioClass::Flag_Waypoint_Cells(void)
{
	for (auto const & waypoint : Waypoint) {
		Map[waypoint.Position].IsWaypoint = 1;
	}
}


void ScenarioClass::Write_Waypoints(CCINIClass & ini) const
{
	static char const * const WAYNAME = "Waypoints";
	char entry[32];

	ini.Clear(WAYNAME);
	for (auto const & waypoint : Waypoint) {
		snprintf(entry, sizeof(entry), "%d", waypoint.Number);
		ini.Put_Int(WAYNAME, entry, Cell_To_INI_Value(waypoint.Position));
	}
}


void ScenarioClass::Clear_Waypoint(WAYPOINT waypoint)
{
	std::erase_if(Waypoint, [waypoint](MapWaypoint const & entry) { return(entry.Number == waypoint); });
}


void ScenarioClass::Set_Waypoint(WAYPOINT waypoint, Cell cell)
{
	// HomeCell in the map can be any number.
	if (waypoint < 0 || waypoint >= WAYPT_COUNT) {
		return;
	}

	auto it = std::ranges::lower_bound(Waypoint, waypoint, {}, &MapWaypoint::Number);
	if (it != Waypoint.end() && it->Number == waypoint) {
		it->Position = cell;
	} else {
		Waypoint.emplace(it, waypoint, cell);
	}
}


CellClass * ScenarioClass::Get_Waypoint_CellClass(WAYPOINT waypoint) const
{
	return(&Map[Get_Waypoint_Cell(waypoint)]);
}


char const * ScenarioClass::First_Unused_Waypoint_Name(void) const
{
	for (int index = 0; index < WAYPT_COUNT; index++) {
		if (!Is_Valid_Waypoint(index)) {
			return(Waypoint_To_Name(index));
		}
	}
	return("");
}


/// <summary>
/// Returns CELL_NONE if the map has no waypoints.
/// </summary>
Cell ScenarioClass::Get_Random_Waypoint_Cell(void) const
{
	if (Waypoint.empty()) {
		return(CELL_NONE);
	}
	return(Waypoint[Random_Pick(0, (int)Waypoint.size() - 1)].Position);
}
