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

/* $Header: /CounterStrike/INIT.CPP 8     3/14/97 5:15p Joe_b $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : INIT.CPP                                                     *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : January 20, 1992                                             *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 *   Anim_Init -- Initialize the VQ animation control structure.                               *
 *   Bootstrap -- Perform the initial bootstrap procedure.                                     *
 *   Calculate_CRC -- Calculates a one-way hash from a data block.                             *
 *   Init_Authorization -- Verifies that the player is authorized to play the game.            *
 *   Init_Bootstrap_Mixfiles -- Registers and caches any mixfiles needed for bootstrapping.    *
 *   Init_Bulk_Data -- Initialize the time-consuming mixfile caching.                          *
 *   Init_CDROM_Access -- Initialize the CD-ROM access handler.                                *
 *   Init_Color_Remaps -- Initialize the text remap tables.                                    *
 *   Init_Expansion_Files -- Fetch any override expansion mixfiles.                            *
 *   Init_Fonts -- Initialize all the game font pointers.                                      *
 *   Init_Game -- Main game initialization routine.                                            *
 *   Init_Heaps -- Initialize the game heaps and buffers.                                      *
 *   Init_Keys -- Initialize the cryptographic keys.                                           *
 *   Init_Mouse -- Initialize the mouse system.                                                *
 *   Init_One_Time_Systems -- Initialize internal pointers to the bulk data.                   *
 *   Init_Random -- Initializes the random-number generator                                    *
 *   Init_Secondary_Mixfiles -- Register and cache secondary mixfiles.                         *
 *   Load_Recording_Values -- Loads recording values from recording file                       *
 *   Load_Title_Page -- Load the background art for the title page.                            *
 *   Obfuscate -- Sufficiently transform parameter to thwart casual hackers.                   *
 *   Parse_Command_Line -- Parses the command line parameters.                                 *
 *   Parse_INI_File -- Parses CONQUER.INI for special options                                  *
 *   Play_Intro -- plays the introduction & logo movies                                        *
 *   Save_Recording_Values -- Saves recording values to a recording file                       *
 *   Select_Game -- The game's main menu                                                       *
 *   Load_Prolog_Page -- Loads the special pre-prolog "please wait" page.                      *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#include "always.h"

#include "init.h"

#include "_bench.h"
#include "_command.h"
#include "_convert.h"
#include "_deploymentconfig.h"
#include "_font.h"
#include "_keyboar.h"
#include "_logic.h"
#include "_map.h"
#include "_mixfile.h"
#include "_mono.h"
#include "_palette.h"
#include "_pk.h"
#include "_rand.h"
#include "_rect.h"
#include "_rules.h"
#include "_script.h"
#include "_surface.h"
#include "_tactica.h"
#include "_theater.h"
#include "_timer.h"
#include "_tooltip.h"
#include "_uicontrol.h"
#include "_voxel.h"
#include "abstract.h"
#include "addon.h"
#include "aircraft.h"
#include "airctype.h"
#include "alphashp.h"
#include "anim.h"
#include "audio/audioengine.h"
#include "autosave.h"
#include "bench.h"
#include "blight.h"
#include "building.h"
#include "builtype.h"
#include "bullet.h"
#include "bullettype.h"
#include "campaign.h"
#include "ccfile.h"
#include "cell.h"
#include "chat.h"
#include "command.h"
#include "conquer.h"
#include "ctrlgroup.h"
#include "data.h"
#include "dbgprint.h"
#include "deploymentconfig.h"
#include "dialog.h"
#include "dsurface.h"
#include "egos.h"
#include "empulse.h"
#include "enviro.h"
#include "except.h"
#include "expand.h"
#include "factory.h"
#include "fog.h"
#include "gamedirs.h"
#include "gamedlg.h"
#include "getcpu.h"
#include "globals.h"
#include "headless.h"
#include "houstype.h"
#include "incdec.h"
#include "infatype.h"
#include "inline.h"
#include "intro.h"
#include "ion.h"
#include "ionblast.h"
#include "ipxmgr.h"
#include "keyboard.h"
#include "language/language.h"
#include "laser.h"
#include "launcher.h"
#include "light.h"
#include "lightcon.h"
#include "loaddlg.h"
#include "logic.h"
#include "mainopt.h"
#include "mapcapture.h"
#include "misc.h"
#include "mixfile.h"
#include "mono.h"
#include "movie.h"
#include "mplayer.h"
#include "msgbox.h"
#include "netdlg.h"
#include "netdlg2.h"
#include "newmenu.h"
#include "obscure.h"
#include "opents_build.h"
#include "options.h"
#include "overlay.h"
#include "overtype.h"
#include "ovrlight.h"
#include "ownrdraw.h"
#include "partsys.h"
#include "png.h"
#include "queue.h"
#include "ramfile.h"
#include "revent.h"
#include "rndstraw.h"
#include "rules.h"
#include "saveload.h"
#include "savemgr.h"
#include "savever.h"
#include "scenario.h"
#include "scheme.h"
#include "script.h"
#include "sdl/sdlwindow.h"
#include "session.h"
#include "side.h"
#include "skirmish.h"
#include "smudtype.h"
#include "stimer.h"
#include "tactical.h"
#include "tag.h"
#include "team.h"
#include "techno.h"
#include "terrain.h"
#include "theme.h"
#include "timer.h"
#include "tracker.h"
#include "trigger.h"
#include "tube.h"
#include "tutorial.h"
#include "ui/screens/campaign/uicampaign.h"
#include "ui/screens/diplomacy/uidiplomacy.h"
#include "ui/screens/menu/uimenu.h"
#include "ui/screens/version/uiversion.h"
#include "ui/uienginehost.h"
#include "uicontrol.h"
#include "uitooltip.h"
#include "unit.h"
#include "unittype.h"
#include "vein.h"
#include "voc.h"
#include "vox.h"
#include "vqoption.h"
#include "wave.h"
#include "waypoint.h"
#include "winstub.h"
#include "wsproto.h"
#include "wspudp.h"
#include "wwfont.h"

#include "bench.hh"
#include "scrnsel.hh"

#include <algorithm>
#include <conio.h>
#include <ctime>
#include <dos.h>
#include <string>
#include <unordered_set>
#include <vector>

extern VoxelDataStruct DropPodVoxel;

/**********************************************************************
**	Optional parameter control for special options.
*/

/*
**	Enable the set of limited cheat key options.
*/
#ifdef _DEBUG
#define	PARM_PLAYTEST		static_cast<int>(0xF7DDC227u)		// "PLAYTEST"
#endif

/*
**	Enable the full set of cheat key options.
*/
#ifdef _DEBUG
#ifndef PARM_PLAYTEST
#define	PARM_PLAYTEST		static_cast<int>(0xF7DDC227u)		// "PLAYTEST"
#endif
#endif

#define	PARM_INSTALL		static_cast<int>(0xD95C68A2u)		//	"FROMINSTALL"


/****************************************
**	Function prototypes for this module **
*****************************************/
static void Play_Intro(bool sequenced=false);
static void Init_Color_Remaps(void);
static void Init_Heaps(void);
static bool Init_Expansion_Files(void);
static bool Init_One_Time_Systems(void);
static bool Init_Fonts(void);
static bool Init_Bootstrap_Mixfiles(void);
static bool Init_Secondary_Mixfiles(void);
static void Init_Mouse(void);
static bool Bootstrap(void);
static bool Init_Bulk_Data(void);
static void Init_Keys(void);
static bool Init_Rules(void);
static void Init_Commands(void);
static CampaignType Choose_Campaign(void);
static void Init_Threads(void);
void Draw_Version_Text(Surface * surface);
void Version_Dialog(void);

// Codes that the player types in the main menu.
struct CheatEntryStruct {
	bool * State;
	char const * CheatString;
	char const * VersionSuffix;
	bool IsAllowedInMP;
};

static CheatEntryStruct CheatEntries[] = {
	{ &VisceroidsAsSnoBees,    "PENGO",    " PG", false },
	{ &Just4Fun,               "THETEAM",  NULL,  false },
};

static void Cheat_Disable(void);
static bool Cheat_Key_Process(char chr);
static void Cheat_Version_Suffix(char * string);



// Returns true if at least one of the two files was loaded.
static bool Read_INI_And_Expansion(CCINIClass & ini, char const * basename, char const * expansion)
{
	char const * const names[] = {basename, expansion};
	bool read = false;

	for (char const * name : names) {
		CCFileClass file(name);

		if (file.Is_Available() == false) {
			continue;
		}

		if (ini.Load(file, false)) {
			read = true;
		} else {
			DebugString("Failed to load %s!\n", name);
		}
	}

	return(read);
}


/***********************************************************************************************
 * Init_Game -- Main game initialization routine.                                              *
 *                                                                                             *
 *    Perform all one-time game initializations here. This includes all                        *
 *    allocations and table setups. The intro and other one-time startup                       *
 *    tasks are also performed here.                                                           *
 *                                                                                             *
 * INPUT:   argc,argv   -- Command line arguments.                                             *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   Only call this ONCE!                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   10/07/1992 JLB : Created.                                                                 *
 *=============================================================================================*/
int Init_Game(int , char * [])
{
	DebugString("Init Game\n");
	Scen = new ScenarioClass;

	if (Scen == NULL) {
		DebugString("Failed to instantiate Scenario!\n");
		return(-1);
	}

	Rule = new RulesClass;

	if (Rule == NULL) {
		DebugString("Failed to instantiate Rules!\n");
		return(-1);
	}

#ifdef _DEBUG
	DebugString("Creating benchmarks\n");
	Benches = new Benchmark [BENCH_COUNT];
#endif

	/*
	**	Initialize the encryption keys.
	*/
	DebugString("Init Encryption Keys.\n");

	Init_Keys();

	/*
	**	Bootstrap as much as possible before error-prone initializations are
	**	performed. This bootstrap process will enable the error message
	**	handler to function.
	*/
	DebugString("Bootstrap.....");

	if (!Bootstrap()) {
		DebugStringNoPrefix(" ..Failed to bootstrap!\n");
		return(-1);
	}

	DebugStringNoPrefix(" ...OK\n");

	/*
	**	Check for an initialize a working mouse pointer. Display error and bail if
	**	no mouse driver is installed.
	*/
	DebugString("Init Mouse\n");

	Init_Mouse();

	/*
	**	Register and cache any secondary mixfiles.
	*/
	DebugString("Init Secondary Mixfiles.....");

	if (!Init_Secondary_Mixfiles()) {
		DebugStringNoPrefix(" ...Failed!!!\n");
		return(-1);
	}

	DebugStringNoPrefix(" ...OK\n");

	DebugString("Init Campaigns\n");
	Init_Campaigns();

	/*
	**	Initialize the game object heaps as well as other rules-dependant buffer allocations.
	*/
	DebugString("Init Heaps\n");
	Init_Heaps();

	DebugString("Init Threads\n");
	Init_Threads();

	/*
	**	Read game options.
	*/
	DebugString("Reading Game Settings\n");
	Options.Load_Settings();
	SaveManager.Autosave.Set_Interval(Options.AutoSaveInterval);

	/*
	**	Initialize the animation system.
	*/
	DebugString("Init Anim System\n");
	Anim_Init();

	/*
	**	Play the startup animation.
	*/
	if (!Launch::Replaces_Menu()) {
		if (Special.IsFromInstall == true) {
			DebugString("Playing first time intro sequence.\n");
			Play_Movie("EVA.VQA", THEME_NONE, false);
		}

		DebugString("Playing startup movies.\n");
		Play_Movie("WWLOGO.VQA", THEME_NONE);
		if (!Get_New_Menu()->MixFile) {
			if (CCFileClass("FS_TITLE.VQA").Is_Available() == true) {
				Play_Movie("FS_TITLE.VQA", THEME_NONE, false);
			} else {
				Play_Movie("STARTUP.VQA", THEME_NONE, false);
			}
		}
	}

	Draw_Menu_Background();
	Call_Back();

	/*
	**	Initialize the text remap tables.
	*/
	DebugString("Init Color Remap Tables\n");
	Init_Color_Remaps();

	/*
	**
	*/
	DebugString("Creating TacticalMap\n");

	delete TacticalMap;
	TacticalMap = new Tactical;

	if (TacticalMap == NULL) {
		DebugString("Failed to create TacticalMap!\n");
		return(-1);
	}

	/*
	**	Set the logic page to the seenpage.
	*/
	LogicalSurface = HiddenSurface;

	/*
	**	Initialize the bulk data. This takes the longest time and must be performed once
	**	before the regular game starts.
	*/
	DebugString("Init Bulk Data\n");

	if (!Init_Bulk_Data()) {
		return(-1);
	}

	DebugString("Reading %s\n", DeploymentConfig.UIFile.c_str());
	if (!UIControls.Read_INI_File(DeploymentConfig.UIFile.c_str(), true)) {
		DebugString("%s not found, using the defaults.\n", DeploymentConfig.UIFile.c_str());
	}

	/*
	**
	*/
	DebugString("Reading %s\n", DeploymentConfig.SoundFile.c_str());

	CCINIClass voc_ini;
	if (!Read_INI_And_Expansion(voc_ini, DeploymentConfig.SoundFile.c_str(), DeploymentConfig.SoundExpansionFile.c_str())) {
		DebugString("Failed to read %s or %s!\n", DeploymentConfig.SoundFile.c_str(), DeploymentConfig.SoundExpansionFile.c_str());
		return(-1);
	}

	Free_Vocs();
	Init_Vocs(voc_ini);

	/*
	**	Find and process any rules for this game.
	*/
	DebugString("Init Rules\n");

	if (!Init_Rules()) {
		DebugString("Failed to initialize Rules!\n");
		return(-1);
	}

	Prepare_Theater_Roster();

	Prepare_Side_Roster();

	DebugString("Reading %s\n", DeploymentConfig.ThemeFile.c_str());

	CCINIClass theme_ini;
	if (!Read_INI_And_Expansion(theme_ini, DeploymentConfig.ThemeFile.c_str(), DeploymentConfig.ThemeExpansionFile.c_str())) {
		DebugString("Failed to read %s or %s!\n", DeploymentConfig.ThemeFile.c_str(), DeploymentConfig.ThemeExpansionFile.c_str());
		return(-1);
	}

	Theme.Free_Themes();
	Theme.Init_Themes(theme_ini);
	Theme.Scan();

	Session.MaxPlayers = Rule->MaxPlayers;

	GadgetClass::Set_Color_Scheme(DEFAULT_GADGET_SCHEME);


	/*
	**	Initialize the multiplayer score values
	*/
	Session.GamesPlayed = 0;
	Session.NumScores = 0;
	Session.CurGame = 0;
	for (int i = 0; i < MAX_MULTI_NAMES; i++) {
		Session.Score[i].Name[0] = '\0';
		Session.Score[i].Wins = 0;
		// -1 = this player didn't play this round
		for (int j = 0; j < MAX_MULTI_GAMES; j++) {
			Session.Score[i].Kills[j] = -1;
			Session.Score[i].Lost[j] = -1;
			Session.Score[i].Built[j] = -1;
			Session.Score[i].Score[j] = -1;
		}
	}

	/*
	**	Copy the title screen's palette into the GamePalette & OriginalPalette,
	**	because the options Load routine uses these palettes to set the brightness, etc.
	*/
//	GamePalette = CCPalette;
//	InGamePalette = CCPalette;
//	OriginalPalette = CCPalette;

	Init_Random();

	DebugString("Init Commands\n");
	Init_Commands();

	OwnerDraw::Prepare_Resources();

	DebugString("Game Init Completed.\n");

	return(0);
}


/// <summary>
/// You can call this again. Campaigns that already exist are updated.
/// </summary>
void Init_Campaigns(void)
{
	bool found = false;

	for (std::string const & name : Search_Files("BATTLE*.INI")) {
		CCFileClass file(name.c_str());
		CCINIClass * ini = new CCINIClass;
		ini->Load(file, false);

		if (stricmp(name.c_str(), DeploymentConfig.BattleFile.c_str()) == 0) {
			found = true;
		}

		Read_Battle_INI(*ini);
		delete ini;
	}

	if (!found) {
		CCFileClass file(DeploymentConfig.BattleFile.c_str());
		CCINIClass * ini = new CCINIClass;

		if (ini != NULL) {
			ini->Load(file, false);
			Read_Battle_INI(*ini);
			delete ini;
		}
	}

	CCFileClass file(DeploymentConfig.BattleExpansionFile.c_str());
	if (file.Is_Available() == true) {
		CCINIClass * ini = new CCINIClass;

		if (ini != NULL) {
			ini->Load(file, false);
			Read_Battle_INI(*ini);
			delete ini;
		}
	}
}


/// <summary>
/// Call this before you load a map. The theaters of Firestorm are added even if Firestorm isn't
/// enabled, so that the numbers of the theaters are always the same.
/// </summary>
void Prepare_Theater_Roster(void)
{
	bool declared = Rule->Do_Theaters(*RuleINI);

	if (Addon_Installed(ADDON_FIRESTORM)) {
		declared |= Rule->Do_Theaters(FSRuleINI);
	}

	// Without a list, there are only the two theaters of the original game.
	if (!declared) {
		TheaterClass::One_Time();
	}

	for (int index = 0; index < Theaters.Count(); index++) {
		Theaters[index]->Read_INI(*RuleINI);

		if (Addon_Installed(ADDON_FIRESTORM)) {
			Theaters[index]->Read_INI(FSRuleINI);
		}

		DebugString("Theater %d: %s\n", index, Theaters[index]->Name());
	}
}


/// <summary>
/// Creates the countries and sides from the rules. Call this before you use the side of a house or
/// load the music.
/// </summary>
void Prepare_Side_Roster(void)
{
	Rule->Do_HouseTypes(*RuleINI);
	Rule->Do_Sides(*RuleINI);

	for (int index = 0; index < HouseTypes.Count(); index++) {
		HouseTypes[index]->Read_INI(*RuleINI);
	}
}


/// <summary>
/// The campaigns of the base game aren't available while an addon is enabled.
/// </summary>
bool Campaign_Available(CampaignClass * campaign)
{
	if (Addon_Enabled(ADDON_ANY) == true) {
		int addon = campaign->RequiredAddon;
		if (addon == ADDON_BASE_GAME) {
			return(false);
		}
		if (addon >= ADDON_ANY && addon < ADDON_COUNT && Addon_Enabled((AddonType)addon)) {
			return(true);
		}
		return(false);
	}

	if (campaign->RequiredAddon == ADDON_BASE_GAME) {
		return(true);
	}

	return(false);
}


static CampaignType Choose_Campaign(void)
{
	if (Campaigns.Count() == 0) {
		Init_Campaigns();

		if (Campaigns.Count() == 0) {
			return(CAMPAIGN_NONE);
		}
	}

	std::optional<UICampaignEntry> picked = UI_Campaign_Dialog();
	return(picked.has_value() ? (CampaignType)picked->Campaign : CAMPAIGN_NONE);
}


