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
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 *   Assign_Houses -- Assigns multiplayer houses to various players                            *
 *   Clear_Flag_Spots -- Clears flag overlays off the map                                      *
 *   Clear_Scenario -- Clears all data in preparation for scenario load.                       *
 *   Clip_Move -- moves in given direction from given cell; clips to map                       *
 *   Clip_Scatter -- randomly scatters from given cell; won't fall off map                     *
 *   Create_Units -- Creates infantry & units, for non-base multiplayer                        *
 *   Do_Lose -- Display losing comments.                                                       *
 *   Do_Restart -- Handle the restart mission process.                                         *
 *   Do_Win -- Display winning congratulations.                                                *
 *   Fill_In_Data -- Recreate all data that is not loaded with scenario.                       *
 *   Post_Load_Game -- Fill in an inferred data from the game state.                           *
 *   Read_Scenario -- Reads a scenario from disk.                                              *
 *   Read_Scenario_INI -- Read specified scenario INI file.                                    *
 *   Remove_AI_Players -- Removes the computer AI houses & their units                         *
 *   Restate_Mission -- Handles restating the mission objective.                               *
 *   Scan_Place_Object -- places an object >near< the given cell                               *
 *   ScenarioClass::ScenarioClass -- Constructor for the scenario control object.              *
 *   ScenarioClass::Set_Global_To -- Set scenario global to value specified.                   *
 *   Set_Scenario_Name -- Creates the INI scenario name string.                                *
 *   Start_Scenario -- Starts the scenario.                                                    *
 *   Write_Scenario_INI -- Write the scenario INI file.                                        *
 *   ScenarioClass::Do_BW_Fade -- Cause the palette to temporarily shift to B/W.               *
 *   ScenarioClass::Do_Fade_AI -- Process the palette fading effect.                           *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#include "always.h"

#include "scenario.h"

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

	Clear_All_Waypoints();

	strcpy(Description, "");
	strcpy(ScenarioName, "");
	strcpy(BriefingText, "");

	int i;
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


/// <summary>
/// Resets the scenario data back to its defaults.
/// This routine runs before a scenario is read, so that any setting the mission neglects
/// to mention falls back on a sensible value rather than a leftover from the last game.
/// </summary>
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

	// Only a campaign numbers its missions; elsewhere the number is hashed, so every machine uses 1.
	if (Session.Type != GAME_NORMAL) {
		Scen->Scenario = 1;
	}

	// A game played alone starts at the speed it was set up with or last ran at, or at the speed
	// of an order the last scenario left waiting. Orders the last scenario left queued are
	// dropped, since their frame numbers belong to it.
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

	/*
	 * An action movie carries its own sound, so the music the page opened with makes way for
	 * it rather than playing underneath.
	 */
	if (transit_playing && briefing && Scen->ActionMovie != VQ_NONE) {
		Theme.Stop(true);
	}

	// The loadout is picked on this machine alone, so only a campaign offers the screen.
	if (Scen->StartingDropships > 0 && Session.Type == GAME_NORMAL) {
		Dropship_Screen();
	}

	if (briefing) {
		Play_Movie(Scen->ActionMovie, Scen->TransitTheme);
	}

	if (Scen->ActionMovie == VQ_NONE && Scen->TransitTheme != THEME_NONE) {
		// A transit theme already playing behind the briefing hands over to the playlist
		// unless it repeats; one not yet playing is queued.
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
		/*
		 * A mission is named by how hard it is rather than by the slot the computer plays at,
		 * and the two run opposite ways: the computer on its easiest table is the hardest game.
		 */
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

	// A campaign mission's carried-over money and globals are restored after this returns,
	// so the start state is recorded at the first frame rather than here.
	StateHash::Arm_Start();

	ScenarioActive = true;
	TacticalActive = true;

	return(true);
}


/// <summary>
/// Pauses the scenario in progress.
/// The mission clock is stopped for solo play, any in-game movie is suspended, and the
/// tactical map is redrawn with the plain cursor so that the game is left looking tidy
/// while the player is away from it.
/// </summary>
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


/// <summary>
/// Resumes a scenario that was paused.
/// The mission clock starts again, the mouse shape is put back the way the player left it,
/// and any in-game movie picks up where it stopped.
/// </summary>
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
/// Takes control of the game away from the player.
/// This routine is used while a scripted sequence plays out, so that the player cannot
/// interfere with it. The mouse is hidden and all input is discarded until
/// Unlock_Scenario_Input is called.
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