static bool Init_Rules(void)
{
	CCINIClass * rules = new CCINIClass;
	CCFileClass rules_file(DeploymentConfig.RulesFile.c_str());
	rules->Load(rules_file, false);

	CCFileClass art_file(DeploymentConfig.ArtFile.c_str());

	if (!ArtINI.Load(art_file, false)) {
		DebugString("Failed to load %s!\n", DeploymentConfig.ArtFile.c_str());
		return(false);
	}

	CCINIClass art_ini;
	CCFileClass art_fs_file(DeploymentConfig.ArtExpansionFile.c_str());

	if (art_fs_file.Is_Available() == true) {
		art_ini.Load(art_fs_file, false);
	}

	if (Addon_Installed(ADDON_FIRESTORM)) {
		CCFileClass rules_fs_file(DeploymentConfig.RulesExpansionFile.c_str());
		if (rules_fs_file.Is_Available() == true) {
			CCINIClass rule_fs;
			if (!FSRuleINI.Load(rules_fs_file, false)) {
				DebugString("Failed to load %s!\n", DeploymentConfig.RulesExpansionFile.c_str());
				return(false);
			}
		}
	}

	CCFileClass rules_mp_file(DeploymentConfig.MultiplayerRulesFile.c_str());

	if (rules_mp_file.Is_Available() == true) {
		if (!MPRuleINI.Load(rules_mp_file, false)) {
			DebugString("Failed to load %s!\n", DeploymentConfig.MultiplayerRulesFile.c_str());
		}
	}

	if (Addon_Installed(ADDON_FIRESTORM)) {
		CCFileClass rules_mp_fs_file(DeploymentConfig.MultiplayerRulesExpansionFile.c_str());
		if (rules_mp_fs_file.Is_Available() == true) {
			if (!FSMPRuleINI.Load(rules_mp_fs_file, false)) {
				DebugString("Failed to load %s!\n", DeploymentConfig.MultiplayerRulesExpansionFile.c_str());
			}
		}
	}

	RuleINI = rules;

	Rule->Color_Schemes(*RuleINI);
	Rule->Do_Movies(ArtINI);
	Rule->Do_Movies(art_ini);
	Rule->Audio_Visual_Rules(*RuleINI);
	Rule->MPlayer(*RuleINI);
	Rule->MPlayer(MPRuleINI);

	Session.Options.UnitCount = Rule->MPUnitCount;
	BuildLevel = Rule->MPBuildLevel;
	Session.Options.Credits = Rule->MPMoney;
	Session.Options.FogOfWar = false;
	Session.Options.BridgeDestruction = Rule->IsMPBridgeDestruction;
	Session.Options.Goodies = Rule->IsMPCrates;
	Session.Options.Bases = Rule->IsMPBasesOn;
	Session.Options.CTF = Rule->IsMPCaptureTheFlag;
	Session.Options.AIPlayers = 0;
	Session.Options.AIDifficulty = DIFF_NORMAL;

	CCFileClass lang_file(DeploymentConfig.LanguageRulesFile.c_str());

	if (lang_file.Is_Available() == true) {
		CCINIClass lang_ini;

		// The digest of the file is wrong or missing.
		if (lang_ini.Load(lang_file, true) > 1) {
			return(false);
		}

		Rule->Addition(lang_ini);
	}

	// Each scenario starts again from these values.
	Rule->Set_Baseline();

	CCFileClass ai_file(DeploymentConfig.AIFile.c_str());
	AIINI.Load(ai_file, true);

	if (Addon_Installed(ADDON_FIRESTORM)) {
		CCFileClass ai_fs_file(DeploymentConfig.AIExpansionFile.c_str());
		if (ai_fs_file.Is_Available() == true) {
			CCINIClass ai_fs_ini;
			if (!FSAIINI.Load(ai_fs_file, false)) {
				DebugString("Failed to load %s!\n", DeploymentConfig.AIExpansionFile.c_str());
				return(false);
			}
		}
	}

	return(true);
}


/***********************************************************************************************
 * Select_Game -- The game's main menu                                                         *
 *                                                                                             *
 * INPUT:                                                                                      *
 *    fade     if true, will fade the palette in gradually                                     *
 *                                                                                             *
 * OUTPUT:                                                                                     *
 *    none.                                                                                    *
 *                                                                                             *
 * WARNINGS:                                                                                   *
 *    none.                                                                                    *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/05/1995 BRR : Created.                                                                 *
 *=============================================================================================*/
bool Select_Game(bool )
{
	bool gameloaded;				// Has the game been loaded from the menu?
	int selection;					// the default selection
	bool process;					// false = break out of while loop

	static int protocol = -1;

	//Theme.Play_Song(Fetch_Main_Menu_Theme());

	Show_Mouse();

restart:
	// We come back here if a scenario couldn't be loaded.
	Prep_For_No_Side();

	gameloaded = false;
	process = true;

	/*
	**	[Re]set any globals that need it, in preparation for a new scenario
	*/
	GameActive = true;
	PlayerPtr = NULL;
	DoList.clear();
	OutList.clear();
	Frame = 0;
	Scen->MissionTimer = 0;
	Scen->MissionTimer.Stop();
	Scen->CDifficulty = DIFF_NORMAL;
	Scen->Difficulty = DIFF_NORMAL;
	PlayerWins = false;
	PlayerLoses = false;
	PlayerRestarts = false;
	PlayerAborts = false;
	Session.ObiWan = false;
	Session.AIOnly = false;

	bool const from_install = Special.IsFromInstall;
	Special.Init();
	Special.IsFromInstall = from_install;
	Special.IsInert = Debug_Inert;
	Special.IsSpeedBuild = Debug_SpeedBuild;

	// These options aren't in the menus. The last game can have set them from a launch file or a
	// saved game.
	Session.Options.CoachMode = false;
	Session.Options.AITakeover = true;
	Session.Options.BuildOffAlly = false;
	Session.Options.AutoDeployMCV = false;
	Session.Options.AttackNeutralUnits = false;
	Session.Options.ScrapMetal = false;
	Session.Options.SharedControl = false;
	Session.Options.PlayMovies = false;

	// Otherwise, a map with the same name would be loaded from this copy.
	Scen->SourceFile.Clear();
#ifdef _DEBUG
	Debug_Unshroud = false;
#endif
	Map.Set_Cursor_Shape(NULL);
	Map.PendingObjectPtr = 0;
	Map.PendingObject = 0;
	Map.PendingHouse = HOUSE_NONE;

	Session.ProcessTicks = 0;
	Session.ProcessFrames = 0;
	Session.WorstStallTicks = 0;
	Session.PreviousWorstStallTicks = 0;
	Session.DesiredFrameRate = 30;
	NewMaxAheadFrame1 = 0;
	NewMaxAheadFrame2 = 0;

	/*
	**	Init multiplayer game scores.  Let Wins accumulate; just init the current
	**	Kills for this game.  Kills of -1 means this player didn't play this round.
	*/
	for (int i = 0; i < MAX_MULTI_GAMES; i++) {
		Session.Score[i].Kills[Session.CurGame] = -1;
	}

	/*
	**	Set default mouse shape
	*/
	Map.Set_Default_Mouse(MOUSE_NORMAL, false);

	if (ToolTips != NULL) {
		ToolTips->Activate(false);
	}

	/*
	**	If the last game we played was a multiplayer game, jump right to that
	**	menu by pre-setting 'selection'.
	*/
	if (Session.Type == GAME_NORMAL) {
		selection = SEL_NONE;
	} else {
		selection = SEL_MULTIPLAYER_GAME;
	}

	/*
	**	Main menu processing; only do this if we're not in editor mode.
	*/
	if (!Debug_Map) {

		if (Headless::Is_Active()) {
			Headless::Run();
			return(false);
		}

		/*
		**	Menu selection processing loop
		*/
		Theme.Play_Song(Fetch_Main_Menu_Theme());

		if (Launch::Is_Game_Requested()) {
			if (!Launch::Prepare(gameloaded)) {
				return(false);
			}
			process = false;
			Theme.Stop(true);
		}

		while (process) {

			/*
			**	Display menu and fetch selection from player.
			*/
			if (PacketTransport) {
				Ipx.Shutdown();
			}

			if ((selection == SEL_NONE) && !Debug_ForceScenario) {
				if (Get_New_Menu()->MixFile) {
					selection = New_Main_Menu();
				} else {
					selection = Main_Menu();
				}
			}

			if (Debug_ForceScenario) {
				selection = SEL_CAMPAIGN_GAME;
			}

			Call_Back();

			switch (selection) {

				case SEL_NEW_SCENARIO:
					new (&Environment) EnvironmentClass;
					Expansion_Dialog();
					Theme.Stop(true);
					Session.Type = GAME_NORMAL;
					process = false;
					break;

				case SEL_CAMPAIGN_GAME: {
					new (&Environment) EnvironmentClass;

					Scen->Campaign = Choose_Campaign();
					if (Scen->Campaign == CAMPAIGN_NONE) {
						process = true;
						selection = SEL_NONE;
						break;
					}

					Theme.Stop(true);

					int timeout = (TickCount + 5 * TIMER_SECOND);

					while (Theme.Still_Playing() && (timeout > TickCount)) {
						Call_Back();
					}

					Theme.Stop();
					Session.Type = GAME_NORMAL;
					process = false;
					break;
				}

				/*
				**	Load a saved game.
				*/
				case SEL_LOAD_GAME:
					if (LoadOptionsClass().Load()) {
						Theme.Stop();
						IonStormClass::Restart_Audio();
						process = false;
						gameloaded = true;
					} else {
						Prep_For_No_Side();
						selection = SEL_NONE;
					}

					break;

				/*
				**	SEL_MULTIPLAYER_GAME: set 'Session.Type' to network play.
				*/
				case SEL_MULTIPLAYER_GAME: {
						Session.Read_MultiPlayer_Settings();
						Prepare_Side_Roster();

						Session.Suspended = 0;

						switch (Session.Type) {
							/*
							**	If 'Session.Type' isn't already set up for a multiplayer game,
							**	we must prompt the user for which type of multiplayer game
							**	they want.
							*/
						case GAME_NORMAL:
							if (Get_New_Menu()->MixFile == NULL) {
								Session.Type = Select_MPlayer_Game();
								Session.IsWDT = false;
								if (Session.Type == GAME_NORMAL) {
									selection = SEL_NONE;
								}
								if (Session.Type == GAME_SKIRMISH) {
									continue;
								}
							} else {
								selection = SEL_NONE;
								continue;
							}
							break;

						case GAME_SKIRMISH:
							if (!Skirmish_Mode_Dialog()) {
								Session.Type = GAME_NORMAL;
								selection = SEL_NONE;
							}
							break;

						}
					}
					switch (Session.Type) {
						/*
						**	Internet
						*/
						case GAME_INTERNET:
						case GAME_SKIRMISH:
							Theme.Stop(true);
							process = false;
							break;

						case GAME_IPX: {
							Cheat_Disable();
							Session.Read_MultiPlayer_Settings();
							Prepare_Side_Roster();

							Session.Type = GAME_IPX;
							Session.CommProtocol = COMM_PROTOCOL_MULTI_E_COMP;

							Ipx.Configure_LAN();

							/*
							**	Init network system & remote-connect
							*/
							Draw_Menu_Background();

							if (Net2Init_Network() && Net2Remote_Connect()) {
								process = false;
								Theme.Stop(true);
							} else {
								// user hit cancel, or init failed
								Session.Type = GAME_NORMAL;
								selection = SEL_NONE;

								Ipx.Shutdown();
							}
						}
						break;
					}
					break;

				/*
				**	Play a VQ
				*/
				case SEL_INTRO:
					Theme.Stop();
					if (Debug_Flag) {
						Play_Intro(Debug_Flag);
					} else {
						Choose_Side();
						Clear_Option(OPTION_PLAY_FROM_MIXFILE);
						Play_Movie("SIZZLE1.VQA");
						Set_Option(OPTION_PLAY_FROM_MIXFILE);
					}
					Theme.Queue_Song(Fetch_Main_Menu_Theme());
					selection = SEL_NONE;
					break;

				case SEL_OPTIONS:
					selection = SEL_NONE;
					Main_Options_Dialog();
					break;

				case SEL_VERSION: {
					selection = SEL_NONE;
					Version_Dialog();
					break;
				}

				case SEL_VIEW_CREDITS: {
						selection = SEL_NONE;
						Show_Who_Was_Responsible();
						Theme.Queue_Song(Fetch_Main_Menu_Theme());
					}
					break;

				/*
				**	Exit to DOS.
				*/
				case SEL_EXIT: {
						Theme.Stop(true);

						int timeout = (TickCount + 50 * TIMER_SECOND);

						while (Theme.Still_Playing() && Is_Speaking() && (timeout > TickCount)) {
							Call_Back();
						}

						Theme.Stop();

						return(false);
					}

				/*
				**	Display the hall of fame.
				*/
				case SEL_FAME:
					break;

				default:
					break;
			}
		}
	} else {

		/*
		** For Debug_Map (editor) mode to load scenario
		*/
		//Scen.Set_Scenario_Name("SCG01EA.INI");
	}

	/*
	**	Don't carry stray keystrokes into game.
	*/
	Keyboard->Clear();
	SaveManager.Reset_Multiplayer_Save_State();
	EventClass::Reset_Announcements();
	Session.Reset_Departures();

	/*
	**	Initialize the random number generator(s)
	*/
	Init_Random();

	/*
	**	Load the scenario.
	*/
	if (!gameloaded && !Session.LoadGame) {
		DebugString("About to load a %d player game.\n",Session.Players.Count());

		/*
		**	Start_Scenario() changes the palette; so, fade out & clear the screen
		**	before calling it.
		*/
		Hide_Mouse();

		if (selection != SEL_CAMPAIGN_GAME) {
			HiddenSurface->Fill(0);
			Update_Visible_Surface(HiddenSurface);
		}

		Show_Mouse();

		if (Session.Type != GAME_NORMAL) {
			Draw_Player_Choices();
			Session.PlayerHouse = (HousesType)Session.Players[0]->Player.House;
		}

		if (!Launch::Is_Active()) {
			Session.CampaignDifficulty = (DiffType)Options.Difficulty;
			Session.CampaignCDifficulty = (DiffType)(DIFF_COUNT - 1 - Options.Difficulty);
		}

		if (Session.Type == GAME_NORMAL && !Launch::Is_Active()) {
			Session.Options.GameSpeed = Options.GameSpeed;
		}

		if (Session.Type != GAME_NORMAL || Debug_ForceScenario || Launch::Is_Active()) {
			if (!Start_Scenario(Scen->ScenarioName, true, Launch::Is_Active() ? Scen->Campaign : CAMPAIGN_NONE)) {
				if (Debug_Map) {
					return(false);
				} else {
					goto restart;
				}
			}
		} else {
			if (!Start_Scenario(Campaigns[Scen->Campaign]->ScenarioName, true, Scen->Campaign)) {
				if (Debug_Map) {
					return(false);
				} else {
					goto restart;
				}
			}
		}

		// Loading the mission has reset the global variables, so set those from the launch file
		// now.
		if (Launch::Is_Active() && Session.Type == GAME_NORMAL) {
			for (int index = 0; index < ARRAY_SIZE(Environment.Globals); index++) {
				Scen->Set_Global_To(index, Environment.Globals[index]);
			}
		}

		Launch::Scenario_Started();

		if (Special.IsFromInstall == true) {
			Show_Mouse();
		}

		Special.IsFromInstall = false;
	}

	DebugString("IsTGrowth = %d\n", Special.IsTGrowth);
	DebugString("IsTSpread = %d\n", Special.IsTSpread);

	if (Session.Type != GAME_NORMAL && Session.Type != GAME_SKIRMISH) {
		Session.Create_Connections();
		Launch::Announce_Master();
		SaveManager.Multiplayer_Saves_Begin_Match(gameloaded || Session.LoadGame);

		if (Session.Type == GAME_IPX) {
			Ipx.Set_Timing(std::max<unsigned>(TIMER_SECOND / 4, Ipx.Global_Response_Time() + 2), (unsigned int) -1, 10 * TIMER_SECOND);

			Ipx.Set_External_Timing(std::max<unsigned>(TIMER_SECOND, Ipx.Global_Response_Time() + 2), (unsigned int) -1, 10 * TIMER_SECOND);
		} else {
			if (Session.Type == GAME_INTERNET) {

				Ipx.Set_Timing(std::max<unsigned>(TIMER_SECOND, Ipx.Global_Response_Time() + 2), (unsigned int) -1, 10 * TIMER_SECOND);
			}
		}
	}

	/*
	**	Hide the SeenPage; force the map to render one frame.  The caller can
	**	then fade the palette in.
	**	(If we loaded a game, this step will fade out the title screen.  If we
	**	started a scenario, Start_Scenario() will have played a couple of VQ
	**	movies, which will have cleared the screen to black already.)
	*/
	Call_Back();
	Hide_Mouse();

	HiddenSurface->Fill(0);
	Update_Visible_Surface(HiddenSurface);
	Show_Mouse();
	LogicalSurface = HiddenSurface;
	Map.Override_Mouse_Shape(MOUSE_NO_MOVE);
	Map.Revert_Mouse_Shape();

	/*
	**	Sidebar is always active in hi-res.
	*/
	if (!Debug_Map) {
		Map.Activate(1);
	}

	Map.Flag_To_Redraw();
	Call_Back();

	Hide_Mouse();

	return(true);
}


/***********************************************************************************************
 * Play_Intro -- plays the introduction & logo movies                                          *
 *                                                                                             *
 * INPUT:                                                                                      *
 *                                                                                             *
 * OUTPUT:                                                                                     *
 *    none.                                                                                    *
 *                                                                                             *
 * WARNINGS:                                                                                   *
 *    none.                                                                                    *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/06/1995 BRR : Created.                                                                 *
 *   05/08/1996 JLB : Modified for Red Alert and direction control.                            *
 *=============================================================================================*/
static void Play_Intro(bool sequenced)
{
	static VQType _counter = VQ_FIRST;

	//Keyboard->Clear();
	if (sequenced) {
		if (_counter <= VQ_FIRST) _counter = (VQType)Movies.Count();
		if (_counter == Movies.Count()) _counter--;
		//Hide_Mouse();
		//VisiblePage.Clear();
		//Show_Mouse();
		Play_Movie(VQType(_counter--), THEME_NONE);

//		Show_Mouse();
	} else {
		//Hide_Mouse();
		//VisiblePage.Clear();
		//Show_Mouse();
		//Play_Movie(VQ_TITLE, THEME_NONE, false);
	}
}


/***********************************************************************************************
 * Anim_Init -- Initialize the VQ animation control structure.                                 *
 *                                                                                             *
 *    VQ animations are controlled by a structure passed to the VQ player. This routine        *
 *    initializes the structure to values required by C&C.                                     *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   Only need to call this routine once at the beginning of the game.               *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   12/20/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
void Anim_Init(void)
{
	Initialize_Options();
	Set_Option(OPTION_PLAY_FROM_MIXFILE);
}


/***********************************************************************************************
 * Parse_Command_Line -- Parses the command line parameters.                                   *
 *                                                                                             *
 *    This routine should be called before the graphic mode is initialized. It examines the    *
 *    command line parameters and sets the appropriate globals. If there is an error, then     *
 *    it outputs a command summary and then returns false.                                     *
 *                                                                                             *
 * INPUT:   argc  -- The number of command line arguments.                                     *
 *                                                                                             *
 *          argv  -- Pointer to character string array that holds the individual arguments.    *
 *                                                                                             *
 * OUTPUT:  bool; Was the command line parsed successfully?                                    *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   03/18/1995 JLB : Created.                                                                 *
 *=============================================================================================*/
bool Parse_Command_Line(int argc, char * argv[])
{
	/*
	**	Parse the command line and set globals to reflect the parameters
	**	passed in.
	*/
	//Whom = HOUSE_GOOD;
	Special.Init();

	Debug_Map = false;
#ifdef _DEBUG
	Debug_Unshroud = false;
#endif

	for (int index = 1; index < argc; index++) {
		char arg_string[512];
		char * string = arg_string;		// Pointer to argument.

		char * dest = arg_string;
		for (char * src = argv[index]; *src != '\0' && dest < &arg_string[sizeof(arg_string) - 1]; src++) {
			if (*src != '"') {
				*dest++ = *src;
			}
		}
		*dest = '\0';

		char original[512];
		strcpy(original, arg_string);
		strupr(string);

		/*
		**	Print usage text only if requested.
		*/
		if (stricmp("/?", string) == 0 || stricmp("-?", string) == 0 || stricmp("-h", string) == 0 || stricmp("/h", string) == 0) {
#ifdef _DEBUG
			Debug_Enable_Console();
#endif

			/*
			**	Unrecognized command line parameter... Display usage
			**	and then exit.
			*/
			puts(Fetch_String(TXT_OPTION_HELP_01));
			puts(Fetch_String(TXT_OPTION_HELP_02));
			puts(Fetch_String(TXT_OPTION_HELP_03));
			puts(Fetch_String(TXT_OPTION_HELP_04));
			puts(Fetch_String(TXT_OPTION_HELP_05));
			puts(Fetch_String(TXT_OPTION_HELP_06));
			return(false);
		}


		bool processed = true;
		int ob = Obfuscate(string);

#ifdef _DEBUG
		Debug_Playtest = true;
		Debug_Flag = true;
#endif

		switch (ob) {

#ifdef _DEBUG
			case PARM_PLAYTEST:
				Debug_Playtest = true;
				break;
#endif

			/*
			**	Special flag - is C&C being run from the install program?
			*/
			case PARM_INSTALL:
				Special.IsFromInstall = true;
// If uncommented, will disable the <ESC> key during the first movie run.
//				BreakoutAllowed = false;
				break;

			default:
				processed = false;
				break;
		}
		if (processed) continue;


#ifdef _DEBUG
		/*
		**	Scenario Editor Mode
		*/
		if (stricmp(string, "-CHECKMAP") == 0) {
			Debug_Check_Map = true;
			continue;
		}

#endif

		if (strnicmp(string, "-DATADIR=", strlen("-DATADIR=")) == 0) {
			Set_Data_Directory(&original[strlen("-DATADIR=")]);
			continue;
		}

		if (strnicmp(string, "-USERDIR=", strlen("-USERDIR=")) == 0) {
			Set_User_Directory(&original[strlen("-USERDIR=")]);
			continue;
		}

		if (strnicmp(string, "-LAUNCH=", strlen("-LAUNCH=")) == 0) {
			Launch::Request_File(&original[strlen("-LAUNCH=")]);
			continue;
		}

		if (strnicmp(string, "-CAPTUREMAP=", strlen("-CAPTUREMAP=")) == 0) {
			// Options with Note_Switch can't be used together with -LAUNCH=.
			Launch::Note_Switch("-CAPTUREMAP=");
			MapCapture::Request_Map(&original[strlen("-CAPTUREMAP=")]);
			continue;
		}

		if (strnicmp(string, "-CAPTUREOUT=", strlen("-CAPTUREOUT=")) == 0) {
			Launch::Note_Switch("-CAPTUREOUT=");
			MapCapture::Request_Output(&original[strlen("-CAPTUREOUT=")]);
			continue;
		}

		if (strnicmp(string, "-CAPTURE=", strlen("-CAPTURE=")) == 0) {
			Launch::Note_Switch("-CAPTURE=");
			MapCapture::Request_Description(&original[strlen("-CAPTURE=")]);
			continue;
		}

		if (stricmp(string, "-SPAWN") == 0) {
			Launch::Request_Spawn_File();
			continue;
		}

		if (memcmp(string, "-TIME=", 6) == 0) {
			Launch::Note_Switch("-TIME=");
			sscanf(&string[6], "%d", &TournamentTime);
		}

		if (strstr(string, "-MPDEBUG")) {
			Session.ShowInternetDebug = true;
		}

		/*
		**	Set the Net Stealth option
		*/
		if (strstr(string, "-STEALTH")) {
			Session.NetStealth = true;
			continue;
		}

		if (isdigit((unsigned char)string[1])) {
			sscanf(string, "-%dX%d", &Options.ScreenWidth, &Options.ScreenHeight);
			continue;
		}

		if (stricmp(string, "-WIN") == 0) {
			WindowedMode = true;
			continue;
		}

		if (stricmp(string, "-MULTIINSTANCE") == 0) {
			Debug_MultipleInstances = true;
			continue;
		}

		if (strnicmp(string, "-EXCEPTIONTEST=", strlen("-EXCEPTIONTEST=")) == 0) {
			Exception_Set_Test_Mode(string + strlen("-EXCEPTIONTEST="));
			continue;
		}

		if (strnicmp(string, "-DESYNCTEST=", strlen("-DESYNCTEST=")) == 0) {
			Session.ForceDesyncFrame = atoi(string + strlen("-DESYNCTEST="));
			continue;
		}

		// Release builds ignore this option, but it still can't be used together with -LAUNCH=.
		if (strstr(string, "-SEED")) {
			Launch::Note_Switch("-SEED");
		}
#ifdef _DEBUG
		/*
		**	Specify the random number seed (for debugging)
		*/
		if (strstr(string, "-SEED")) {
			unsigned short const seed = (unsigned short)(atoi(string + strlen("-SEED")));
			if (seed != 0) {
				CustomSeed = seed;
			}
			continue;
		}
#endif

		/*
		**	Special command line control parsing.
		*/
		if (strnicmp(string, "-X", strlen("-O")) == 0) {
			string += strlen("-X");
			while (*string) {
				char code = *string++;
				switch (toupper((unsigned char)code)) {

#ifdef _DEBUG

					/*
					**	Monochrome debug screen enable.
					*/
					case 'M':
						MonoClass::Enable();
						break;

					/*
					**	Inert weapons -- no units take damage.
					*/
					case 'I':
						Special.IsInert = true;
						Debug_Inert = true;
						break;

					/*
					**	Hussled recharge timer.
					*/
					case 'H':
						Special.IsSpeedBuild = true;
						Debug_SpeedBuild = true;
						break;

					/*
					**	Print lots of debug stuff about events & packets
					*/
					case 'P':
						Debug_Print_Events = true;
						break;
#endif

					// Debug_Init has already opened the console.
					case 'C':
						break;

					/*
					**	Quiet mode override control.
					*/
					case 'Q':
						Debug_Quiet = true;
						break;

					default:
#ifdef _DEBUG
						Debug_Enable_Console();
#endif
						puts(Fetch_String(TXT_INVALID));
						return(false);
				}

			}

			continue;
		}
	}
	return(Launch::Read_Request());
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


/***********************************************************************************************
 * Load_Title_Page -- Load the background art for the title page.                              *
 *                                                                                             *
 *    This routine will load the background art in a machine independent format. There is      *
 *    different art required for the hi-res and lo-res versions of the game.                   *
 *                                                                                             *
 * INPUT:   visible  -- Should the title page art be copied to the visible page by this        *
 *                      routine?                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   Be sure the mouse is hidden if the image is to be copied to the visible page.   *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/03/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
void Load_Title_Page(const char * name, bool visible)
{
	HiddenSurface->Fill(0);
	Load_Title_Screen(name, HiddenSurface, &CCPalette);
	if (visible)
		Update_Visible_Surface(HiddenSurface);
}


/***********************************************************************************************
 * Init_Color_Remaps -- Initialize the text remap tables.                                      *
 *                                                                                             *
 *    There are various color scheme remap tables that are dependant upon the color remap      *
 *    information embedded within the palette control file. This routine will fetch that       *
 *    data and build the text remap tables as indicated.                                       *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/03/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
static void Init_Color_Remaps(void)
{
	GadgetClass::Set_Color_Scheme(DEFAULT_GADGET_SCHEME);
}


/***********************************************************************************************
 * Init_Heaps -- Initialize the game heaps and buffers.                                        *
 *                                                                                             *
 *    This routine will allocate the game heaps and buffers. The rules file has already been   *
 *    processed by the time that this routine is called.                                       *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/03/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
static void Init_Heaps(void)
{
}


/***********************************************************************************************
 * Init_Expansion_Files -- Fetch any override expansion mixfiles.                              *
 *                                                                                             *
 *    This routine will search for and register/cache any override mixfiles found.             *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/03/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
static bool Init_Expansion_Files(void)
{
#ifdef _DEMO
	HANDLE handle;
	WIN32_FIND_DATA ff;
	MFCD * ptr;

	/*
	**	Before all else, cache any additional mixfiles.
	*/
	handle = FindFirstFile("ECACHE*.MIX", &ff);

	while (handle != INVALID_HANDLE_VALUE) {
		if ((ff.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM | FILE_ATTRIBUTE_TEMPORARY)) == 0) {

			ptr = new MFCD(ff.cFileName, &FastKey);

			ExpandMix.Add(ptr);
			ptr->Cache();
		}

		if (FindNextFile(handle, &ff) == false) {
			break;
		}
	}

	if (handle != INVALID_HANDLE_VALUE) {
		FindClose(handle);
	}

	handle = FindFirstFile("ELOCAL*.MIX", &ff);

	while (handle != INVALID_HANDLE_VALUE) {
		if ((ff.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM | FILE_ATTRIBUTE_TEMPORARY)) == 0) {

			ptr = new MFCD(ff.cFileName, &FastKey);

			ExpandMix.Add(ptr);
		}

		if (FindNextFile(handle, &ff) == false) {
			break;
		}
	}

	if (handle != INVALID_HANDLE_VALUE) {
		FindClose(handle);
	}
#endif
	return(true);
}


/***********************************************************************************************
 * Init_One_Time_Systems -- Initialize internal pointers to the bulk data.                     *
 *                                                                                             *
 *    This performs the one-time processing required after the bulk data has been cached but   *
 *    before the game actually starts. Typically, this routine extracts pointers to all the    *
 *    embedded data sub-files within the main game data mixfile. This routine must be called   *
 *    AFTER the bulk data has been cached.                                                     *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   Call this routine AFTER the bulk data has been cached.                          *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/03/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
static bool Init_One_Time_Systems(void)
{
	Call_Back();

	Map.One_Time();
	Logic.One_Time();
	Options.One_Time();
	Session.One_Time();
	ObjectTypeClass::One_Time();
	BuildingTypeClass::One_Time();
	BulletTypeClass::One_Time();
//	HouseTypeClass::One_Time();
	OverlayTypeClass::One_Time();
	SmudgeTypeClass::One_Time();
//	TerrainTypeClass::One_Time();
	UnitTypeClass::One_Time();
	InfantryTypeClass::One_Time();
	AnimTypeClass::One_Time();
	AircraftTypeClass::One_Time();
	HouseClass::One_Time();
	SpotLightClass::One_Time();
	IonBlastClass::One_Time();

	CCFileClass dropvxl("DPOD.VXL");
	DropPodVoxel.VoxLib = new VoxelLibrary(dropvxl);

	if (DropPodVoxel.VoxLib == NULL) {
		DebugString("Failed to create VoxLib!\n");
		return(false);
	}

	CCFileClass dropmot("DPOD.HVA");
	DropPodVoxel.MotLib = new MotionLibrary(dropmot);

	if (DropPodVoxel.MotLib == NULL) {
		DebugString("Failed to create MotLib!\n");
		return(false);
	}

	return(true);
}


/***********************************************************************************************
 * Init_Fonts -- Initialize all the game font pointers.                                        *
 *                                                                                             *
 *    This routine is used to fetch pointers to the game fonts. The mixfile containing these   *
 *    fonts must have been previously cached. This routine is a necessary prerequisite to      *
 *    displaying any dialogs or printing any text.                                             *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/03/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
static bool Init_Fonts(void)
{
	const void * ptr;

	ptr = MFCD::Retrieve("12METFNT.FNT");
	if (ptr == NULL) {
		return(false);
	}
	Metal12FontPtr = new WWFontClass(ptr);
	Metal12FontPtr->Set_XSpacing(1);

	ptr = MFCD::Retrieve("KIA6PT.FNT");
	if (ptr == NULL) {
		return(false);
	}
	MapFontPtr = new WWFontClass(ptr);
	MapFontPtr->Set_XSpacing(1);

	ptr = MFCD::Retrieve("6POINT.FNT");
	if (ptr == NULL) {
		return(false);
	}
	Font6Ptr = new WWFontClass(ptr, true);
	Font6Ptr->Set_XSpacing(1);

	ptr = MFCD::Retrieve("EDITFNT.FNT");
	if (ptr == NULL) {
		return(false);
	}
	EditorFont = new WWFontClass(ptr, true);
	EditorFont->Set_XSpacing(1);

	ptr = MFCD::Retrieve("8POINT.FNT");
	if (ptr == NULL) {
		return(false);
	}
	Font8Ptr = new WWFontClass(ptr, true);
	Font8Ptr->Set_XSpacing(1);

	ptr = MFCD::Retrieve("GRAD6FNT.FNT");
	if (ptr == NULL) {
		return(false);
	}
	GradFont6Ptr = new WWFontClass(ptr, true);
	GradFont6Ptr->Set_XSpacing(2);

	return(true);
}


static bool Add_Raw_Expansion_Mix(const char *name)
{
	if (RawFileClass(name).Is_Available()) {
		MFCD * expand = new MFCD(name, &FastKey);

		ExpandMix.Add(expand);
		DebugStringNoPrefix(" %s", name);
		return(true);
	}
	return(false);
}


static bool Add_CC_Expansion_Mix(const char *name)
{
	if (CCFileClass(name).Is_Available()) {
		MFCD * expand = new MFCD(name, &FastKey);

		ExpandMix.Add(expand);
		DebugStringNoPrefix(" %s", name);
		expand->Cache();
		return(true);
	}
	return(false);
}


static void Init_Expand_Mixfiles(void)
{
	int index;
	char name[64];
	MFCD * expand;

	for (index = 99; index >= 0; index--) {
		sprintf(name, "EXPAND%02d.MIX", index);
		// Only loose files. The ECACHE files can be inside another archive.
		if (CDFileClass(name).Is_Available()) {
			expand = new MFCD(name, &FastKey);

			ExpandMix.Add(expand);
			DebugStringNoPrefix(" %s", name);
		}
	}

	for (index = 99; index >= 0; index--) {
		sprintf(name, "ECACHE%02d.MIX", index);
		if (CCFileClass(name).Is_Available()) {
			expand = new MFCD(name, &FastKey);

			ExpandMix.Add(expand);
			DebugStringNoPrefix(" %s", name);
			expand->Cache();
		}
	}
}


static void Init_Patch_Mixfiles(void)
{
	MFCD * expand;

	if (CDFileClass("PATCH.MIX").Is_Available()) {
		expand = new MFCD("PATCH.MIX", &FastKey);

		ExpandMix.Add(expand);
		DebugStringNoPrefix(" %s", "PATCH.MIX");
	}


	if (CCFileClass("PCACHE.MIX").Is_Available()) {
		expand = new MFCD("PCACHE.MIX", &FastKey);

		ExpandMix.Add(expand);
		DebugStringNoPrefix(" %s", "PCACHE.MIX");
		expand->Cache();
	}

}


// The file has 6 bits per color, the palette 8.
static void Read_Palette(PaletteClass & palette, char const * name)
{
	void const * data = MFCD::Retrieve(name);

	if (data == NULL) {
		DebugString("%s not found; leaving that palette unchanged.\n", name);
		return;
	}

	memmove(&palette[0], data, sizeof(palette));

	for (int index = 0; index < PaletteClass::COLOR_COUNT; index++) {
		palette[index] = RGBClass(
				(unsigned char)(palette[index].Get_Red()<<2),
				(unsigned char)(palette[index].Get_Green()<<2),
				(unsigned char)(palette[index].Get_Blue()<<2));
	}
}


/***********************************************************************************************
 * Init_Bootstrap_Mixfiles -- Registers and caches any mixfiles needed for bootstrapping.      *
 *                                                                                             *
 *    This routine will register the initial mixfiles that are required to display error       *
 *    messages and get input from the player.                                                  *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   Be sure to call this routine before any dialogs would be displayed to the       *
 *             player.                                                                         *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/03/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
static bool Init_Bootstrap_Mixfiles(void)
{
	//int index;
	//char name[64];
	//MFCD * expand;

	Init_Patch_Mixfiles();
	Init_Expand_Mixfiles();


#ifndef _DEMO
	Detect_Addons();

	GameMix = new MFCD("TIBSUN.MIX", &FastKey);
#endif

	/*
	**	Bootstrap enough of the system so that the error dialog box can successfully
	**	be displayed.
	*/
	DebugStringNoPrefix(" CACHE.MIX");

	CacheMix = new MFCD("CACHE.MIX", &FastKey);

	if (MFCD::Cache("CACHE.MIX") == false) {
		return(false);
	}

	DebugStringNoPrefix(" CACHE.MIX");

	LocalMix = new MFCD("LOCAL.MIX", &FastKey);

	DebugStringNoPrefix(" LOCAL.MIX");

	return(true);
}