/// <summary>
/// Returns control of the game to the player.
/// This routine undoes Lock_Scenario_Input. The mouse comes back and anything the player
/// typed while input was being ignored is thrown away.
/// </summary>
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
/// Waits for the other players to finish loading the scenario.
/// The network is kept alive and the progress display updated until every machine reports
/// that it is ready. A player who stops making progress is dropped rather than being
/// allowed to hold the game up forever. Solo and skirmish games have nobody to wait for.
/// </summary>
/// <returns>bool; Did everyone make it into the game?</returns>
bool Wait_For_Players_To_Load(void)
{
	if (Session.Type == GAME_NORMAL || Session.Type == GAME_SKIRMISH) {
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


/// <summary>
/// Puts the picture a launch file asked for, or without one the picture the scenario kept from
/// the launch that started it, in place of the game's own loading backdrop, and its bar position
/// in place of the game's. A picture that is missing leaves both alone. The position is taken
/// to be within the picture, so it is centered along with it.
/// </summary>
/// <returns>Returns with where the picture came from, or NULL when the game's own stands.</returns>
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

	Scen->IsReadingScenario = true;
	ScenarioInit++;

	char * ext = name + strlen(name) - 4;

	// Any file but a seed file is read once, both to see whether it asks to be generated and to play.
	CCINIClass requested;
	bool const is_seed_file = (stricmp(ext, ".SED") == 0);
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

	if (Scen->IsRandom) {
		bool loaded = true;
		if (random_map) {
			RandomMapGen.SeedData.Read_INI(requested);
		} else {
			loaded = RandomMapGen.SeedData.Load(name);
		}

		if (loaded) {
			RandomMapGen.SeedData.Fixup_Settings();

			// Such a file makes a new map each match, from the seed every machine was given.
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

	if (state != ScenarioState::Ok) {
		char message[_MAX_PATH + 256];
		char const * text = NULL;

		if (state == ScenarioState::TerrainDamaged) {
			// An older language library answers with an empty string, which would show a
			// message box with nothing in it.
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
			Cell view = Cell((Map.PlayRect.Width + Map.PlayRect.Height) / 2, (Map.PlayRect.Width + Map.PlayRect.Height) / 2);
			bool flag = Environment.Globals[0];
			WAYPOINT waypoint = flag ? Scen->AltHome : Scen->Home;
			if (waypoint >= 0) {
				auto waypoint_index = Scen->Try_Get_Waypoint_Slot_Position(waypoint);
				if (waypoint_index.has_value()) {
					view = Scen->MapWaypoints[waypoint_index.value()].position;
				}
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
	UI_Diplomacy_Close();

	int index;

	Scen->UniqueID = 1000 * 1000;

	PlayerPtr = NULL;

	Scen->Reset();
	TutorialText.Clear_Overrides();

	IonStormClass::Ion_Storm_End();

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

	// Clearing a global left set by the previous game marks a change the next game must not see.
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

	DebugString("Clear_All_Waypoints()\n");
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
	if (Session.Type != GAME_NORMAL && Session.Type != GAME_SKIRMISH) {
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

		if (Session.SkipScoreScreen) {
			DebugString("Passing over the score screen.\n");
		} else {
			Multi_Score_Presentation();
		}

		Session.CurGame++;
		if (Session.CurGame >= MAX_MULTI_GAMES) {
			Session.CurGame = MAX_MULTI_GAMES - 1;
		}

		// Nothing keeps the machines in step past the score screen, so ESC ends this movie alone.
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
	if (Scen->IsNoMapSel) {
#ifdef _DEMO
		if (Scen->GlobalFlags[1].Value) {
			strcpy(Scen->ScenarioName, Scen->AltNextScenarioName);
		} else {
			strcpy(Scen->ScenarioName, Scen->NextScenarioName);
		}
#else
		if (Scen->GlobalFlags[1].Value) {
			Map_Select_Advance(Scen, Scen->AltNextScenarioName);
		} else {
			Map_Select_Advance(Scen, Scen->NextScenarioName);
		}
#endif
	} else {
		Show_Mouse();
		Map_Selection(Scen);
		Hide_Mouse();
	}

	Keyboard->Clear();

	Show_Mouse();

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
	if (Session.Type != GAME_NORMAL && Session.Type != GAME_SKIRMISH) {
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

		if (Session.SkipScoreScreen) {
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


/// <summary>
/// Handles the player abandoning the mission in progress.
/// The scenario is shut down and the exit acknowledgement is spoken. This routine waits
/// for that speech to finish before letting the game fall back out to the menus.
/// </summary>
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

	int timeout = TickCount + (TICKS_PER_SECOND * 20);

	while (Is_Speaking() && timeout > TickCount) {
		Call_Back();
	}

	Stop_Speaking();
	GameActive = false;
}


/// <summary>
/// Sets the name of the scenario being played.
/// The name is what the save game system records and what the mission description and
/// briefing text are looked up by.
/// </summary>
/// <remarks>A NULL name is quietly ignored, leaving the previous name in place.</remarks>
void ScenarioClass::Set_Scenario_Name(char const * name)
{
	if (name != NULL) {
		strncpy(ScenarioName, name, sizeof(ScenarioName));
		ScenarioName[ARRAY_SIZE(ScenarioName) - 1] = '\0';
	}
}


/// <summary>
/// Fills the database from the copy of the scenario file the scenario holds.
/// </summary>
/// <returns>What the INI load returned: 0 when nothing loaded.</returns>
static int Load_Held_Scenario_File(CCINIClass & ini, char const * name, bool withdigest)
{
	DebugString("Load_Held_Scenario_File - %s read from the held copy (%d bytes)\n", name, Scen->SourceFile.Size());

	BufferStraw straw(Scen->SourceFile.Data(), Scen->SourceFile.Size());
	return(ini.Load(straw, withdigest, false, name));
}


/// <summary>
/// Fills the database from the scenario file with the given name: from the copy the scenario
/// keeps when that is the file, and otherwise from disk, whose bytes then replace the kept copy.
/// </summary>
/// <returns>What the INI load returned: 0 when nothing loaded.</returns>
static int Load_Scenario_File(CCINIClass & ini, char const * name, bool withdigest)
{
	if (Scen->SourceFile.Matches(name)) {
		return(Load_Held_Scenario_File(ini, name, withdigest));
	}

	CCFileClass file(name);
	if (!file.Is_Available() || !file.Open(FileClass::READ)) {
		DebugString("Load_Scenario_File - %s is not available\n", name);
		return(0);
	}

	std::vector<char> bytes;
	int size = file.Size();
	if (size > 0) {
		bytes.resize(size);
		int read = file.Read(bytes.data(), size);
		bytes.resize(read > 0 ? read : 0);
	}
	file.Close();

	if (bytes.empty()) {
		return(0);
	}
	DebugString("Load_Scenario_File - %s read from the file (%d bytes)\n", name, (int)bytes.size());

	BufferStraw straw(bytes.data(), (int)bytes.size());
	int result = ini.Load(straw, withdigest, false, file.File_Name());
	if (result != 0) {
		Scen->SourceFile.Assign(name, std::move(bytes));
	}
	return(result);
}


/// <summary>
/// Fetches the side the local player is presented with: that of the country being played.
/// </summary>
/// <returns>Returns with the player's country's side, or the first side when it has none.</returns>
SideType Side_For_Player(void)
{
	HousesType house = Scen->PlayerHouse;
	if (house >= HOUSE_FIRST && house < HouseTypes.Count() && HouseTypes[house]->Side != SIDE_NONE) {
		return(HouseTypes[house]->Side);
	}
	return(SIDE_FIRST);
}


/// <summary>
/// Fetches the artwork to display while a scenario loads.
/// The picture is chosen to suit the player's side and the current screen resolution, and
/// one of the pair available is taken at random so that the loading screen is not always
/// the same one.
/// </summary>
/// <param name="pos">Filled in with the position the loading text belongs at.</param>
/// <returns>Returns with the filename of the backdrop picture to display.</returns>
char const * Pick_Load_Background_Name(Point2D & pos)
{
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

	// Only two sides have loading art, so any other side is shown the first side's.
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


/// <summary>
/// Performs the multiplayer adjustments that must wait for the map.
/// Each side's starting units and any random crates are placed, and everyone is allied
/// with the special house. None of this can be done until every object in the scenario
/// has been read, so it is left until the very end.
/// </summary>
/// <param name="official">Is this one of the maps that shipped with the game?</param>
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


/// <summary>
/// Reads a scenario from the database supplied.
/// This is the workhorse of scenario startup. Whatever scenario was in place is cleared,
/// the theater, side, and rules are prepared, and then every object type in the game is
/// given the chance to read itself in. The loading screen is kept moving throughout, since
/// this can take a while.
/// </summary>
/// <param name="is_mapgen">Is the scenario built by the random map generator?</param>
/// <returns>bool; Was the scenario read successfully?</returns>
ScenarioState Read_Scenario_INI(CCINIClass const & ini, bool is_mapgen)
{
	char buffer[32];

	ScenarioInit++;

	DebugString("Clearing old scenario\n");
	Clear_Scenario();

	// A generated map has no file to hold.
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

	// Outside the branch above because a campaign obeys the launch file too. A scenario
	// can still overrule it through [SpecialFlags].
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

	// Clearing the scenario emptied the countries, and the rules are read only after the
	// side's archives are mounted, so the roster is rebuilt before the side is chosen.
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

	// A launch file's loading picture is kept with the scenario for a restart or a resume.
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

	// Owners are resolved as objects are read, so start positions are settled ahead of them.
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
	CCINIClass mini;
	CCFileClass cfile;
	bool rules_reread = false;

	if (Session.Type == GAME_NORMAL) {
		_splitpath(Scen->ScenarioName, NULL, NULL, buffer, NULL);
		strcat(buffer, ".INI");
		cfile.Set_Name(buffer);

		// When this is the scenario file itself, a restart must apply what the launch applied.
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

	// These rereads come after the map loaded the types' art, so a type they created or whose
	// art they released loads it again.
	if (rules_reread) {
		OverlayTypeClass::Load_Uncached_Art(Scen->Theater);
		BuildingTypeClass::Load_Uncached_Art(Scen->Theater);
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


/// <summary>
/// Fetches the node describing one seat of the match. The player list is in each machine's
/// own order, so a seat is found by the house it was assigned, not by position.
/// </summary>
/// <returns>The node describing that seat, or NULL if the match does not hold it.</returns>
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


/// <summary>
/// Returns the colors a drawn color is picked from: the eight menu colors not taken; when all
/// eight are taken, every other color not taken; and when every color is taken, all of them.
/// </summary>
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


/// <summary>
/// Draws the country and color of each player of a new skirmish or multiplayer match who left
/// them to the game, and gives Session.Computers one entry per computer player. A drawn country
/// has Multiplay=yes, and a drawn color is one Open_Colors returns; a color a player gives is
/// kept, even when another player gives it too. The draws use the scenario's random numbers in
/// house order, so machines that share the seed draw the same values. For a launch or a capture
/// with listed seats, the session also takes the local player's country and color. Call it after
/// Init_Random and before anything reads a player's country or color.
/// </summary>
void Draw_Player_Choices(void)
{
	// A menu match gives only the number of computer players, so earlier entries are replaced.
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
	// Each human player gets the next house, in the order every machine shares.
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

	// With nobody playing, only the computer's last enemy falling can end the match.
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

	// A seat's mask names other seats, not the houses they became. An observer takes no side.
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

	HouseClass * neutral_house = new HouseClass(HouseTypes[HouseTypeClass::From_Name("Neutral")]);
	neutral_house->Scheme = Fetch_Scheme_Index_By_Name("LightGrey", NUM_INTENSITY_LEVELS);
	neutral_house->Initialize_Radar_Color();

	HouseClass * special_house = new HouseClass(HouseTypes[HouseTypeClass::From_Name("Special")]);
	special_house->Scheme = Fetch_Scheme_Index_By_Name("LightGrey", NUM_INTENSITY_LEVELS);
	special_house->Initialize_Radar_Color();
}


/// <summary>
/// Makes up a shortfall of starting locations with open ground, since a map need not declare
/// a start position for everybody playing.
/// </summary>
/// <param name="waypts">The list of starting locations to append to.</param>
/// <param name="usable">How many of the locations may actually be started from; raised as
/// spots are appended.</param>
/// <param name="wanted">How many are needed.</param>
static void Append_Open_Start_Positions(DynamicVectorClass<Cell> & waypts, int & usable, int wanted)
{
	if (usable >= wanted) {
		return;
	}

	DebugString("Multiplayer start waypoint deficiency - looking for more start positions\n");

	while (usable < wanted) {
		Cell trycell = Cell(Map.MapRect.X + Random_Pick(10, Map.MapRect.Width - 10), Map.MapRect.Y + 10 + Random_Pick(0, Map.MapRect.Height - 10));

		trycell = Map.Nearby_Location(trycell, SPEED_TRACK, -1, MZONE_NORMAL, false, Point2D(8, 8));
		if (trycell != CELL_NONE) {
			waypts.Add(trycell);
			usable++;
			DebugString("Random multiplayer start waypoint added at cell %d,%d\n", trycell.X, trycell.Y);
		}
	}
}


/// <summary>
/// Allies the house with whoever the section names: a spawn house, or every playing house
/// of a country. One way, as a campaign house record is.
/// </summary>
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


/// <summary>
/// Reads what a scenario wrote for each held start position: the base plan the computer
/// follows when the scenario asks for it, and the alliances the house starts with.
/// </summary>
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


/// <summary>
/// Settles which numbered start position each playing house holds, from the waypoints the map
/// declares. A house that named a position keeps it while it is free; the rest draw, the first
/// at random and each after it the position furthest from those already held. A house left
/// over when the positions run out holds none until the loaded map can offer open ground.
/// </summary>
/// <param name="official">Is this one of the maps that shipped with the game?</param>
/// <remarks>Calling this again leaves every house that already holds a position alone.</remarks>
static void Assign_Start_Positions(bool official)
{
	static_assert(SPAWN_HOUSE_COUNT == MAX_PLAYERS, "a spawn house names a multiplayer start position");

	/*
	 * Only a playing house holds a position, whatever a launch file wrote for a spectator's seat.
	 */
	int playing = 0;
	for (int index = 0; index < Houses.Count(); index++) {
		HouseClass * housep = Houses[index];
		if (housep->IsObserver || housep->Class->IsMultiplayPassive) {
			housep->SpawnWaypoint = -1;
		} else {
			playing++;
		}
	}

	/*
	 * A seat that named a position by number makes every declared waypoint eligible. Otherwise
	 * an official map is trusted to have placed waypoint 0 onward for as many as play, and
	 * nothing past that run is drawn from; any other map offers every waypoint it placed.
	 */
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

	/*
	 * A house that named a position holds it before anybody draws. When two name the same one,
	 * the first keeps it and the other draws as though it had named none.
	 */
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
	// Keep the cells within two of the start clear so the base unit can deploy in place.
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

	/*
	 * A house the numbered positions could not hold starts on open ground, which needs the loaded
	 * map and so could not be found any earlier. Such a house holds no numbered position.
	 */
	DynamicVectorClass<Cell> open_ground;
	int usable = 0;
	int wanted = 0;
	for (int index = 0; index < Houses.Count(); index++) {
		HouseClass * housep = Houses[index];
		if (!housep->IsObserver && !housep->Class->IsMultiplayPassive && housep->SpawnWaypoint < 0) {
			wanted++;
		}
	}
	Append_Open_Start_Positions(open_ground, usable, wanted);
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

		/*
		**	Place objects; loop through all unit in this category
		*/
		while (deployed_value < max_value) {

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
			} else {
				DebugString("House %s deployed object %s\n", (char const *)hptr->Class->IniName, (char const *)tech->IniName);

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

	/*
	 * An observer starts looking at somebody's start position, or at the middle of the map when
	 * nobody plays, and never holds a position of its own.
	 */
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


/// <summary>
/// Writes the scenario object to the save game stream.
/// The elapsed mission clock is halted across the write so that the time recorded is the
/// one the player will be given back when the game is resumed.
/// </summary>
void ScenarioClass::Save(SaveStreamClass & stream) const
{
	DebugString("Scenario Save: ElapsedTimer = %d\n", (int)ElapsedTimer);
	ElapsedTimer.Stop();


	/*
	 * One member list serves both directions, so it cannot be declared const even though
	 * writing changes nothing.
	 */
	const_cast<ScenarioClass *>(this)->Serialize(stream);

	ElapsedTimer.Start();
}


/// <summary>
/// Reads the scenario object back from the save game stream.
/// The elapsed mission clock is halted across the read for the same reason it is halted
/// across the write, so that it does not advance over the value coming back in.
/// </summary>
void ScenarioClass::Load(SaveStreamClass & stream)
{
	ElapsedTimer.Stop();

	stream.Set_Context("ScenarioClass");
	Serialize(stream);

	ElapsedTimer.Start();
	DebugString("Scenario Load: ElapsedTimer = %d\n", (int)ElapsedTimer);
}


/// <summary>
/// Lists the members the scenario holds.
/// </summary>
/// <param name="stream">The stream carrying the members.</param>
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
	// The scenario file is always kept, but a save includes it only where the deployment asks.
	if (stream.Is_Loading() || DeploymentConfig.CarryScenarioFile) {
		stream.Serialize(SourceFile);
	} else {
		ScenarioFileClass none;
		stream.Serialize(none);
	}

	Serialize_All_Waypoints(stream);
}


/// <summary>
/// Does the computer build as it does in a campaign: from the scenario's base plan, at the
/// plan's cells, with no skirmish power or money interventions?
/// </summary>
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


/// <summary>
/// Sets a global scenario variable by name.
/// This routine is used by trigger and script code that refers to a global by the
/// designer's name rather than by its number.
/// </summary>
/// <returns>bool; What was the previous state of the global? Returns true if there is
/// no global by that name.</returns>
bool ScenarioClass::Set_Global_To(char const * variable_name, bool value)
{
	int index = Global_From_Name(variable_name);
	if (index != -1) {
		return(Set_Global_To(index, value));
	}
	return(true);
}


/// <summary>
/// Fetches the current state of a global scenario variable.
/// </summary>
/// <param name="value">Reference to be filled in with the state of the global.</param>
/// <returns>bool; Was the global index a legal one?</returns>
bool ScenarioClass::Fetch_Global_Value(int global, bool & value)
{
	if (global >= 0 && global < ARRAY_SIZE(GlobalFlags)) {
		value = GlobalFlags[global].Value;
		return(true);
	}
	return(false);
}


/// <summary>
/// Fetches the current state of a global scenario variable by name.
/// </summary>
/// <param name="value">Reference to be filled in with the state of the global.</param>
/// <returns>bool; Was a global of that name found?</returns>
bool ScenarioClass::Fetch_Global_Value(char const * variable_name, bool & value)
{
	int index = Global_From_Name(variable_name);
	if (index != -1) {
		return(Fetch_Global_Value(index, value));
	}
	return(false);
}


/// <summary>
/// Finds the index of the global variable that carries the specified name.
/// The names are supplied by the rules database, so this is how designer-authored logic
/// reaches a global without knowing its number.
/// </summary>
/// <returns>Returns with the index of the global, or -1 if no global carries that
/// name.</returns>
int ScenarioClass::Global_From_Name(char const * variable_name)
{
	for (int i = 0; i < ARRAY_SIZE(GlobalFlags); i++) {
		if (!strcmp(variable_name, GlobalFlags[i].VariableName)) {
			return(i);
		}
	}
	return(-1);
}


/// <summary>
/// Reads the global variable names from an INI database.
/// This routine picks up the name assigned to each global flag so that triggers and
/// scripts can refer to the globals by name.
/// </summary>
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


/// <summary>
/// Sets one of the scenario's local variables.
/// This routine notifies the trigger system whenever the flag actually changes, so that
/// any elapsed time event keyed to this local is restarted.
/// </summary>
/// <returns>bool; What was the previous state of the local? Returns false if the index
/// is out of range.</returns>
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


/// <summary>
/// Sets one of the scenario's local variables by name.
/// </summary>
/// <returns>bool; What was the previous state of the local? Returns true if there is no
/// local by that name.</returns>
bool ScenarioClass::Set_Local_To(char const * variable_name, bool value)
{
	int index = Local_From_Name(variable_name);
	if (index != -1) {
		return(Set_Local_To(index, value));
	}
	return(true);
}


/// <summary>
/// Fetches the current state of a scenario local variable.
/// </summary>
/// <param name="value">Reference to be filled in with the state of the local.</param>
/// <returns>bool; Was the local index a legal one?</returns>
bool ScenarioClass::Fetch_Local_Value(int index, bool & value)
{
	if (index >= 0 && index < ARRAY_SIZE(LocalFlags)) {
		value = LocalFlags[index].Value;
		return(true);
	}
	return(false);
}


/// <summary>
/// Fetches the current state of a scenario local variable by name.
/// </summary>
/// <param name="value">Reference to be filled in with the state of the local.</param>
/// <returns>bool; Was a local of that name found?</returns>
bool ScenarioClass::Fetch_Local_Value(char const * variable_name, bool & value)
{
	int index = Local_From_Name(variable_name);
	if (index != -1) {
		return(Fetch_Local_Value(index, value));
	}
	return(false);
}


/// <summary>
/// Finds the index of the local variable that carries the specified name.
/// </summary>
/// <returns>Returns with the index of the local, or -1 if no local carries that
/// name.</returns>
int ScenarioClass::Local_From_Name(char const * variable_name)
{
	for (int i = 0; i < ARRAY_SIZE(LocalFlags); i++) {
		if (strcmp(variable_name, LocalFlags[i].VariableName) == 0) {
			return(i);
		}
	}
	return(-1);
}


/// <summary>
/// Reads the scenario's local variables from an INI database.
/// Every local is cleared first, then those the designer named are given their name and
/// their starting state.
/// </summary>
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


/// <summary>
/// Writes the scenario's named local variables to an INI database.
/// Locals that the designer never named are not recorded.
/// </summary>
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


/// <summary>
/// Counts the local variables that the designer has named.
/// </summary>
/// <returns>Returns with the number of locals this scenario puts to use.</returns>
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


/// <summary>
/// Finds a local variable slot that has not been claimed.
/// This routine is used by the editor when the designer asks for another local.
/// </summary>
/// <returns>Returns with the index of the first free local, or -1 if all of them are
/// in use.</returns>
int ScenarioClass::First_Unused_Local(void) const
{
	for (int index = 0; index < ARRAY_SIZE(LocalFlags); index++) {
		if (LocalFlags[index].VariableName[0] == '\0') {
			return(index);
		}
	}
	return(-1);
}


/// <summary>
/// Reads the scenario's parameters from an INI database.
/// This routine picks up everything that describes the scenario itself -- the movies, the
/// theme, the carry over money rules, the growth switches and the ambient lighting. The
/// player's house is established here as well, since the objects created afterward attach
/// themselves to it.
/// </summary>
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
		if (house == HOUSE_NONE) {
			house = HOUSE_FIRST;
		}
		PlayerHouse = house;
		PlayerPtr = House_From_HousesType(house);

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


/// <summary>
/// Writes the scenario's parameters to an INI database.
/// This routine is used by the map editor when it saves a scenario back out.
/// </summary>
/// <param name="mplayer">Is the scenario being saved as a multiplayer map?</param>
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


/// <summary>
/// Adjusts a time value to suit the speed of this machine.
/// Use this routine where a delay should feel the same regardless of the processor it
/// runs on. The value is scaled against a normalized machine speed.
/// </summary>
/// <returns>Returns with the time value scaled for this machine.</returns>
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


/// <summary>
/// Submits the scenario state to a CRC calculation.
/// This routine is used by the multiplayer sync check, which compares the CRC taken on
/// each machine in order to spot a game that has drifted out of step.
/// </summary>
/// <param name="checkpoints">When not null, receives the running checksum after each group
/// of values.</param>
void ScenarioClass::Compute_CRC(CRCEngine & crc, std::vector<StateHash::Checkpoint> * checkpoints) const
{
	auto checkpoint = [&](char const * label) {
		if (checkpoints != nullptr) {
			checkpoints->push_back({label, (unsigned int)crc()});
		}
	};

	// The movies and the transit theme are left out: each is a position in a list that every
	// installation builds from its own ART.INI or THEME.INI, and none affects the simulation.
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
	for (int i = 0; i < MapWaypoints.size(); i++) {
		auto waypoint = MapWaypoints[i];
		crc(waypoint.position.X);
		crc(waypoint.position.Y);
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


/// <summary>
/// Fetches a unique identification number.
/// This routine hands out a number that nothing else in the scenario shares.
/// </summary>
/// <returns>Returns with the newly allocated identifier.</returns>
int ScenarioClass::Get_Unique_ID(void)
{
	UniqueID++;

	return(UniqueID);
}


/// <summary>
/// Fetches the cell that a waypoint is anchored to.
/// </summary>
/// <param name="waypoint">The waypoint to look up.</param>
/// <returns>Returns with the cell the waypoint occupies.</returns>
/// <remarks>Only call this routine for a waypoint that has been placed on the map.</remarks>
Cell ScenarioClass::Get_Waypoint_Cell(WAYPOINT waypoint) const
{
	auto waypoint_index = Get_Waypoint_Slot_Position(waypoint);
	return MapWaypoints[waypoint_index].position;
}


/// <summary>
/// Fetches the waypoint's cell as a target.
/// This routine is used where mission and trigger logic needs something it can be sent to
/// rather than a bare cell number.
/// </summary>
/// <returns>Returns with a pointer to the cell object the waypoint occupies.</returns>
/// <remarks>Only call this routine for a waypoint that has been placed on the map.</remarks>
AbstractClass * ScenarioClass::Get_Waypoint_Target(WAYPOINT waypoint) const
{
	auto waypoint_index = Get_Waypoint_Slot_Position(waypoint);	

	return(&Map[MapWaypoints[waypoint_index].position]);
}


/// <summary>
/// Fetches the coordinate at the center of a waypoint's cell.
/// A waypoint that sits under a bridge is lifted to the bridge deck, so that whatever is
/// sent there travels over the span rather than beneath it.
/// </summary>
/// <returns>Returns with the coordinate of the waypoint.</returns>
/// <remarks>Only call this routine for a waypoint that has been placed on the map.</remarks>
Coord ScenarioClass::Get_Waypoint_Coord(WAYPOINT waypoint) const
{
	auto waypoint_index = Get_Waypoint_Slot_Position(waypoint);
	CellClass const * cell = &Map[MapWaypoints[waypoint_index].position];
	Coord coord = cell->Center_Coord();

	if (cell->IsUnderBridge || cell->WasUnderBridge) {
		coord.Z += BRIDGE_LEPTON_HEIGHT;
	}
	return(coord);
}


/// <summary>
/// Has this waypoint been placed on the map?
/// </summary>
/// <param name="waypoint">The waypoint to check.</param>
/// <returns>True when the waypoint is placed, false when it is not.</returns>
bool ScenarioClass::Is_Valid_Waypoint(WAYPOINT waypoint) const
{
	assert(waypoint >= 0);
	assert(waypoint < WAYPT_COUNT);

	if (waypoint < 0 || waypoint >= WAYPT_COUNT) {
		return false;
	}

	return Try_Get_Waypoint_Slot_Position(waypoint).has_value();
}


/// <summary>
/// Reads the waypoint list from an INI database.
/// No cell is touched, so this may run before the map itself has been read.
/// </summary>
void ScenarioClass::Read_Waypoints(CCINIClass const & ini)
{
	char buf[20];
	static char const * const WAYNAME = "Waypoints";

	Clear_All_Waypoints();

	for (int i = 0; i < WAYPT_COUNT; i++) {
		snprintf(buf, sizeof(buf), "%d", i);
        int val = ini.Get_Int(WAYNAME, buf, 0);
		if (val != 0) {
			Set_Waypoint(i, Cell_From_INI_Value(val));
		}
	}
}


/// <summary>
/// Flags the cell under every placed waypoint so that the editor can display them.
/// </summary>
/// <remarks>Call this once the map's cells exist, since initializing them clears the flags.</remarks>
void ScenarioClass::Flag_Waypoint_Cells(void)
{
	for (int i = 0; i < WAYPT_COUNT; i++) {
		if (Is_Valid_Waypoint(i)) {
			Get_Waypoint_CellClass(i)->IsWaypoint = 1;
		}
	}
}


/// <summary>
/// Writes the placed waypoints to an INI database.
/// Waypoints the designer never placed are not recorded.
/// </summary>
void ScenarioClass::Write_Waypoints(CCINIClass & ini) const
{
	static char const * const WAYNAME = "Waypoints";
	char entry[32];

	ini.Clear(WAYNAME);

	for (size_t i = 0; i < MapWaypoints.size(); i++) {
		auto waypoint = MapWaypoints[i];

		snprintf(entry, sizeof(entry), "%d", waypoint.id);
		ini.Put_Int(WAYNAME, entry, Cell_To_INI_Value(waypoint.position));
	}
}


/// <summary>
/// Anchors a waypoint to the specified cell.
/// </summary>
void ScenarioClass::Set_Waypoint(WAYPOINT waypoint, Cell cell)
{
	assert(waypoint >= 0);
	assert(waypoint < WAYPT_COUNT);

	if (MapWaypoints.empty() || MapWaypoints.back().id < waypoint) {
		MapWaypoints.emplace_back(waypoint, cell);
		return;
	}

	auto index = Get_Waypoint_Insertion_Index(waypoint);
	
	if (index < MapWaypoints.size() && MapWaypoints[index].id == waypoint) {
		MapWaypoints[index].position = cell;
	} else {
		MapWaypoints.emplace(MapWaypoints.begin() + index, waypoint, cell);
	}
}


/// <summary>
/// Finds the position where a waypoint belongs in the sorted collection.
/// </summary>
/// <param name="waypoint">The waypoint to place.</param>
/// <returns>Returns with the index where the waypoint belongs.</returns>
std::size_t ScenarioClass::Get_Waypoint_Insertion_Index(WAYPOINT waypoint) const
{
	assert(waypoint >= 0);
	assert(waypoint < WAYPT_COUNT);

	auto it = std::ranges::lower_bound(MapWaypoints, waypoint, {}, &MapWaypoint::id);
	return static_cast<std::size_t>(std::distance(MapWaypoints.begin(), it));
}


/// <summary>
/// Finds the position of a waypoint in the sorted collection.
/// </summary>
/// <param name="waypoint">The waypoint to look up.</param>
/// <returns>Returns with the position, or nothing when the waypoint is not placed.</returns>
std::optional<std::size_t> ScenarioClass::Try_Get_Waypoint_Slot_Position(WAYPOINT waypoint) const
{
	assert(waypoint >= 0);
	assert(waypoint < WAYPT_COUNT);

	auto it = std::ranges::lower_bound(MapWaypoints, waypoint, {}, &MapWaypoint::id);

	if ((it != MapWaypoints.end() && it->id == waypoint)) {
		return static_cast<std::size_t>(std::distance(MapWaypoints.begin(), it));
	}

	return std::nullopt;
}


/// <summary>
/// Finds the position of a placed waypoint in the sorted collection.
/// </summary>
/// <param name="waypoint">The waypoint to look up.</param>
/// <returns>Returns with the position.</returns>
/// <remarks>Only call this routine for a waypoint that has been placed on the map.</remarks>
std::size_t ScenarioClass::Get_Waypoint_Slot_Position(WAYPOINT waypoint) const
{
	auto slot = Try_Get_Waypoint_Slot_Position(waypoint);
	assert(slot.has_value());
	return *slot;
}


/// <summary>
/// Converts a waypoint number into its display name.
/// This routine builds the letter label that the scenario data and the map editor use to
/// identify a waypoint -- "A" through "Z", followed by multi-letter labels beyond that.
/// </summary>
/// <param name="wp">The waypoint number to convert, or -1 for no waypoint.</param>
/// <returns>Returns with a pointer to the name, or an empty string if there is no
/// waypoint.</returns>
/// <remarks>The name is built in a shared buffer, so copy it before calling this routine
/// again.</remarks>
const char * ScenarioClass::Waypoint_To_Name(WAYPOINT wp) const
{
	enum {
		CHAR_COUNT = 26
	};

	static char buffer[8] {'\0'};

	if (wp < 0) {
		buffer[0] = '\0';
		return buffer;
	}

	++wp;
	int pos = 7;

	while (wp > 0) {
		--pos;
		char m = wp % CHAR_COUNT;
		if (m == 0) m = CHAR_COUNT;
		buffer[pos] = m + '@'; // '@' = 'A' - 1
		wp = (wp - m) / CHAR_COUNT;
	}

	return (buffer + pos);
}


/// <summary>
/// Converts a waypoint name back into a waypoint number.
/// This is the counterpart of Waypoint_To_Name and is used when reading waypoint labels
/// out of the scenario data.
/// </summary>
/// <param name="string">The waypoint name to convert.</param>
/// <returns>Returns with the waypoint number. Otherwise, -1 is returned if the text is not
/// a waypoint label at all.</returns>
WAYPOINT ScenarioClass::Waypoint_From_Name(const char * string) const
{
	enum {
		CHAR_COUNT = 26
	};

	int n = 0;
	int len = strlen(string);

	for (int i = len - 1, j = 1; i >= 0; i--, j *= CHAR_COUNT) {
		int c = toupper((unsigned char)string[i]);
		if (c < 'A' || c > 'Z') return -1;

		n += (c - '@') * j; // '@' = 'A' - 1
		if (n > WAYPT_COUNT) return -1;
	}

	return (n - 1);
}


/// <summary>
/// Converts the integer cell representation used by scenario INI files into a cell.
/// </summary>
/// <param name="value">The encoded cell position.</param>
/// <returns>Returns the decoded cell position.</returns>
Cell ScenarioClass::Cell_From_INI_Value(int value)
{
	return Cell(value % 1000, value / 1000);
}


/// <summary>
/// Converts the waypoint position into the integer format used by scenario INI files.
/// </summary>
/// <returns>Returns the encoded cell position.</returns>
int ScenarioClass::Cell_To_INI_Value(Cell cell) const
{
	return cell.Y * 1000 + cell.X;
}



/// <summary>
/// Fetches the cell object that a waypoint is anchored to.
/// </summary>
/// <returns>Returns with a pointer to the cell the waypoint occupies.</returns>
/// <remarks>Only call this routine for a waypoint that has been placed on the map.</remarks>
CellClass * ScenarioClass::Get_Waypoint_CellClass(WAYPOINT waypoint) const
{
	auto waypoint_index = Get_Waypoint_Slot_Position(waypoint);
	Cell cell = MapWaypoints[waypoint_index].position;

	return (&Map[cell]);
}


/// <summary>
/// Finds the name of the first waypoint that has not been placed.
/// This routine is used by the editor when it must offer the designer a fresh waypoint.
/// </summary>
/// <returns>Returns with the name of the first unused waypoint, or an empty string if
/// every waypoint has been placed.</returns>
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
/// Removes every waypoint from the scenario.
/// This routine is used when the scenario is being torn down to make room for another.
/// </summary>
void ScenarioClass::Clear_All_Waypoints()
{
	MapWaypoints.clear();
}



/// <summary>
/// Carries all placed waypoints to or from a save game stream.
/// During loading, the serialized collection replaces the current collection.
/// </summary>
/// <param name="stream">The save stream carrying the waypoint collection.</param>
void ScenarioClass::Serialize_All_Waypoints(SaveStreamClass & stream)
{
    int count = static_cast<int>(MapWaypoints.size());
	stream.Serialize(count);

	if (stream.Is_Loading()) {
		if (count < 0 || count > WAYPT_COUNT) {
			stream.Fail();
			return;
		}

		Clear_All_Waypoints();

		for (int i = 0; i < count; ++i) {
			MapWaypoint waypoint;
			stream.Serialize(waypoint.id);
			stream.Serialize(waypoint.position);

			if (stream.Was_Error()) {
				stream.Fail();
				return;
			}

			if (waypoint.id < 0 || waypoint.id >= WAYPT_COUNT) {
				stream.Fail();
				return;
			}

			Set_Waypoint(waypoint.id, waypoint.position);
		}
	} else {
		for (int i = 0; i < MapWaypoints.size(); ++i) {
			auto waypoint = MapWaypoints[i];

			stream.Serialize(waypoint.id);
			stream.Serialize(waypoint.position);
		}
	}
}