/***********************************************************************************************
 * Init_Secondary_Mixfiles -- Register and cache secondary mixfiles.                           *
 *                                                                                             *
 *    This routine is used to register the mixfiles that are needed for main menu processing.  *
 *    Call this routine before the main menu is display and processed.                         *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/03/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
static bool Init_Secondary_Mixfiles(void)
{
	/*
	**	Inform the file system of the various MIX files.
	*/
	if (CCFileClass("CONQUER.MIX").Is_Available()) {
		ConquerMix = new MFCD("CONQUER.MIX", &FastKey);
	}

	DebugStringNoPrefix(" CONQUER.MIX");

	if (ConquerMix == NULL) {
		return(false);
	}

	MFCD * mix;

	{
		std::vector<std::string> const maps = Search_Files("MAPS*.MIX");

		for (unsigned int index = 0; index < maps.size(); index++) {
			char const * found = maps[index].c_str();
			DebugStringNoPrefix(" %s", found);

			if (index == 0) {
				MapsMix = new MFCD(found, &FastKey);
				continue;
			}

			mix = new MFCD(found, &FastKey);

			MapsMixLocal.Add(mix);
		}
	}

#ifndef _DEMO

	if (CCFileClass("MULTI.MIX").Is_Available()) {
		MultiMix = new MFCD("MULTI.MIX", &FastKey);

		DebugStringNoPrefix(" MULTI.MIX");
	}

#endif

	if (Addon_Installed(ADDON_FIRESTORM) == true) {
		if (CCFileClass("SOUNDS01.MIX").Is_Available()) {
			Sounds01Mix = new MFCD("SOUNDS01.MIX", &FastKey);
		}

		DebugStringNoPrefix(" SOUNDS01.MIX");

		if (Sounds01Mix == NULL) {
			return(false);
		}
	}

	if (CCFileClass("SOUNDS.MIX").Is_Available()) {
		SoundsMix = new MFCD("SOUNDS.MIX", &FastKey);
	}

	DebugStringNoPrefix(" SOUNDS.MIX");

	if (SoundsMix == NULL) {
		return(false);
	}

	/*
	**	Register the score mixfile.
	*/
	if (CCFileClass("SCORES.MIX").Is_Available()) {
		ScoresMix = new MFCD("SCORES.MIX", &FastKey);
	}

	DebugStringNoPrefix(" SCORES.MIX");

	if (CCFileClass("SCORES01.MIX").Is_Available()) {
		Scores01Mix = new MFCD("SCORES01.MIX", &FastKey);
	}

	DebugStringNoPrefix(" SCORES01.MIX");

	ScoresPresent = true;
	Theme.Scan();

	{
		std::vector<std::string> const movies = Search_Files("MOVIES*.MIX");

		for (unsigned int index = 0; index < movies.size(); index++) {
			char const * found = movies[index].c_str();
			DebugStringNoPrefix(" %s", found);

			if (index == 0) {
				MoviesMix = new MFCD(found, &FastKey);
				continue;
			}

			mix = new MFCD(found, &FastKey);

			MoviesMixLocal.Add(mix);
		}
	}

	return(true);
}


/***********************************************************************************************
 * Bootstrap -- Perform the initial bootstrap procedure.                                       *
 *                                                                                             *
 *    This routine will load and initialize the game engine such that a dialog box could be    *
 *    displayed. Because this is very critical, call this routine before any other game        *
 *    initialization code.                                                                     *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/03/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
static bool Bootstrap(void)
{
	/*
	**	Process the message loop until we are in focus. We need to be in focus to read pixels from
	**	the screen.
	*/
	do {
		Keyboard->Check();
	} while (!GameInFocus);

	/*
	**	Perform any special debug-only processing. This includes preparing the
	**	monochrome screen.
	*/
	Mono_Clear_Screen();

	/*
	**	Register and make resident all local mixfiles with particular emphasis
	**	on the mixfiles that are necessary to display and error messages and
	**	process further initialization.
	*/

	if (!Init_Bootstrap_Mixfiles()) {
		DebugString("Failed to initialize bootstrap mixfiles!\n");
		return(false);
	}

	/*
	**	Initialize the resident font pointers.
	*/
	if (!Init_Fonts()) {
		DebugString("Failed to initialize fonts!\n");
		return(false);
	}

	/*
	**	Setup the keyboard processor in preparation for the game.
	*/
	Keyboard->Clear();

	/*
	**	Fetch the language text from the hard drive first. If it cannot be
	**	found on the hard drive, then look for it in the mixfile.
	*/
//	SystemStrings = (char const *)MFCD::Retrieve("CONQUER.ENG");
//	DebugStrings = (char const *)MFCD::Retrieve("DEBUG.ENG");

	// Load the palettes.
	Read_Palette(SchemePalette, DeploymentConfig.SchemePaletteFile.c_str());

	/*
	**	Default palette initialization.
	*/
	Read_Palette(GamePalette, DeploymentConfig.GamePaletteFile.c_str());

	OriginalPalette = GamePalette;
	CCPalette = GamePalette;
	WhitePalette[0] = BlackPalette[0];

	Read_Palette(WaypointPalette, "WAYPOINT.PAL");

	// Set up the voxels.
	CCFileClass vplfile("voxels.vpl");
	int vplres = VoxelDrawSystem::Load_VPL_File(vplfile);
	assert(vplres == 0);

	for (int i = 0; i < ARRAY_SIZE(VoxelRGBColors); i++) {
		VoxelPalette[i] = RGBClass(VoxelRGBColors[i].Red, VoxelRGBColors[i].Green, VoxelRGBColors[i].Blue);
	}

	UseVoxelCache = true;
	Set_Voxel_Camera_Angle(DefaultCameraAngle);
	Set_Voxel_Light_Angle(DefaultLightAngle);
	VoxelDrawSystem::Enable_Lighting();
	VoxelDrawSystem::Disable_ZBuffer();

	Init_Voxel_Matrices();

	// Create the drawers.
	TerrainDrawer = new ConvertClass(GamePalette, GamePalette, *VisibleSurface, NUM_INTENSITY_LEVELS);

	PaletteClass pal = BlackPalette;

	Read_Palette(pal, "ANIM.PAL");
	AnimDrawer = new ConvertClass(pal, GamePalette, *VisibleSurface, NUM_INTENSITY_LEVELS);

	Read_Palette(pal, "PALETTE.PAL");
	NormalDrawer = new ConvertClass(pal, GamePalette, *VisibleSurface, NUM_INTENSITY_LEVELS);

	Read_Palette(pal, DeploymentConfig.SchemePaletteFile.c_str());
	VoxelDrawer = new ConvertClass(pal, GamePalette, *VisibleSurface, NUM_INTENSITY_LEVELS);

	Read_Palette(pal, "CAMEO.PAL");
	CameoDrawer = new ConvertClass(pal, GamePalette, *VisibleSurface, NUM_INTENSITY_LEVELS);

	Read_Palette(pal, "MOUSEPAL.PAL");
	MouseDrawer = new ConvertClass(pal, GamePalette, *VisibleSurface);

	TiberiumDrawer = VoxelDrawer;

	/*
	**	Initialize expansion files (if present). Expansion files must be located
	**	in the current directory.
	*/
	Init_Expansion_Files();

	return(true);
}


/***********************************************************************************************
 * Init_Mouse -- Initialize the mouse system.                                                  *
 *                                                                                             *
 *    This routine will ensure that a valid mouse driver is present and a working mouse        *
 *    pointer can be displayed. The mouse is hidden when this routine exits.                   *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/03/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
void Init_Mouse(void)
{
	/*
	**	Since there is no mouse shape currently available we need
	**	to set one of our own.
	*/
	//ShowCursor(false);

	ShapeSet const * temp_mouse_shapes = (ShapeSet const *)MFCD::Retrieve("MOUSE.SHP");

	if (temp_mouse_shapes) {
		Hide_Mouse();
		Point2D pt = Point2D(0, 0);
		Set_Mouse_Cursor(pt, temp_mouse_shapes, 0);

		while (Get_Mouse_State() < 0) Show_Mouse();

		Hide_Mouse();
		Show_Mouse();
	}

	Map.Set_Default_Mouse(MOUSE_NORMAL, false);
	//Show_Mouse();
	while (Get_Mouse_State() < 0) Show_Mouse();
	Call_Back();
	Hide_Mouse();
}


/***********************************************************************************************
 * Init_Bulk_Data -- Initialize the time-consuming mixfile caching.                            *
 *                                                                                             *
 *    This routine is called to handle the time consuming process of game initialization.      *
 *    The title page will be displayed when this routine is called.                            *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   This routine will take a very long time.                                        *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   06/03/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
static bool Init_Bulk_Data(void)
{
	/*
	**	Cache the main game data. This operation can take a very long time.
	*/
	if (ConquerMix == NULL || !ConquerMix->Cache()) {
		return(false);
	}

	if (AudioEngine.Is_Available() && !Debug_Quiet) {
		if (SoundsMix != NULL && !SoundsMix->Cache()) {
			return(false);
		}
		if (Sounds01Mix != NULL && !Sounds01Mix->Cache()) {
			return(false);
		}
	}

	Call_Back();

	/*
	**	Fetch the tutorial message data.
	*/
	INIClass ini;
	CCFileClass file(DeploymentConfig.TutorialFile.c_str());
	ini.Load(file);
	TutorialText.Read_Base(ini);

	/*
	**	Perform one-time game system initializations.
	*/
	return(Init_One_Time_Systems());
}


/***********************************************************************************************
 * Init_Keys -- Initialize the cryptographic keys.                                             *
 *                                                                                             *
 *    This routine will initialize the fast cryptographic key. It will also initialize the     *
 *    slow one if this is a scenario editor version of the game.                               *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   07/08/1996 JLB : Created.                                                                 *
 *=============================================================================================*/
static void Init_Keys(void)
{
	DebugString("Init_Keys - declarations\n");
	RAMFileClass file((void *)Keys, strlen((char *)Keys));
	INIClass ini;
	DebugString("Init_Keys - Load\n");
	ini.Load(file);

	DebugString("Init_Keys - Init fast key\n");
	FastKey = ini.Get_PKey(true);
#ifdef _DEBUG
	DebugString("Init_Keys - Init slow key\n");
	SlowKey = ini.Get_PKey(false);
#endif
}


void Cheat_Version_Suffix(char * string)
{
	for (int c = 0; c < ARRAY_SIZE(CheatEntries); c++) {
		if (*CheatEntries[c].State == true && CheatEntries[c].VersionSuffix != NULL) {
			strcat(string, CheatEntries[c].VersionSuffix);
		}
	}
}


static void Cheat_Disable(void)
{
	for (int c = 0; c < ARRAY_SIZE(CheatEntries); c++) {
		if (!CheatEntries[c].IsAllowedInMP) {
			*CheatEntries[c].State = false;
		}
	}
}


bool Cheat_Key_Process(char chr)
{
	static char _buffer[32] = "";

	if (!isalnum((unsigned char)chr) || chr == '~') {
		memset(_buffer, 0, sizeof(_buffer));
		return(false);
	}

	char tmp[2];
	tmp[0] = chr;
	tmp[1] = 0;
	DebugStringNoPrefix("%s", tmp);

	int len = strlen(_buffer);

	if (len >= ARRAY_SIZE(_buffer)-1) {
		len = 0;
		_buffer[0] = 0;
	}

	_buffer[len] = toupper((unsigned char)chr);

	for (int c = 0; c < ARRAY_SIZE(CheatEntries); c++) {
		if (strstr(_buffer, CheatEntries[c].CheatString) != NULL) {
			*CheatEntries[c].State = !(*CheatEntries[c].State);
			memset(_buffer, 0, sizeof(_buffer));
			return(true);
		}
	}

	return(false);
}


void Version_Dialog(void)
{
	UI_Version_Dialog();
}


static int MainMenuKeyResult = SEL_NONE;


static bool Main_Menu_Keys(void)
{
	if (!Keyboard->Check()) {
		return(false);
	}

	KeyNumType input = Keyboard->Get();
	switch ((unsigned int)input) {
		case (KN_V | KN_CTRL_BIT):
			Version_Dialog();
			break;

		case VK_C | KN_CTRL_BIT | KN_ALT_BIT:
			MainMenuKeyResult = SEL_VIEW_CREDITS;
			return(true);

		default:
			if ((input & KN_RLSE_BIT) == 0 && Cheat_Key_Process((char)input) == true) {
				Sound_Effect(Rule->OptionsChanged);
				Title_Screen_Restore(true);
			}
			break;
	}

	return(false);
}


/***************************************************************************
 * Main_Menu -- Menu processing                                            *
 *                                                                         *
 * INPUT:                                                                  *
 *      none.                                                              *
 *                                                                         *
 * OUTPUT:                                                                 *
 *      index of item selected                                             *
 *                                                                         *
 * WARNINGS:                                                               *
 *      none.                                                              *
 *                                                                         *
 * HISTORY:                                                                *
 *   05/17/1995 BRR : Created.                                             *
 *=========================================================================*/
int Main_Menu(void)
{
	int retval = SEL_NONE;

	MainMenuKeyResult = SEL_NONE;

	UIMenuState menu;
	menu.Kind = UI_MENU_MAIN;
	menu.Items.push_back(UIMenuItemType{"New Campaign", SEL_CAMPAIGN_GAME, true});
	menu.Items.push_back(UIMenuItemType{"Load Mission", SEL_LOAD_GAME, LoadOptionsClass().Files_Present()});
	menu.Items.push_back(UIMenuItemType{"Multiplayer Game", SEL_MULTIPLAYER_GAME, true});
	menu.Items.push_back(UIMenuItemType{"Intro / Sneak Peek", SEL_INTRO, true});
	menu.Items.push_back(UIMenuItemType{"Options", SEL_OPTIONS, true});
	menu.Items.push_back(UIMenuItemType{"Exit Game", SEL_EXIT, true});
	UI_Menu_Place(menu);

	char * background = Get_New_Menu()->Background;
	Load_Title_Screen(background, HiddenSurface, &CCPalette);
	Draw_Version_Text(HiddenSurface);
	Update_Visible_Surface();

	retval = UI_Menu_Dialog(menu, SEL_NONE, Main_Menu_Keys);
	if (retval == SEL_NONE) {
		retval = (MainMenuKeyResult != SEL_NONE) ? MainMenuKeyResult : SEL_EXIT;
	}

	SYSTEMTIME stamp;
	GetSystemTime(&stamp);
	CryptRandom.Seed_Byte(stamp.wMilliseconds);

	Main_Window_Take_Focus();
	return(retval);
}


void Title_Screen_Restore(bool force)
{
	if (force == true) {
		HiddenSurface->Fill(0);
		char *menu = Get_New_Menu()->Background;
		Load_Title_Screen(menu, HiddenSurface, &CCPalette);
		Draw_Version_Text(HiddenSurface);
		Update_Visible_Surface(HiddenSurface);
	}
}


void Draw_Version_Text(Surface * surface)
{
	char version[128];
	Rect rect;

	if (Fetch_Scheme_By_Name("Green") == NULL) {
		return;
	}

	version[0] = '\0';
	strcpy(version, Version_Name());

	Cheat_Version_Suffix(version);

	rect = surface->Get_Rect();

	Fancy_Text_Print(
		"V%s",
		*surface,
		rect,
		Point2D(rect.X + rect.Width - 2, rect.Y + rect.Height - 20),
		Fetch_Scheme_By_Name("Green"),
		TBLACK,
		(TextPrintType)(TPF_EFNT|TPF_NOSHADOW|TPF_RIGHT),
		version
	);

	Fancy_Text_Print(
		Fetch_String(TXT_COPYRIGHT),
		*surface,
		rect,
		Point2D(rect.X + rect.Width - 2, rect.Y + rect.Height - 10),
		Fetch_Scheme_By_Name("Green"),
		TBLACK,
		(TextPrintType)(TPF_EFNT|TPF_NOSHADOW|TPF_RIGHT)
	);
}


// Each command has its own copy of its names, so that several can be used at the same time.
static char const * Team_Command_String(std::string & cache, char const * format, int team)
{
	if (cache.empty()) {
		char buffer[128];
		snprintf(buffer, sizeof(buffer), format, team);
		cache = buffer;
	}
	return(cache.c_str());
}


static void Select_Team_Members(int team)
{
	for (int i = 0; i < Technos.Count(); i++) {
		TechnoClass * obj = Technos[i];
		if (obj && !obj->IsInLimbo && ControlGroups.Group_Of(obj) == team - 1 && obj->House->Is_Player_Commanded()) {
			if (!obj->IsSelected) {
				obj->Select();
				AllowVoice = false;
			}
		}
	}
}


static void Assign_Selection_To_Team(int team)
{
	for (int i = 0; i < Technos.Count(); i++) {
		TechnoClass * obj = Technos[i];
		if (obj && !obj->IsInLimbo && obj->House->Is_Player_Commanded()) {
			if (ControlGroups.Group_Of(obj) == team - 1) {
				ControlGroups.Remove(obj);
			}
			if (obj->IsSelected) {
				ControlGroups.Assign(obj, team - 1);
			}
		}
	}
}


class CreateTeamCommandClass : public CommandClass
{
	public:
		CreateTeamCommandClass(int team) : Team(team) {}

		virtual char const * Get_Unique_Name(void) const override {
			return(Team_Command_String(UniqueName, "TeamCreate_%d", Team));
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Team_Command_String(DisplayName, Fetch_String(TXT_CREATE_TEAM), Team));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_TEAM)));
		}
		virtual char const * Get_Description(void) const override {
			return(Team_Command_String(Description, Fetch_String(TXT_CREATE_TEAM_DESC), Team));
		}

		virtual void Execute(void) const override {
			Assign_Selection_To_Team(Team);
		}

	private:
		int Team;

		mutable std::string UniqueName;
		mutable std::string DisplayName;
		mutable std::string Description;
};


class SelectTeamCommandClass : public CommandClass
{
	public:
		SelectTeamCommandClass(int team) : Team(team) {}

		virtual char const * Get_Unique_Name(void) const override {
			return(Team_Command_String(UniqueName, "TeamSelect_%d", Team));
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Team_Command_String(DisplayName, Fetch_String(TXT_SELECT_TEAM), Team));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_TEAM)));
		}
		virtual char const * Get_Description(void) const override {
			return(Team_Command_String(Description, Fetch_String(TXT_SELECT_TEAM_DESC), Team));
		}

		virtual void Execute(void) const override {
			Map.Power_Mode_Control(0);
			Map.Waypoint_Mode_Control(0);
			Map.Repair_Mode_Control(0);
			Map.Sell_Mode_Control(0);

			bool already = CurrentObject.Count() > 0 && CurrentObject[0]->Is_Foot() && ControlGroups.Group_Of((FootClass *)CurrentObject[0]) == (Team - 1);
			if (CurrentObject.Count() > 0 && !already) {
				Unselect_All();
			}
			Select_Team_Members(Team);
			AllowVoice = false;
			TechnoClass::Reset_Action_Line_Timer();

			// Pressing the key twice in half a second moves the view to the team if it isn't on the
			// screen.
			int now = TickCount;
			bool repeat = already && LastTeam == Team && LastTick >= 0 && now - LastTick < TIMER_SECOND / 2;
			LastTeam = Team;
			LastTick = now;
			if (repeat && CurrentObject.Count() > 0) {
				Point2D pixel;
				if (!TacticalMap->Coord_To_Pixel(CurrentObject[0]->Center_Coord(), pixel)) {
					Map.Center_Map();
					Map.Flag_To_Redraw(GS_REDRAW_TACTICAL);
				}
			}
		}

	private:
		int Team;

		mutable std::string UniqueName;
		mutable std::string DisplayName;
		mutable std::string Description;

		inline static int LastTeam = -1;
		inline static int LastTick = -1;
};


class AddTeamCommandClass : public CommandClass
{
	public:
		AddTeamCommandClass(int team) : Team(team) {}

		virtual char const * Get_Unique_Name(void) const override {
			return(Team_Command_String(UniqueName, "TeamAddSelect_%d", Team));
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Team_Command_String(DisplayName, Fetch_String(TXT_ADD_SELECT_TEAM), Team));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_TEAM)));
		}
		virtual char const * Get_Description(void) const override {
			return(Team_Command_String(Description, Fetch_String(TXT_ADD_SELECT_TEAM_DESC), Team));
		}

		virtual void Execute(void) const override {
			Map.Power_Mode_Control(0);
			Map.Waypoint_Mode_Control(0);
			Map.Repair_Mode_Control(0);
			Map.Sell_Mode_Control(0);

			Select_Team_Members(Team);
		}

	private:
		int Team;

		mutable std::string UniqueName;
		mutable std::string DisplayName;
		mutable std::string Description;
};


class AddToTeamCommandClass : public CommandClass
{
	public:
		AddToTeamCommandClass(int team) : Team(team) {}

		virtual char const * Get_Unique_Name(void) const override {
			return(Team_Command_String(UniqueName, "TeamAddTo_%d", Team));
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Team_Command_String(DisplayName, Fetch_String(TXT_ADD_TO_TEAM), Team));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_TEAM)));
		}
		virtual char const * Get_Description(void) const override {
			return(Team_Command_String(Description, Fetch_String(TXT_ADD_TO_TEAM_DESC), Team));
		}

		virtual void Execute(void) const override {
			Map.Power_Mode_Control(0);
			Map.Waypoint_Mode_Control(0);
			Map.Repair_Mode_Control(0);
			Map.Sell_Mode_Control(0);

			// Select the old members too, or they would be removed from the team.
			Select_Team_Members(Team);
			Assign_Selection_To_Team(Team);
		}

	private:
		int Team;

		mutable std::string UniqueName;
		mutable std::string DisplayName;
		mutable std::string Description;
};


class CenterTeamCommandClass : public CommandClass
{
	public:
		CenterTeamCommandClass(int team) : Team(team) {}

		virtual char const * Get_Unique_Name(void) const override {
			return(Team_Command_String(UniqueName, "TeamCenter_%d", Team));
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Team_Command_String(DisplayName, Fetch_String(TXT_CENTER_TEAM), Team));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_TEAM)));
		}
		virtual char const * Get_Description(void) const override {
			return(Team_Command_String(Description, Fetch_String(TXT_CENTER_TEAM_DESC), Team));
		}

		virtual void Execute(void) const override {
			Map.Power_Mode_Control(0);
			Map.Waypoint_Mode_Control(0);
			Map.Repair_Mode_Control(0);
			Map.Sell_Mode_Control(0);

			if (CurrentObject.Count() && (!CurrentObject[0]->Is_Foot() || ControlGroups.Group_Of((TechnoClass *)CurrentObject[0]) != Team - 1)) {
				Unselect_All();
			}

			Select_Team_Members(Team);

			Map.Center_Map();
			Map.Flag_To_Redraw(GS_REDRAW_TACTICAL);
			AllowVoice = true;
		}

	private:
		int Team;

		mutable std::string UniqueName;
		mutable std::string DisplayName;
		mutable std::string Description;
};


class PrevObjectCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("PreviousObject");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_PREV_OBJECT));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_SELECTION)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_PREV_OBJECT_DESC));
		}

		virtual void Execute(void) const override {
			Map.Power_Mode_Control(0);
			Map.Waypoint_Mode_Control(0);
			Map.Repair_Mode_Control(0);
			Map.Sell_Mode_Control(0);

			ObjectClass * obj = Map.Prev_Object(CurrentObject.Count() ? CurrentObject[0] : NULL);

			if (obj != NULL) {
				Unselect_All();
				obj->Select();
				Map.Center_Map();
				Map.Flag_To_Redraw(GS_REDRAW_TACTICAL);
			}
		}
};


class StopCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("StopObject");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_STOP_OBJECT));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_CONTROL)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_STOP_OBJECT_DESC));
		}

		virtual void Execute(void) const override {
			if (CurrentObject.Count() > 0) {
				for (int index = 0; index < CurrentObject.Count(); index++) {
					ObjectClass const * tech = CurrentObject[index];

					if (tech != NULL && (tech->Can_Player_Move() || tech->Can_Player_Fire())) {
						OutList.push_back(EventClass(PlayerPtr->HeapID, EventClass::IDLE, TargetClass(tech)));
					}
				}
				Sound_Effect(Rule->StopSound);
			}
		}
};


class DeployCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("DeployObject");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_DEPLOY_OBJECT));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_CONTROL)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_DEPLOY_OBJECT_DESC));
		}

		virtual void Execute(void) const override {
			if (CurrentObject.Count() > 0) {
				bool done = false;
				AllowVoice = true;
				for (int index = 0; index < CurrentObject.Count(); index++) {
					ObjectClass * obj = CurrentObject[index];
					if (obj != NULL && (obj->Can_Player_Move() || obj->Can_Player_Fire())) {
						TechnoClass * tech = dynamic_cast<TechnoClass *>(obj);
						if (tech == NULL || (tech->Can_Attack_Now() && tech->Can_Deploy_Now())) {
							OutList.push_back(EventClass(PlayerPtr->HeapID, EventClass::DEPLOY, TargetClass(obj)));
							done = true;
							AllowVoice = false;
						}
					}
				}
				AllowVoice = true;
				if (done == true) {
					Sound_Effect(Rule->DeploySound);
				}
			}
		}
};


class GuardCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("GuardObject");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_GUARD));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_CONTROL)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_GUARD_DESC));
		}

		virtual void Execute(void) const override {
			if (CurrentObject.Count() > 0) {
				AllowVoice = true;
				for (int index = 0; index < CurrentObject.Count(); index++) {
					TechnoClass * tech = dynamic_cast<TechnoClass *>(CurrentObject[index]);
					if (tech == NULL || !tech->Can_Player_Move()) {
						continue;
					}

					UnitClass * unit = (tech->RTTI == RTTI_UNIT) ? static_cast<UnitClass *>(tech) : NULL;
					if (unit != NULL && (unit->Class->IsToHarvest || unit->Class->IsToVeinHarvest)) {
						if (unit->Get_Mission() != MISSION_UNLOAD && !unit->IsDumping) {
							unit->Player_Assign_Mission(MISSION_HARVEST);
							AllowVoice = false;
						}
						continue;
					}

					if (tech->Can_Player_Fire()) {
						tech->Player_Assign_Mission(MISSION_GUARD_AREA);
						AllowVoice = false;
					}
				}
				Sound_Effect(Rule->GuardSound);
				AllowVoice = true;
			}
		}
};


class ScatterCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("ScatterObject");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_SCATTER));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_CONTROL)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_SCATTER_DESC));
		}

		virtual void Execute(void) const override {
			if (CurrentObject.Count() > 0) {
				for (int index = 0; index < CurrentObject.Count(); index++) {
					ObjectClass const * tech = CurrentObject[index];

					if (tech != NULL && tech->Can_Player_Move()) {
						OutList.push_back(EventClass(PlayerPtr->HeapID, EventClass::SCATTER, TargetClass(tech)));
					}
				}
				Sound_Effect(Rule->ScatterSound);
			}
		}
};


class CenterViewCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("CenterView");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_CENTER_VIEW));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_SELECTION)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_CENTER_VIEW_DESC));
		}

		virtual void Execute(void) const override {
			if (CurrentObject.Count() > 0) {
				Map.Center_Map();
				Map.Flag_To_Redraw(GS_REDRAW_TACTICAL);
			}
		}
};


class CenterBaseCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("CenterBase");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_CENTER_BASE));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_SELECTION)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_CENTER_BASE_DESC));
		}

		virtual void Execute(void) const override {

			Coord conyard_coord = COORD_NONE;
			Coord any_building_coord = COORD_NONE;
			int index = 0;
			bool none = true;

			if (PlayerPtr->CurBuildings) {
				for (index = 0; index < Buildings.Count(); index++) {
					none = false;
					BuildingClass * building = Buildings[index];

					if (building != NULL && !building->IsInLimbo && building->House->Is_Player_Control()) {
						if (Rule->BuildConst.Is_In_List(building->Class)) {
							conyard_coord = building->Center_Coord();
							if (building->IsLeader) {
								break;
							}
						} else if (any_building_coord == COORD_NONE) {
							any_building_coord = building->Center_Coord();
						}
					}
				}
			}

			if (!none) {
				if (any_building_coord == COORD_NONE && conyard_coord == COORD_NONE) {
					none = true;
				}
			}

			if (none) {
				if (PlayerPtr->CurUnits) {
					for (index = 0; index < Units.Count(); index++) {
						UnitClass * unit = Units[index];
						if (unit != NULL && !unit->IsInLimbo && unit->House->Is_Player_Control() && Rule->BaseUnit.Is_In_List(unit->Class)) {
							conyard_coord = unit->Center_Coord();
							break;
						}
					}
				}
			}

			if (conyard_coord != COORD_NONE) {
				TacticalMap->Set_Tactical_Position(conyard_coord);
			} else if (any_building_coord != COORD_NONE) {
				TacticalMap->Set_Tactical_Position(any_building_coord);
			}

			if (Map.PendingObject) {
				Map.Set_Cursor_Pos();
			}

			Map.Break_Follow_Mode();
			Map.Flag_To_Redraw(GS_REDRAW_TACTICAL);
		}
};


/// <summary>
/// Offers an alliance to the house or ends it. True only means that the request was sent.
/// </summary>
bool Request_Alliance_Toggle(HouseClass const * house)
{
	if (PlayerPtr == NULL || house == NULL || !PlayerPtr->Can_Change_Alliance(house)) {
		return(false);
	}
	OutList.push_back(EventClass(PlayerPtr->HeapID, EventClass::ALLY, house->HeapID));
	return(true);
}


/// <summary>
/// Lets the house control the units of the player, or stops it. True only means that the request
/// was sent.
/// </summary>
bool Request_Control_Grant_Toggle(HouseClass const * house)
{
	if (PlayerPtr == NULL || house == NULL || !PlayerPtr->Can_Grant_Control(house)) {
		return(false);
	}
	OutList.push_back(EventClass(PlayerPtr->HeapID, EventClass::GRANT_CONTROL, house->HeapID));
	return(true);
}


class AllianceCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("ToggleAlliance");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_ALLIANCE));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_CONTROL)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_ALLIANCE_DESC));
		}

		virtual void Execute(void) const override {
			if (CurrentObject.Count()) {
				Request_Alliance_Toggle(CurrentObject[0]->Owner_HouseClass());
			}
		}
};


class GrantControlCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("GrantControl");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_GRANT_CONTROL));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_CONTROL)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_GRANT_CONTROL_DESC));
		}

		virtual void Execute(void) const override {
			if (CurrentObject.Count()) {
				Request_Control_Grant_Toggle(CurrentObject[0]->Owner_HouseClass());
			}
		}
};


class SelectViewCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("SelectView");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_SELECT_VIEW));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_SELECTION)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_SELECT_VIEW_DESC));
		}

		virtual void Execute(void) const override {
			TacticalMap->Select_These(TacticalRect);
//			TacticalMap->Select_These(TacticalMap->Pixel_To_Coord(TacticalRect.Top_Left()), TacticalMap->Pixel_To_Coord(TacticalRect.Bottom_Right()));
		}
};


class ToggleRepairCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("ToggleRepair");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_REPAIR_MODE));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_REPAIR_MODE_DESC));
		}

		virtual void Execute(void) const override {
			Map.Repair_Mode_Control(-1);
		}
};


class ToggleSellCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("ToggleSell");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_SELL_MODE));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_SELL_MODE_DESC));
		}

		virtual void Execute(void) const override {
			Map.Sell_Mode_Control(-1);
		}
};


class TogglePowerCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("TogglePower");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_POWER_MODE));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_POWER_MODE_DESC));
		}

		virtual void Execute(void) const override {
			Map.Power_Mode_Control(-1);
		}
};


class CenterREventCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("CenterOnRadarEvent");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_RADAR_EVENT));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_RADAR_EVENT_DESC));
		}

		virtual void Execute(void) const override {
			Cell cell = LastRadarEventCell;

			if (cell != Cell(0,0)) {
				Coord coord = cell;
				int h = (Map[coord].Height * CELL_LEPTON);
				coord -= Coord(h / 2, h / 2);
				TacticalMap->Set_Tactical_Position(coord);

				if (Map.PendingObject != NULL) {
					Map.Set_Cursor_Pos();
				}
			}
		}
};


class DiplomacyCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("Diplomacy");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_DIPLOMACY));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_DIPLOMACY_DESC));
		}

		virtual void Execute(void) const override {
			UI_Diplomacy_Toggle();
		}
};


class SidebarUpCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("SidebarUp");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_SIDEBAR_UP));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_SIDEBAR_UP_DESC));
		}

		virtual void Execute(void) const override {
			Map.SidebarClass::Scroll(true, -1);
		}
};


class LSidebarUpCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("LeftSidebarUp");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_LSIDEBAR_UP));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_LSIDEBAR_UP_DESC));
		}

		virtual void Execute(void) const override {
			Map.SidebarClass::Scroll(true, 0);
		}
};


class RSidebarUpCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("RightSidebarUp");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_RSIDEBAR_UP));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_RSIDEBAR_UP_DESC));
		}

		virtual void Execute(void) const override {
			Map.SidebarClass::Scroll(true, 1);
		}
};


class SidebarPageUpCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("SidebarPageUp");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_SIDEBAR_PGUP));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_SIDEBAR_PGUP_DESC));
		}

		virtual void Execute(void) const override {
			Map.SidebarClass::Page(true, -1);
		}
};


class LSidebarPageUpCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("LeftSidebarPageUp");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_LSIDEBAR_PGUP));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_LSIDEBAR_PGUP_DESC));
		}

		virtual void Execute(void) const override {
			Map.SidebarClass::Page(true, 0);
		}
};


class RSidebarPageUpCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("RightSidebarPageUp");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_RSIDEBAR_PGUP));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_RSIDEBAR_PGUP_DESC));
		}

		virtual void Execute(void) const override {
			Map.SidebarClass::Page(true, 1);
		}
};


class SidebarDownCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("SidebarDown");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_SIDEBAR_DOWN));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_SIDEBAR_DOWN_DESC));
		}

		virtual void Execute(void) const override {
			Map.SidebarClass::Scroll(false, -1);
		}
};


class LSidebarDownCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("LeftSidebarDown");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_LSIDEBAR_DOWN));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_LSIDEBAR_DOWN_DESC));
		}

		virtual void Execute(void) const override {
			Map.SidebarClass::Scroll(false, 0);
		}
};


class RSidebarDownCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("RightSidebarDown");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_RSIDEBAR_DOWN));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_RSIDEBAR_DOWN_DESC));
		}

		virtual void Execute(void) const override {
			Map.SidebarClass::Scroll(false, 1);
		}
};


class SidebarPageDownCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("SidebarPageDown");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_SIDEBAR_PGDN));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_SIDEBAR_PGDN_DESC));
		}

		virtual void Execute(void) const override {
			Map.SidebarClass::Page(false, -1);
		}
};


class LSidebarPageDownCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("LeftSidebarPageDown");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_LSIDEBAR_PGDN));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_LSIDEBAR_PGDN_DESC));
		}

		virtual void Execute(void) const override {
			Map.SidebarClass::Page(false, 0);
		}
};


class RSidebarPageDownCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("RightSidebarPageDown");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_RSIDEBAR_PGDN));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_RSIDEBAR_PGDN_DESC));
		}

		virtual void Execute(void) const override {
			Map.SidebarClass::Page(false, 1);
		}
};


class OptionsCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("Options");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_OPTIONS));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_OPTIONS_DESC));
		}

		virtual void Execute(void) const override {
			Queue_Options();
		}
};


class ScrollNCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("ScrollNorth");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_SCROLL_N));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_SCROLL_N_DESC));
		}

		virtual void Execute(void) const override {
			int distance = 34;
			Map.Scroll_Map(FACING_N, distance, true);
		}
};


class ScrollSCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("ScrollSouth");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_SCROLL_S));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_SCROLL_S_DESC));
		}

		virtual void Execute(void) const override {
			int distance = 34;
			Map.Scroll_Map(FACING_S, distance, true);
		}
};


class ScrollECommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("ScrollEast");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_SCROLL_E));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_SCROLL_E_DESC));
		}

		virtual void Execute(void) const override {
			int distance = 34;
			Map.Scroll_Map(FACING_E, distance, true);
		}
};


class ScrollWCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("ScrollWest");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_SCROLL_W));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_SCROLL_W_DESC));
		}

		virtual void Execute(void) const override {
			int distance = 34;
			Map.Scroll_Map(FACING_W, distance, true);
		}
};


class ScrollNECommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("ScrollNorthEast");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_SCROLL_NE));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_SCROLL_NE_DESC));
		}

		virtual void Execute(void) const override {
			int distance = 34;
			Map.Scroll_Map(FACING_NE, distance, true);
		}
};


class ScrollSECommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("ScrollSouthEast");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_SCROLL_SE));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_SCROLL_SE_DESC));
		}

		virtual void Execute(void) const override {
			int distance = 34;
			Map.Scroll_Map(FACING_SE, distance, true);
		}
};


class ScrollSWCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("ScrollSouthWest");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_SCROLL_SW));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_SCROLL_SW_DESC));
		}

		virtual void Execute(void) const override {
			int distance = 34;
			Map.Scroll_Map(FACING_SW, distance, true);
		}
};


class ScrollNWCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("ScrollNorthWest");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_SCROLL_NW));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_SCROLL_NW_DESC));
		}

		virtual void Execute(void) const override {
			int distance = 34;
			Map.Scroll_Map(FACING_NW, distance, true);
		}
};


static void Jump_Camera(FacingType facing)
{
	// Scrolling stops at the edge of the map, so the distance only has to be long enough.
	int distance = Cell_To_Lepton(std::max(Map.PlayRect.Width, Map.PlayRect.Height));
	Map.Scroll_Map(facing, distance, true);
}


class JumpCameraWCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("JumpCameraWest");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_JUMP_CAMERA_W));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_JUMP_CAMERA_W_DESC));
		}

		virtual void Execute(void) const override {
			Jump_Camera(FACING_W);
		}
};


class JumpCameraECommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("JumpCameraEast");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_JUMP_CAMERA_E));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_JUMP_CAMERA_E_DESC));
		}

		virtual void Execute(void) const override {
			Jump_Camera(FACING_E);
		}
};


class JumpCameraNCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("JumpCameraNorth");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_JUMP_CAMERA_N));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_JUMP_CAMERA_N_DESC));
		}

		virtual void Execute(void) const override {
			Jump_Camera(FACING_N);
		}
};


class JumpCameraSCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("JumpCameraSouth");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_JUMP_CAMERA_S));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_JUMP_CAMERA_S_DESC));
		}

		virtual void Execute(void) const override {
			Jump_Camera(FACING_S);
		}
};


class View1CommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("View1");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_VIEW_BOOKMARK1));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_VIEW_BOOKMARK1_DESC));
		}

		virtual void Execute(void) const override {
			Coord coord(Scen->Views[0]);
			coord.Z = Map.Get_Height_GL(coord);
			TacticalMap->Set_Tactical_Position(coord);
			if (Map.PendingObject) {
				Map.Set_Cursor_Pos();
			}
		}
};


class View2CommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("View2");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_VIEW_BOOKMARK2));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_VIEW_BOOKMARK2_DESC));
		}

		virtual void Execute(void) const override {
			Coord coord(Scen->Views[1]);
			coord.Z = Map.Get_Height_GL(coord);
			TacticalMap->Set_Tactical_Position(coord);
			if (Map.PendingObject) {
				Map.Set_Cursor_Pos();
			}
		}
};


class View3CommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("View3");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_VIEW_BOOKMARK3));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_VIEW_BOOKMARK3_DESC));
		}

		virtual void Execute(void) const override {
			Coord coord(Scen->Views[2]);
			coord.Z = Map.Get_Height_GL(coord);
			TacticalMap->Set_Tactical_Position(coord);
			if (Map.PendingObject) {
				Map.Set_Cursor_Pos();
			}
		}
};


class View4CommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("View4");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_VIEW_BOOKMARK4));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_VIEW_BOOKMARK4_DESC));
		}

		virtual void Execute(void) const override {
			Coord coord(Scen->Views[3]);
			coord.Z = Map.Get_Height_GL(coord);
			TacticalMap->Set_Tactical_Position(coord);
			if (Map.PendingObject) {
				Map.Set_Cursor_Pos();
			}
		}
};


class SetView1CommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("SetView1");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_SET_BOOKMARK1));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_SET_BOOKMARK1_DESC));
		}

		virtual void Execute(void) const override {
			Point2D pixel = TacticalMap->Get_Relative_Tactical_Position();
			Scen->Views[0] = TacticalMap->Pixel_To_Cell(pixel);
		}
};


class SetView2CommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("SetView2");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_SET_BOOKMARK2));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_SET_BOOKMARK2_DESC));
		}

		virtual void Execute(void) const override {
			Point2D pixel = TacticalMap->Get_Relative_Tactical_Position();
			Scen->Views[1] = TacticalMap->Pixel_To_Cell(pixel);
		}
};


class SetView3CommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("SetView3");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_SET_BOOKMARK3));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_SET_BOOKMARK3_DESC));
		}

		virtual void Execute(void) const override {
			Point2D pixel = TacticalMap->Get_Relative_Tactical_Position();
			Scen->Views[2] = TacticalMap->Pixel_To_Cell(pixel);
		}
};


class SetView4CommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("SetView4");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_SET_BOOKMARK4));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_SET_BOOKMARK4_DESC));
		}

		virtual void Execute(void) const override {
			Point2D pixel = TacticalMap->Get_Relative_Tactical_Position();
			Scen->Views[3] = TacticalMap->Pixel_To_Cell(pixel);
		}
};


class FollowCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("Follow");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_FOLLOW));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_FOLLOW_DESC));
		}

		virtual void Execute(void) const override {
			if (CurrentObject.Count() != 0 && Map.Object_To_Follow() == NULL) {
				Map.Set_To_Follow(CurrentObject[0]);
			} else {
				Map.Break_Follow_Mode();
			}
		}
};


class NextObjectCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("NextObject");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_NEXT_OBJECT));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_SELECTION)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_NEXT_OBJECT_DESC));
		}

		virtual void Execute(void) const override {
			Map.Power_Mode_Control(0);
			Map.Waypoint_Mode_Control(0);
			Map.Repair_Mode_Control(0);
			Map.Sell_Mode_Control(0);

			ObjectClass * obj = Map.Next_Object(CurrentObject.Count() ? CurrentObject[0] : NULL);

			if (obj != NULL) {
				Unselect_All();
				obj->Select();
				Map.Center_Map();
				Map.Flag_To_Redraw(GS_REDRAW_TACTICAL);
			}
		}
};

class WaypointCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("WaypointMode");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_WAYPOINTMODE));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_WAYPOINTMODE_DESC));
		}
		virtual void Execute(void) const override {
			Map.Waypoint_Mode_Control(-1);
		}
};

class ScreenCaptureCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("ScreenCapture");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_SCRNCAP));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_SCRNCAP_DESC));
		}
		virtual void Execute(void) const override {
			{
				DSurface const * surface = (DSurface const *)VisibleSurface;
				unsigned short const * pixels = (unsigned short const *)surface->Get_Buffer();
				if (pixels == NULL) {
					return;
				}

				char fname[128];
				std::string path;
				int index = -1;

				do {
					index++;
					sprintf(fname, "SCRN%04d.png", index);
					path = Screenshot_Name(fname);
				} while (RawFileClass(path.c_str()).Is_Available());

				RawFileClass file(path.c_str());
				if (!Write_PNG_File(file, surface->Get_Width(), surface->Get_Height(), surface->Stride(), pixels)) {
					DebugString("Failed to write screen capture %s!\n", path.c_str());
					file.Delete();
				}
			}
		}
};


static void Step_Theme(int step)
{
	int count = Theme.Max_Themes();
	if (count <= 0) {
		return;
	}

	ThemeType theme = Theme.What_Is_Playing();
	if (theme < THEME_FIRST || theme >= count) {
		theme = (step > 0) ? ThemeType(count - 1) : THEME_FIRST;
	}

	for (int tries = 0; tries < count; tries++) {
		theme = ThemeType((theme + step + count) % count);
		if (!Theme.Is_Allowed(theme)) {
			continue;
		}
		// Without this, Queue_Song would do nothing if another track is already queued.
		Theme.Stop();
		Theme.Queue_Song(theme);
		char buffer[128];
		snprintf(buffer, sizeof(buffer), Fetch_String(TXT_NOW_PLAYING), Theme.Full_Name(theme));
		Session.Messages.Add_Message(NULL, 0, buffer, PlayerPtr->Scheme, TextPrintType(TPF_6PT_GRAD|TPF_USE_GRAD_PAL|TPF_FULLSHADOW), TICKS_PER_SECOND * 4);
		return;
	}
}


class PrevThemeCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("PrevTheme");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_PREV_THEME));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_PREV_THEME_DESC));
		}

		virtual void Execute(void) const override {
			Step_Theme(-1);
		}
};


class NextThemeCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("NextTheme");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_NEXT_THEME));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_NEXT_THEME_DESC));
		}

		virtual void Execute(void) const override {
			Step_Theme(1);
		}
};


class SelectSameTypeCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("SelectType");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_SELECT_TYPE));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_SELECTION)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_SELECT_TYPE_DESC));
		}

		virtual void Execute(void) const override {
			// Pressing the key twice in half a second selects the units on the whole map.
			int now = TickCount;
			bool widen = (LastTick >= 0) && (now - LastTick < TIMER_SECOND / 2);
			LastTick = now;

			SoughtTypes.clear();
			for (int i = 0; i < CurrentObject.Count(); i++) {
				ObjectClass * obj = CurrentObject[i];
				if (!obj->Is_Techno() || !((TechnoClass *)obj)->House->Is_Player_Commanded()) {
					continue;
				}
				SoughtTypes.insert(obj->TClass);
			}

			if (SoughtTypes.empty()) {
				return;
			}

			if (widen) {
				for (int i = 0; i < Technos.Count(); i++) {
					TechnoClass * techno = Technos[i];
					if (techno != NULL && techno->IsActive && techno->IsDown && Map.In_Radar(techno->Center_Coord())) {
						Select_Callback(techno);
					}
				}
			} else {
				TacticalMap->Select_These(TacticalRect, Select_Callback);
				}
			}

	private:
		static void Select_Callback(ObjectClass * obj)
		{
			if (obj != NULL && obj->Is_Techno() && obj->IsDown && !obj->IsSelected && SoughtTypes.contains(obj->TClass) && ((TechnoClass *)obj)->House->Is_Player_Commanded()) {
				obj->Select();
			}
		}

		inline static std::unordered_set<TechnoTypeClass const *> SoughtTypes;
		inline static int LastTick = -1;
};


// Reduces the selection to its best tier, such as elite units. Pressing the key again goes through
// the other tiers of the original selection. With add_lower, they are added instead.
class SelectionFilterClass
{
	public:
		typedef int (*TierFunction)(TechnoClass const * techno);

		SelectionFilterClass(TierFunction tier) : Tier(tier) {}

		void Execute(bool add_lower);
		void Reset(void) { LastFull.clear(); }

	private:
		typedef std::vector<TechnoClass *> TechnoList;

		static bool Same_Set(TechnoList a, TechnoList b);
		static bool Is_Union(TechnoList const & current, TechnoList const & a, TechnoList const & b);
		TechnoList Resolve_Last_Full(void) const;

		TierFunction Tier;
		std::vector<TargetClass> LastFull;
};


void SelectionFilterClass::Execute(bool add_lower)
{
	if (Map.PendingObject != NULL) {
		return;
	}

	TechnoList current;
	TechnoList current_tiers[3];
	int best = 3;
	int worst = -1;
	for (int index = 0; index < CurrentObject.Count(); index++) {
		ObjectClass * obj = CurrentObject[index];
		if (obj == NULL || !obj->Is_Techno()) {
			continue;
		}
		TechnoClass * techno = (TechnoClass *)obj;
		if (!techno->House->Is_Player_Commanded()) {
			continue;
		}
		int tier = Tier(techno);
		current.push_back(techno);
		current_tiers[tier].push_back(techno);
		best = std::min(best, tier);
		worst = std::max(worst, tier);
	}
	if (current.empty()) {
		return;
	}

	// If the player has selected something else since the last time, start again.
	TechnoList last_full = Resolve_Last_Full();
	TechnoList last_tiers[3];
	for (TechnoClass * techno : last_full) {
		last_tiers[Tier(techno)].push_back(techno);
	}

	bool continuing = !last_full.empty() && (Same_Set(current, last_full)
		|| Same_Set(current, last_tiers[0]) || Same_Set(current, last_tiers[1]) || Same_Set(current, last_tiers[2])
		|| Is_Union(current, last_tiers[0], last_tiers[1]) || Is_Union(current, last_tiers[0], last_tiers[2]) || Is_Union(current, last_tiers[1], last_tiers[2]));

	if (!continuing) {
		if (add_lower || best == worst) {
			return;
		}
		LastFull.clear();
		for (TechnoClass * techno : current) {
			LastFull.push_back(TargetClass(techno));
		}
		for (int tier = best + 1; tier < 3; tier++) {
			for (TechnoClass * techno : current_tiers[tier]) {
				techno->Unselect();
			}
		}
		for (TechnoClass * techno : current_tiers[best]) {
			techno->Response_Select();
		}
		return;
	}

	int next = worst;
	if (best != worst) {
		// With two of the three tiers selected, this is the third one.
		next = Same_Set(current, last_full) ? best : ((best + worst) * 2) % 3;
	} else {
		for (int tries = 0; tries < 3; tries++) {
			next = (next + 1) % 3;
			if (!last_tiers[next].empty()) {
				break;
			}
		}
	}
	if (last_tiers[next].empty()) {
		return;
	}

	if (!add_lower) {
		for (TechnoClass * techno : current) {
			techno->Unselect();
		}
	}
	for (TechnoClass * techno : last_tiers[next]) {
		techno->Select();
	}
}


bool SelectionFilterClass::Same_Set(TechnoList a, TechnoList b)
{
	std::sort(a.begin(), a.end());
	std::sort(b.begin(), b.end());
	return(a == b);
}


bool SelectionFilterClass::Is_Union(TechnoList const & current, TechnoList const & a, TechnoList const & b)
{
	if (a.empty() || b.empty() || current.size() != a.size() + b.size()) {
		return(false);
	}
	TechnoList joined(a);
	joined.insert(joined.end(), b.begin(), b.end());
	return(Same_Set(current, joined));
}


SelectionFilterClass::TechnoList SelectionFilterClass::Resolve_Last_Full(void) const
{
	TechnoList list;
	for (TargetClass const & target : LastFull) {
		TechnoClass * techno = target.As_Techno();
		if (techno != NULL && techno->IsActive && !techno->IsInLimbo && techno->House->Is_Player_Commanded()) {
			list.push_back(techno);
		}
	}
	return(list);
}


static int Veterancy_Tier(TechnoClass const * techno)
{
	if (techno->Veterancy.Is_Elite()) {
		return(0);
	}
	if (techno->Veterancy.Is_Veteran()) {
		return(1);
	}
	return(2);
}


static int Health_Tier(TechnoClass const * techno)
{
	double ratio = techno->Get_Health_Ratio();
	if (ratio <= Rule->ConditionRed) {
		return(0);
	}
	if (ratio <= Rule->ConditionYellow) {
		return(1);
	}
	return(2);
}


class VeterancyFilterCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("VeterancyFilter");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_VETERANCY_FILTER));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_SELECTION)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_VETERANCY_FILTER_DESC));
		}

		virtual void Execute(void) const override {
			Filter.Execute(false);
		}

		inline static SelectionFilterClass Filter{&Veterancy_Tier};
};


class VeterancyFilterAddLowerCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("VeterancyFilterAddLower");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_VETERANCY_FILTER_ADD));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_SELECTION)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_VETERANCY_FILTER_ADD_DESC));
		}

		virtual void Execute(void) const override {
			VeterancyFilterCommandClass::Filter.Execute(true);
		}
};


class HealthFilterCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("HealthFilter");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_HEALTH_FILTER));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_SELECTION)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_HEALTH_FILTER_DESC));
		}

		virtual void Execute(void) const override {
			Filter.Execute(false);
		}

		inline static SelectionFilterClass Filter{&Health_Tier};
};


class HealthFilterAddLowerCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("HealthFilterAddLower");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_HEALTH_FILTER_ADD));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_SELECTION)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_HEALTH_FILTER_ADD_DESC));
		}

		virtual void Execute(void) const override {
			HealthFilterCommandClass::Filter.Execute(true);
		}
};


class SelectOneLessCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("SelectOneLess");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_SELECT_ONE_LESS));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_SELECTION)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_SELECT_ONE_LESS_DESC));
		}

		virtual void Execute(void) const override {
			if (CurrentObject.Count() > 0) {
				CurrentObject[CurrentObject.Count() - 1]->Unselect();
			}
		}
};


void Reset_Selection_Filters(void)
{
	VeterancyFilterCommandClass::Filter.Reset();
	HealthFilterCommandClass::Filter.Reset();
}


class ManualPlaceCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("ManualPlace");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_MANUAL_PLACE));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_MANUAL_PLACE_DESC));
		}

		virtual void Execute(void) const override {
			TechnoClass * pending = NULL;
			// Skip the building that is being placed, so that pressing the key again switches to
			// the next one.
			for (ProductionQueueType queue : Rule->ProductionCategories.Queues_Of(RTTI_BUILDINGTYPE)) {
				FactoryClass * factory = PlayerPtr->Production.Shared_Factory(queue);
				if (factory != NULL && factory->Has_Completed() && factory->Get_Object() != NULL && factory->Get_Object()->RTTI == RTTI_BUILDING
					&& factory->Get_Object() != Map.PendingObjectPtr) {
					pending = factory->Get_Object();
					break;
				}
			}
			if (pending == NULL) {
				return;
			}

			BuildingClass * builder = pending->Who_Can_Build_Me(false, false);
			if (builder == NULL) {
				return;
			}

			Map.IsTargettingMode = SUPER_NONE;

			if (Map.PendingObjectPtr != NULL && Map.PendingObjectPtr->RTTI == RTTI_BUILDING) {
				Map.PendingObjectPtr = NULL;
				Map.PendingObject = NULL;
				Map.PendingHouse = HOUSE_NONE;
				Map.Set_Cursor_Shape(NULL);
			}
			PlayerPtr->Manual_Place(builder, (BuildingClass *)pending);
		}
};


// id is the type that the player has produced last.
static void Repeat_Last_Production(RTTIType type, int id)
{
	TechnoTypeClass const * techno = Fetch_Techno_Type(type, id);
	if (techno == NULL || !Map.Is_On_Sidebar(type, id)) {
		return;
	}

	if (type == RTTI_BUILDINGTYPE) {
		FactoryClass * factory = PlayerPtr->Production.Shared_Factory(techno->Production_Queue());
		if (factory != NULL && factory->Get_Object() != NULL) {
			if (factory->Is_Building() || factory->Has_Production_Target()) {
				Speak(VOX_NO_FACTORY);
			}
			return;
		}
	}

	Speak(type == RTTI_INFANTRYTYPE ? VOX_TRAINING : VOX_BUILDING);
	OutList.push_back(EventClass(PlayerPtr->HeapID, EventClass::PRODUCE, techno->Production_Queue(), id));
}


class RepeatLastBuildingCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("RepeatLastBuilding");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_REPEAT_LAST_BUILDING));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_REPEAT_LAST_BUILDING_DESC));
		}

		virtual void Execute(void) const override {
			Repeat_Last_Production(RTTI_BUILDINGTYPE, PlayerPtr->JustBuiltStructure);
		}
};


class RepeatLastInfantryCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("RepeatLastInfantry");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_REPEAT_LAST_INFANTRY));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_REPEAT_LAST_INFANTRY_DESC));
		}

		virtual void Execute(void) const override {
			Repeat_Last_Production(RTTI_INFANTRYTYPE, PlayerPtr->JustBuiltInfantry);
		}
};


class RepeatLastUnitCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("RepeatLastUnit");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_REPEAT_LAST_UNIT));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_REPEAT_LAST_UNIT_DESC));
		}

		virtual void Execute(void) const override {
			Repeat_Last_Production(RTTI_UNITTYPE, PlayerPtr->JustBuiltUnit);
		}
};


class RepeatLastAircraftCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("RepeatLastAircraft");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_REPEAT_LAST_AIRCRAFT));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_REPEAT_LAST_AIRCRAFT_DESC));
		}

		virtual void Execute(void) const override {
			Repeat_Last_Production(RTTI_AIRCRAFTTYPE, PlayerPtr->JustBuiltAircraft);
		}
};


static bool Quick_Save_Allowed(void)
{
	if (!ScenarioActive || Scen->IsInputLocked) {
		return(false);
	}
	if (Session.Type != GAME_NORMAL && Session.Type != GAME_SKIRMISH) {
		return(false);
	}
	return(!PlayerPtr->IsToWin && !PlayerPtr->IsToLose && !PlayerPtr->IsToDie);
}


class QuickSaveCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("QuickSave");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_QUICK_SAVE));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_QUICK_SAVE_DESC));
		}

		virtual void Execute(void) const override {
			if (Quick_Save_Allowed()) {
				SaveManager.Request_Quick_Save();
			}
		}
};


class QuickLoadCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("QuickLoad");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_QUICK_LOAD));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_QUICK_LOAD_DESC));
		}

		virtual void Execute(void) const override {
			if (!Quick_Save_Allowed()) {
				return;
			}

			AutosaveClass::KindType kind = Session.Type == GAME_NORMAL ? AutosaveClass::KindType::Campaign : AutosaveClass::KindType::Skirmish;
			SaveVersionInfo info;
			if (!Get_Savefile_Info(Quick_Save_File_Name(kind).c_str(), &info) || info.Get_Internal_Version() != ExpectedGameVersion) {
				SaveManager.Post_Save_Notice(TXT_NO_QUICKSAVE);
				return;
			}

			// The game is loaded at the end of the frame.
			SpecialDialog = SDLG_QUICKLOAD;
		}
};


class IncreaseGameSpeedCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override { return ("IncreaseGameSpeed"); }
		virtual char const * Get_Display_Name(void) const override { return (Fetch_String(TXT_INCREASE_GAME_SPEED)); }
		virtual char const * Get_Category(void) const override { return (Fetch_String((TXT_INTERFACE))); }
		virtual char const * Get_Description(void) const override { return (Fetch_String(TXT_INCREASE_GAME_SPEED_DESC)); }

		virtual void Execute(void) const override
		{
			if (Session.Is_Network_Game()) return;

			int game_speed = Session.Pending_Game_Speed();
			game_speed -= 1;	// 0 is the fastest

			Options.Set_Game_Speed(game_speed);
		}
};

class DecreaseGameSpeedCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override { return ("DecreaseGameSpeed"); }
		virtual char const * Get_Display_Name(void) const override { return (Fetch_String(TXT_DECREASE_GAME_SPEED)); }
		virtual char const * Get_Category(void) const override { return (Fetch_String((TXT_INTERFACE))); }
		virtual char const * Get_Description(void) const override { return (Fetch_String(TXT_DECREASE_GAME_SPEED_DESC)); }

		virtual void Execute(void) const override
		{
			if (Session.Is_Network_Game()) return;

			int game_speed = Session.Pending_Game_Speed();
			game_speed += 1;

			Options.Set_Game_Speed(game_speed);
		}
};


class ChatToAllCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("ChatToAll");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_CHAT_TO_ALL));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String(TXT_INTERFACE));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_CHAT_TO_ALL_DESC));
		}

		virtual void Execute(void) const override {
			Chat_Begin(ChatScopeType::Everyone);
		}
};


class ChatToAlliesCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("ChatToAllies");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_CHAT_TO_ALLIES));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String(TXT_INTERFACE));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_CHAT_TO_ALLIES_DESC));
		}

		virtual void Execute(void) const override {
			Chat_Begin(PlayerPtr->IsObserver ? ChatScopeType::Observers : ChatScopeType::Allies);
		}
};


class DeleteWaypointCommandClass : public CommandClass
{
	public:
		virtual char const * Get_Unique_Name(void) const override {
			return("DeleteWaypoint");
		}
		virtual char const * Get_Display_Name(void) const override {
			return(Fetch_String(TXT_DEL_WAYPOINT));
		}
		virtual char const * Get_Category(void) const override {
			return(Fetch_String((TXT_INTERFACE)));
		}
		virtual char const * Get_Description(void) const override {
			return(Fetch_String(TXT_DEL_WAYPOINT_DESC));
		}

		virtual void Execute(void) const override {
			// Delete the waypoint that the player is dragging, or the last one of the selected
			// path.
			WaypointClass * waypoint = Map.DraggedWaypoint;
			bool held = (waypoint != NULL);

			if (!held) {
				if (PlayerPtr->SelectedPath == PATH_NONE) {
					return;
				}
				WaypointPathClass * path = PlayerPtr->Ensure_Path(PlayerPtr->SelectedPath);
				waypoint = path->Get_Waypoint(path->Waypoint_Count() - 1);
				if (waypoint == NULL) {
					return;
				}
			}

			char waypoint_id;
			PathType path_type = PATH_NONE;
			PlayerPtr->Fetch_Waypoint_Data(waypoint, path_type, waypoint_id);
			PlayerPtr->Ensure_Path(path_type);
			PlayerPtr->Paths[path_type]->Delete_Waypoint((int)waypoint_id);

			// The waypoints after it have moved up by one.
			for (int i = Feet.Count() - 1; i >= 0; i--) {
				FootClass *foot = Feet[i];
				if (foot->House == PlayerPtr && foot->CurrentPath == path_type && foot->NextWaypoint > waypoint_id) {
					foot->NextWaypoint--;
				}
			}

			if (held) {
				Map.DraggedWaypoint = NULL;
				Show_Mouse();
			}
		}
};


// Only assigns the key if both the key and the command are free.
static void Claim_Free_Key(KeyNumType key, CommandClass const * command)
{
	if (HotkeyCommands.Is_Present(key)) {
		return;
	}
	for (int index = 0; index < HotkeyCommands.Count(); index++) {
		if (HotkeyCommands.Fetch_By_Position(index) == command) {
			return;
		}
	}
	HotkeyCommands.Add_Index(key, command);
}


static void Init_Commands(void)
{
	AllCommands.Add(new FollowCommandClass);

	AllCommands.Add(new View1CommandClass);
	AllCommands.Add(new View2CommandClass);
	AllCommands.Add(new View3CommandClass);
	AllCommands.Add(new View4CommandClass);

	AllCommands.Add(new SetView1CommandClass);
	AllCommands.Add(new SetView2CommandClass);
	AllCommands.Add(new SetView3CommandClass);
	AllCommands.Add(new SetView4CommandClass);

	const CommandClass * optcmd = new OptionsCommandClass;
	AllCommands.Add(optcmd);

	AllCommands.Add(new ScrollNCommandClass);
	AllCommands.Add(new ScrollSCommandClass);
	AllCommands.Add(new ScrollECommandClass);
	AllCommands.Add(new ScrollWCommandClass);

	AllCommands.Add(new ScrollNECommandClass);
	AllCommands.Add(new ScrollSECommandClass);
	AllCommands.Add(new ScrollSWCommandClass);
	AllCommands.Add(new ScrollNWCommandClass);

	AllCommands.Add(new JumpCameraWCommandClass);
	AllCommands.Add(new JumpCameraECommandClass);
	AllCommands.Add(new JumpCameraNCommandClass);
	AllCommands.Add(new JumpCameraSCommandClass);

	AllCommands.Add(new SidebarUpCommandClass);
	AllCommands.Add(new LSidebarUpCommandClass);
	AllCommands.Add(new RSidebarUpCommandClass);

	AllCommands.Add(new SidebarDownCommandClass);
	AllCommands.Add(new LSidebarDownCommandClass);
	AllCommands.Add(new RSidebarDownCommandClass);

	AllCommands.Add(new SidebarPageUpCommandClass);
	AllCommands.Add(new LSidebarPageUpCommandClass);
	AllCommands.Add(new RSidebarPageUpCommandClass);

	AllCommands.Add(new SidebarPageDownCommandClass);
	AllCommands.Add(new LSidebarPageDownCommandClass);
	AllCommands.Add(new RSidebarPageDownCommandClass);

	AllCommands.Add(new CenterREventCommandClass);

	AllCommands.Add(new DiplomacyCommandClass);
	AllCommands.Add(new TogglePowerCommandClass);
	AllCommands.Add(new ToggleSellCommandClass);
	AllCommands.Add(new ToggleRepairCommandClass);

	AllCommands.Add(new SelectViewCommandClass);

	AllCommands.Add(new AllianceCommandClass);
	AllCommands.Add(new GrantControlCommandClass);

	AllCommands.Add(new CenterBaseCommandClass);
	AllCommands.Add(new CenterViewCommandClass);

	AllCommands.Add(new ScatterCommandClass);
	AllCommands.Add(new GuardCommandClass);
	AllCommands.Add(new StopCommandClass);
	AllCommands.Add(new DeployCommandClass);

	AllCommands.Add(new PrevObjectCommandClass);
	AllCommands.Add(new NextObjectCommandClass);

	AllCommands.Add(new CreateTeamCommandClass(1));
	AllCommands.Add(new CreateTeamCommandClass(2));
	AllCommands.Add(new CreateTeamCommandClass(3));
	AllCommands.Add(new CreateTeamCommandClass(4));
	AllCommands.Add(new CreateTeamCommandClass(5));
	AllCommands.Add(new CreateTeamCommandClass(6));
	AllCommands.Add(new CreateTeamCommandClass(7));
	AllCommands.Add(new CreateTeamCommandClass(8));
	AllCommands.Add(new CreateTeamCommandClass(9));
	AllCommands.Add(new CreateTeamCommandClass(10));

	AllCommands.Add(new SelectTeamCommandClass(1));
	AllCommands.Add(new SelectTeamCommandClass(2));
	AllCommands.Add(new SelectTeamCommandClass(3));
	AllCommands.Add(new SelectTeamCommandClass(4));
	AllCommands.Add(new SelectTeamCommandClass(5));
	AllCommands.Add(new SelectTeamCommandClass(6));
	AllCommands.Add(new SelectTeamCommandClass(7));
	AllCommands.Add(new SelectTeamCommandClass(8));
	AllCommands.Add(new SelectTeamCommandClass(9));
	AllCommands.Add(new SelectTeamCommandClass(10));

	AllCommands.Add(new AddTeamCommandClass(1));
	AllCommands.Add(new AddTeamCommandClass(2));
	AllCommands.Add(new AddTeamCommandClass(3));
	AllCommands.Add(new AddTeamCommandClass(4));
	AllCommands.Add(new AddTeamCommandClass(5));
	AllCommands.Add(new AddTeamCommandClass(6));
	AllCommands.Add(new AddTeamCommandClass(7));
	AllCommands.Add(new AddTeamCommandClass(8));
	AllCommands.Add(new AddTeamCommandClass(9));
	AllCommands.Add(new AddTeamCommandClass(10));

	AllCommands.Add(new AddToTeamCommandClass(1));
	AllCommands.Add(new AddToTeamCommandClass(2));
	AllCommands.Add(new AddToTeamCommandClass(3));
	AllCommands.Add(new AddToTeamCommandClass(4));
	AllCommands.Add(new AddToTeamCommandClass(5));
	AllCommands.Add(new AddToTeamCommandClass(6));
	AllCommands.Add(new AddToTeamCommandClass(7));
	AllCommands.Add(new AddToTeamCommandClass(8));
	AllCommands.Add(new AddToTeamCommandClass(9));
	AllCommands.Add(new AddToTeamCommandClass(10));

	AllCommands.Add(new CenterTeamCommandClass(1));
	AllCommands.Add(new CenterTeamCommandClass(2));
	AllCommands.Add(new CenterTeamCommandClass(3));
	AllCommands.Add(new CenterTeamCommandClass(4));
	AllCommands.Add(new CenterTeamCommandClass(5));
	AllCommands.Add(new CenterTeamCommandClass(6));
	AllCommands.Add(new CenterTeamCommandClass(7));
	AllCommands.Add(new CenterTeamCommandClass(8));
	AllCommands.Add(new CenterTeamCommandClass(9));
	AllCommands.Add(new CenterTeamCommandClass(10));

	AllCommands.Add(new WaypointCommandClass);

	AllCommands.Add(new ScreenCaptureCommandClass);

	AllCommands.Add(new PrevThemeCommandClass);
	AllCommands.Add(new NextThemeCommandClass);

	AllCommands.Add(new SelectSameTypeCommandClass);

	AllCommands.Add(new VeterancyFilterCommandClass);
	AllCommands.Add(new VeterancyFilterAddLowerCommandClass);
	AllCommands.Add(new HealthFilterCommandClass);
	AllCommands.Add(new HealthFilterAddLowerCommandClass);
	AllCommands.Add(new SelectOneLessCommandClass);

	AllCommands.Add(new ManualPlaceCommandClass);

	AllCommands.Add(new RepeatLastBuildingCommandClass);
	AllCommands.Add(new RepeatLastInfantryCommandClass);
	AllCommands.Add(new RepeatLastUnitCommandClass);
	AllCommands.Add(new RepeatLastAircraftCommandClass);

	AllCommands.Add(new QuickSaveCommandClass);
	AllCommands.Add(new QuickLoadCommandClass);
	AllCommands.Add(new IncreaseGameSpeedCommandClass);
	AllCommands.Add(new DecreaseGameSpeedCommandClass);	

	const CommandClass * chatallcmd = new ChatToAllCommandClass;
	AllCommands.Add(chatallcmd);

	const CommandClass * chatteamcmd = new ChatToAlliesCommandClass;
	AllCommands.Add(chatteamcmd);

	const CommandClass * delwpcmd = new DeleteWaypointCommandClass;
	AllCommands.Add(delwpcmd);

	Init_Hotkeys();

	// The player can't change these two keys.
	if (HotkeyCommands.Is_Present(KN_DELETE)) {
		HotkeyCommands.Remove_Index(KN_DELETE);
	}
	HotkeyCommands.Add_Index(KN_DELETE, delwpcmd);

	if (HotkeyCommands.Is_Present(KN_ESC)) {
		HotkeyCommands.Remove_Index(KN_ESC);
	}
	HotkeyCommands.Add_Index(KN_ESC, optcmd);

	Claim_Free_Key(KN_RETURN, chatallcmd);
	Claim_Free_Key(KN_BACKSPACE, chatteamcmd);
}


/// <summary>
/// Call Init_Commands first. If KEYBOARD.INI can't be loaded, the hotkeys don't change.
/// </summary>
bool Init_Hotkeys(void)
{
	CCINIClass ini;
	CCFileClass file("KEYBOARD.INI");

	if (ini.Load(file, false)) {

		HotkeyCommands.Clear();

		for (int index = 0; index < ini.Entry_Count("Hotkey"); index++) {
			const char *entry = ini.Get_Entry("Hotkey", index);
			int id = ini.Get_Int("Hotkey", entry, 0);
			const CommandClass *command = NULL;
			// The old name of the command.
			char const * name = (strcmp(entry, "ToggleRadar") == 0) ? "Diplomacy" : entry;

			for (int cindex = 0; cindex < AllCommands.Count(); cindex++) {
				if (strcmp(AllCommands[cindex]->Get_Unique_Name(), name) == 0) {
					command = AllCommands[cindex];
					break;
				}
			}

			if ((command != NULL) && (id != 0)) {
				if (HotkeyCommands.Is_Present(id)) {
					DebugString("KEYBOARD.INI binds key %d again, to %s; the earlier binding stands.\n", id, entry);
					continue;
				}
				HotkeyCommands.Add_Index(id, command);
			}
		}

		return(true);
	}

	DebugString("Unable to load KEYBOARD.INI\n");
	return(false);
}


void Execute_Command(char const * name)
{
	for (int command = 0; command < AllCommands.Count(); command++) {
		if (strcmp(AllCommands[command]->Get_Unique_Name(), name) == 0) {
			AllCommands[command]->Execute();
			break;
		}
	}
}


/// <summary>
/// Deletes the old surfaces, so pointers to them are invalid. A surface isn't created if its
/// rectangle is empty. Always returns true.
/// </summary>
bool Allocate_Surfaces(const Rect & hidden_rect, const Rect & composite_rect, const Rect & tile_rect, const Rect & sidebar_rect, bool hidden_first)
{
	bool success = true;

	DebugString("Allocating new surfaces\n");

	if (AlternateSurface != NULL) {
		DebugString("Deleting AlternateSurface\n");
		delete AlternateSurface;
		AlternateSurface = NULL;
	}

	if (HiddenSurface != NULL) {
		DebugString("Deleting HiddenSurface\n");
		delete HiddenSurface;
		HiddenSurface = NULL;
	}

	if (CompositeSurface != NULL) {
		DebugString("Deleting CompositeSurface\n");
		delete CompositeSurface;
		CompositeSurface = NULL;
	}

	if (TileSurface != NULL) {
		DebugString("Deleting TileSurface\n");
		delete TileSurface;
		TileSurface = NULL;
	}

	if (SidebarSurface != NULL) {
		DebugString("Deleting SidebarSurface\n");
		delete SidebarSurface;
		SidebarSurface = NULL;
	}

	if (hidden_first && hidden_rect.Is_Valid()) {
		HiddenSurface = new DSurface(hidden_rect.Width, hidden_rect.Height);
		assert(HiddenSurface != NULL);
		HiddenSurface->Fill(0);

		DebugString("HiddenSurface (%dx%d)\n", hidden_rect.Width, hidden_rect.Height);
	}

	if (composite_rect.Is_Valid()) {
		CompositeSurface = new DSurface(composite_rect.Width, composite_rect.Height);
		CompositeSurface->Fill(0);

		DebugString("CompositeSurface (%dx%d)\n", composite_rect.Width, composite_rect.Height);
	}

	if (tile_rect.Is_Valid()) {
		TileSurface = new DSurface(tile_rect.Width, tile_rect.Height);
		TileSurface->Fill(0);

		DebugString("TileSurface (%dx%d)\n", tile_rect.Width, tile_rect.Height);
	}

	if (sidebar_rect.Is_Valid()) {
		SidebarSurface = new DSurface(sidebar_rect.Width, sidebar_rect.Height);
		SidebarSurface->Fill(0);

		DebugString("SidebarSurface (%dx%d)\n", sidebar_rect.Width, sidebar_rect.Height);
	}

	if (!hidden_first && hidden_rect.Is_Valid()) {
		HiddenSurface = new DSurface(hidden_rect.Width, hidden_rect.Height);
		HiddenSurface->Fill(0);

		DebugString("HiddenSurface (%dx%d)\n", hidden_rect.Width, hidden_rect.Height);
	}

	if (hidden_rect.Is_Valid()) {
		AlternateSurface = new DSurface(hidden_rect.Width, hidden_rect.Height);
		assert(AlternateSurface != NULL);
		AlternateSurface->Fill(0);

		DebugString("AlternateSurface (%dx%d)\n", hidden_rect.Width, hidden_rect.Height);
	}


	return(success);
}


static void Init_Threads(void)
{
	//nothing
}


/// <summary>
/// Deletes the types, the campaigns, the tactical map and the cells too.
/// </summary>
void Delete_All_Objects(void)
{
	ScenarioInit++;

	ObjectsToDelete.Clear();

	while (TargetTracker.Count()) {
		AbstractClass * ptr = TargetTracker.Fetch_By_Position(0);
		delete ptr;
	}
	Process_Deferred_Deletion();
	while (Bullets.Count()) {
		delete Bullets[0];
	}
	Process_Deferred_Deletion();
	while (Objects.Count()) {
		delete Objects[0];
	}
	Process_Deferred_Deletion();
	while (Tags.Count()) {
		delete Tags[0];
	}
	Process_Deferred_Deletion();
	while (Triggers.Count()) {
		delete Triggers[0];
	}
	Process_Deferred_Deletion();
	while (Tubes.Count()) {
		delete Tubes[0];
	}
	Process_Deferred_Deletion();
	while (BuildingLights.Count()) {
		delete BuildingLights[0];
	}
	Process_Deferred_Deletion();
	while (Overlays.Count()) {
		delete Overlays[0];
	}
	Process_Deferred_Deletion();
	while (ParticleSystems.Count()) {
		delete ParticleSystems[0];
	}
	Process_Deferred_Deletion();
	while (Waves.Count()) {
		delete Waves[0];
	}
	Process_Deferred_Deletion();
	while (Factories.Count()) {
		delete Factories[0];
	}
	Process_Deferred_Deletion();
	while (Sides.Count()) {
		delete Sides[0];
	}
	Process_Deferred_Deletion();
	while (Teams.Count()) {
		delete Teams[0];
	}
	Process_Deferred_Deletion();
	while (Houses.Count()) {
		delete Houses[0];
	}
	Process_Deferred_Deletion();
	while (Anims.Count()) {
		delete Anims[0];
	}
	Process_Deferred_Deletion();
	while (Scripts.Count()) {
		delete Scripts[0];
	}
	Process_Deferred_Deletion();
	while (LightSources.Count()) {
		delete LightSources[0];
	}
	Process_Deferred_Deletion();
	while (EMPulseClass::EMPulses.Count()) {
		delete EMPulseClass::EMPulses[0];
	}
	Process_Deferred_Deletion();
	while (SpotLights.Count()) {
		delete SpotLights[0];
	}
	Process_Deferred_Deletion();
	while (FoggedObjectClass::FoggyObjects.Count()) {
		delete FoggedObjectClass::FoggyObjects[0];
	}
	Process_Deferred_Deletion();
	while (AlphaShapes.Count()) {
		delete AlphaShapes[0];
	}
	Process_Deferred_Deletion();

	while (Terrains.Count()) {
		delete Terrains[0];
	}
	Process_Deferred_Deletion();

	LaserDrawClass::All_Clear();
	IonBlastClass::Delete_All();
	MoveFlashClass::Clear_All();

	while (Campaigns.Count()) {
		delete Campaigns[0];
	}
	while (AbstractTypes.Count()) {
		delete AbstractTypes[0];
	}
	Process_Deferred_Deletion();

	delete TacticalMap;
	TacticalMap = NULL;
	Map.Free_Cells();
	Process_Deferred_Deletion();

	VeinholeMonsterClass::Reset();
	VeinholeMonsterClass::Clear_Global_Data();

	ScenarioInit--;

	assert(AbstractTypes.Count() == 0);
	assert(SpotLights.Count() == 0);
	assert(EMPulseClass::EMPulses.Count() == 0);
	assert(FoggedObjectClass::FoggyObjects.Count() == 0);
	assert(LightSources.Count() == 0);
	assert(Scripts.Count() == 0);
	assert(TargetTracker.Count() == 0);
	assert(Bullets.Count() == 0);
	assert(Objects.Count() == 0);
	assert(Tags.Count() == 0);
	assert(Triggers.Count() == 0);
	assert(Tubes.Count() == 0);
	assert(BuildingLights.Count() == 0);
	assert(Overlays.Count() == 0);
	assert(Particles.Count() == 0);
	assert(ParticleSystems.Count() == 0);
	assert(Waves.Count() == 0);
	assert(Factories.Count() == 0);
	assert(Sides.Count() == 0);
	assert(Teams.Count() == 0);
	assert(Houses.Count() == 0);
	assert(Anims.Count() == 0);
}


/***********************************************************************************************
 * DisplayClass::Init_Theater -- Performs theater-specific initialization (mixfiles, etc)      *
 *                                                                                             *
 * INPUT:                                                                                      *
 *      theater         new theater                                                            *
 *                                                                                             *
 * OUTPUT:                                                                                     *
 *      none.                                                                                  *
 *                                                                                             *
 * WARNINGS:                                                                                   *
 *      none.                                                                                  *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   03/17/1995 BRR : Created.                                                                 *
 *   05/07/1996 JLB : Added translucent tables.                                                *
 *=============================================================================================*/
void Init_Theater(TheaterType theater)
{
	TheaterClass const & data = TheaterClass::As_Reference(theater);

	char			fullname[_MAX_PATH];
	char			shortname[_MAX_PATH];
	char			isofullname[_MAX_PATH];

	/*
	**	Unload old mixfiles, and cache the new ones
	*/
	snprintf(fullname, sizeof(fullname), "%s.MIX", data.Root.c_str());
	snprintf(isofullname, sizeof(isofullname), "%s.MIX", data.IsoRoot.c_str());
	snprintf(shortname, sizeof(shortname), "%s.MIX", data.Suffix.c_str());

	DebugString("Init theater %s\n", data.Name());

	/*
	**	Save the new theater value
	*/
	Scen->Theater = theater;
	Session.Update_Progress(8);

	if (Scen->Theater != LastTheater) {
		if (TheaterData != NULL) {
			delete TheaterData;
		}
		TheaterData = new MFCD(fullname, &FastKey);

		if (TheaterDat != NULL) {
			delete TheaterDat;
		}
		TheaterDat = new MFCD(shortname, &FastKey);
		TheaterDat->Cache();

		TheaterData->Cache();
		Session.Update_Progress(6);

		if (IsometricTheaterData != NULL) {
			delete IsometricTheaterData;
		}
		IsometricTheaterData = new MFCD(isofullname, &FastKey);

		Session.Update_Progress(12);

		/*
		**	Load the custom palette associated with this theater.
		**	The fading palettes will have to be generated as well.
		*/
		snprintf(fullname, sizeof(fullname), "%s.PAL", data.Root.c_str());

		unsigned char * ptr = (unsigned char *)MFCD::Retrieve(fullname);

		assert(ptr != NULL);
		if (ptr != NULL) {
			for (int color = 0; color < PaletteClass::COLOR_COUNT; color++) {
				unsigned char r = (unsigned char)((*ptr++)<<2);
				unsigned char g = (unsigned char)((*ptr++)<<2);
				unsigned char b = (unsigned char)((*ptr++)<<2);
				GamePalette[color] = RGBClass(r, g, b);
			}
		} else {
			for (int color = 0; color < PaletteClass::COLOR_COUNT; color++) {
				GamePalette[color] = RGBClass(color, 255 - color, ((color << 2) & 0xff));
			}
		}

		OriginalPalette = GamePalette;

		PaletteClass * unitpal = NULL;

		if (!data.Suffix.empty()) {
			char palname[_MAX_PATH];
			snprintf(palname, sizeof(palname), "UNIT%s.PAL", data.Suffix.c_str());
			unitpal = (PaletteClass *)MFCD::Retrieve(palname);
		}

		Call_Back();

		if (unitpal != NULL) {
			SchemePalette = *unitpal;
		}

		for (int index = 0; index < 256; index++) {
			SchemePalette[index] = RGBClass(
					(unsigned char)(SchemePalette[index].Get_Red()<<2),
					(unsigned char)(SchemePalette[index].Get_Green()<<2),
					(unsigned char)(SchemePalette[index].Get_Blue()<<2));
		}

		int last_percent = 12;
		int prog_step = ColorSchemes.Count() / (25 - 12);
		for (int s = 0; s < ColorSchemes.Count(); s++) {
			ColorSchemes[s]->Build_Light_Converters(SchemePalette, GamePalette);
			int percent = (std::min(12 + (s / prog_step),25));
			if (percent != last_percent) {
				Session.Update_Progress(percent);
				last_percent = percent;
			}
			Call_Back();
		}

		Session.Update_Progress(25);

		Map.Reload_Sidebar();

		Session.Update_Progress(28);
	}
}


// In the order in which they are searched.
static std::vector<MFCD *> SideMixfiles;
// True while they are searched before the archives of the base game.
static bool SideMixfilesFirst = false;


// The archive is searched after the expansion archives and the side archives before it.
static MFCD * Mount_Side_Mixfile(char const * name)
{
	MFCD * anchor = NULL;
	for (int index = (int)SideMixfiles.size() - 1; anchor == NULL && index >= 0; index--) {
		if (SideMixfiles[index]->Is_Valid()) {
			anchor = SideMixfiles[index];
		}
	}
	for (int index = ExpandMix.Count() - 1; anchor == NULL && index >= 0; index--) {
		if (ExpandMix[index]->Is_Valid()) {
			anchor = ExpandMix[index];
		}
	}

	MFCD * mix = new MFCD(name, &FastKey);
	mix->Search_After(anchor);
	SideMixfiles.push_back(mix);
	SideMixfilesFirst = true;
	return(mix);
}


/// <summary>
/// Loads the archives and the interface of the side. False means that SIDEC*.MIX wasn't found.
/// </summary>
bool Prep_For_Side(SideType side)
{
	int id;
	char name[64];
	int index;

	DebugString("Preparing Mixfiles for Side %02d.\n", side);

	SideMixfiles.clear();

	if (SideCMix != NULL) {
		DebugString("     Releasing %s\n", SideCMix->Filename);
		delete SideCMix;
		SideCMix = NULL;
	}

	if (SideNCMix != NULL) {
		DebugString("     Releasing %s\n", SideNCMix->Filename);
		delete SideNCMix;
		SideNCMix = NULL;
	}

	if (SideCDMix != NULL) {
		DebugString("     Releasing %s\n", SideCDMix->Filename);
		delete SideCDMix;
		SideCDMix = NULL;
	}

	id = (int)side + 1;

	while (ExpandSideMix.Count() > 0) {
		delete ExpandSideMix[0];
		ExpandSideMix.Delete_Index(0);
	}

	if (Addon_Enabled(ADDON_ANY) == true) {
		for (index = 99; index >= 0; index--) {
			sprintf(name, "E%02dSC%02d.MIX", index, id);

			if (CCFileClass(name).Is_Available()) {

				DebugString("     Initializing %s\n", name);
				MFCD * mix = Mount_Side_Mixfile(name);
				ExpandSideMix.Add(mix);
				mix->Cache();
			}
		}
	}

	sprintf(name, "SIDEC%02d.MIX", id);
	DebugString("     Initializing %s\n", name);

	if (CCFileClass(name).Is_Available()) {
		SideCMix = Mount_Side_Mixfile(name);
	}

	if (SideCMix == NULL) {
		DebugString("     FAILED!\n");
		return(false);
	}

	SideCMix->Cache();

	if (Addon_Enabled(ADDON_ANY) == true) {
		for (index = 99; index >= 0; index--) {
			sprintf(name, "E%02dSNC%02d.MIX", index, id);

			if (CCFileClass(name).Is_Available()) {

				DebugString("     Initializing %s\n", name);
				MFCD * mix = Mount_Side_Mixfile(name);
				ExpandSideMix.Add(mix);
			}
		}
	}

	sprintf(name, "SIDENC%02d.MIX", id);
	DebugString("     Initializing %s\n", name);

	if (CCFileClass(name).Is_Available()) {
		SideNCMix = Mount_Side_Mixfile(name);
	}

	if (Session.Type == GAME_NORMAL) {

		if (Addon_Enabled(ADDON_ANY) == true) {
			sprintf(name, "E%02dSCD%02d.MIX", Get_Required_Addon(), id);

			DebugString("     Initializing %s\n", name);
			if (CCFileClass(name).Is_Available()) {
				SideCDMix = Mount_Side_Mixfile(name);
			}
		}

		if (SideCDMix == NULL) {
			sprintf(name, "SIDECD%02d.MIX", id);

			DebugString("     Initializing %s\n", name);
			if (CCFileClass(name).Is_Available()) {
				SideCDMix = Mount_Side_Mixfile(name);
			}
		}

		if (SideCDMix == NULL) {
			DebugString("     Not found\n");
		}
	}

	UIControls.Read_INI_File(DeploymentConfig.UIFile.c_str(), true);
	UI_On_Archives_Change(side);

	Map.Init_For_House();

	return(true);
}


/// <summary>
/// Call this at the end of a match. The archives of the side stay open, but they are searched last.
/// </summary>
void Prep_For_No_Side(void)
{
	if (!SideMixfilesFirst) {
		return;
	}
	SideMixfilesFirst = false;

	for (MFCD * mix : SideMixfiles) {
		mix->Search_Last();
	}

	UIControls.Read_INI_File(DeploymentConfig.UIFile.c_str(), true);
	UI_On_Archives_Change(SIDE_NONE);
}


bool Prep_Speech_For_Side(SideType side)
{
	int id;
	char name[64];

	if (side == SIDE_NONE) {
		return(false);
	}

	Stop_Speaking();

	if (SpeechMix != NULL) {
		DebugString("     Releasing %s\n", SpeechMix->Filename);
		delete SpeechMix;
		SpeechMix = NULL;
	}

	while (ExpandSpeechMix.Count() > 0) {
		delete ExpandSpeechMix[0];
		ExpandSpeechMix.Delete_Index(0);
	}

	id = (int)side + 1;

	// The archives of later addons are searched first.
	for (AddonType addon = ADDON_COUNT; addon > 0; --addon) {
		if (Addon_Enabled(addon) == true) {
			sprintf(name, "E%02dVOX%02d.MIX", addon, id);

			if (CCFileClass(name).Is_Available()) {
				MFCD *mix = new MFCD(name, &FastKey);
				ExpandSpeechMix.Add(mix);
				DebugStringNoPrefix(" %s", name);
			}
		}
	}

	sprintf(name, "SPEECH%02d.MIX", id);
	DebugString("     Initializing %s\n", name);
	if (CCFileClass(name).Is_Available()) {
		SpeechMix = new MFCD(name, &FastKey);
	}

	if (SpeechMix == NULL) {
		DebugString("     FAILED!\n");
		return(false);
	}

	return(true);
}


/// <summary>
/// Returns the side whose archives are used, or SIDE_NONE if the first side has none either.
/// </summary>
SideType Prep_For_Side_Or_First(SideType side)
{
	if (Prep_For_Side(side)) {
		return(side);
	}
	if (side != SIDE_FIRST && Prep_For_Side(SIDE_FIRST)) {
		return(SIDE_FIRST);
	}
	return(SIDE_NONE);
}


SideType Prep_Speech_For_Side_Or_First(SideType side)
{
	if (Prep_Speech_For_Side(side)) {
		return(side);
	}
	if (side != SIDE_FIRST && Prep_Speech_For_Side(SIDE_FIRST)) {
		return(SIDE_FIRST);
	}
	return(SIDE_NONE);
}


ThemeType Fetch_Main_Menu_Theme(void)
{
	if (Addon_Enabled(ADDON_FIRESTORM)) {
		ThemeType theme = Theme.From_Name("FSMENU");
		if (theme != THEME_NONE) {
			return(theme);
		}
	}
	return(Theme.From_Name("INTRO"));
}


ThemeType Fetch_Map_Select_Theme(void)
{
	if (Addon_Installed(ADDON_FIRESTORM)) {
		ThemeType theme = Theme.From_Name("MAPS");
		if (theme != THEME_NONE) {
			return(theme);
		}
	}
	return(Theme.From_Name("INTRO"));
}


/// <summary>
/// The object that determines the cursor. Armed units are preferred. NULL if nothing is selected.
/// </summary>
ObjectClass * Best_Selected_Object(void)
{
	ObjectClass *best_obj = NULL;
	int best_value = -1;

	if (CurrentObject.Count() > 0) {
		for (int index = 0; index < CurrentObject.Count(); index++) {
			ObjectClass * obj = CurrentObject[index];

			int value = 0;

			if (obj->Is_Techno()) {
				value = 2;
				TechnoClass * tech = (TechnoClass *)obj;
				if (tech->Is_Immobilized()) {
					value = 1;
				} else if (tech->Is_Weapon_Equipped()) {
					value = 3;
					if (tech->RTTI != RTTI_BUILDING) {
						value = 4;
						if (tech->Combat_Damage() > 0) {
							value = 5;
						}
					}
				}
			}

			if (value > best_value) {
				best_value = value;
				best_obj = obj;
			}
		}
	}
	return(best_obj);
}


int New_Main_Menu(void)
{
	NewMenuClass * newmenu = Get_New_Menu();

	Session.Type = GAME_NORMAL;
	Session.IsWDT = false;

	int selection = newmenu->Process_Game_Select();

	if (selection == NSEL_OLD_MENU) {
		return(Main_Menu());
	}

	switch (selection) {
		case NSEL_START_NEW_GAME:
			return(SEL_CAMPAIGN_GAME);

		case NSEL_LOAD_MISSION:
			return(SEL_LOAD_GAME);

		case NSEL_LAN:
			Session.Type = GAME_IPX;
			break;

		case NSEL_SKIRMISH:
			Session.Type = GAME_SKIRMISH;
			break;

		case NSEL_OPTIONS:
			return(SEL_OPTIONS);

		case NSEL_INTRO:
			return(SEL_INTRO);

		case NSEL_VERSION:
			return(SEL_VERSION);

		case NSEL_VIEW_CREDITS:
			return(SEL_VIEW_CREDITS);

		case NSEL_EXIT:
			return(SEL_EXIT);

		default:
			break;
	}

	if (Session.Type != GAME_NORMAL) {
		Session.Read_MultiPlayer_Settings();
		Prepare_Side_Roster();
		Session.Suspended = false;
		Session.Read_Scenario_Descriptions();
		return(SEL_MULTIPLAYER_GAME);
	}

	return(SEL_NONE);
}
