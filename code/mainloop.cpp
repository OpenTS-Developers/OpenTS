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

#include "always.h"

#include "mainloop.h"

#include "_bench.h"
#include "_command.h"
#include "_logic.h"
#include "_map.h"
#include "_palette.h"
#include "_rules.h"
#include "_surface.h"
#include "_tactica.h"
#include "_timer.h"
#include "_ui.h"
#include "_xmouse.h"
#include "audio/audioengine.h"
#include "bench.h"
#include "chat.h"
#include "command.h"
#include "conquer.h"
#include "data.h"
#include "debug.h"
#include "dialog.h"
#include "dsurface.h"
#include "fog.h"
#include "globals.h"
#include "goptions.h"
#include "ipxmgr.h"
#include "language/language.h"
#include "launch/gamelaunch.h"
#include "launch/launcher.h"
#include "logic.h"
#include "misc.h"
#include "mpscore.h"
#include "mpu.h"
#include "msgbox.h"
#include "msgloop.h"
#include "mstimer.h"
#include "netdlg.h"
#include "nettiming.h"
#include "pcx.h"
#include "queue.h"
#include "replay/replayplayback.h"
#include "replay/replayrecorder.h"
#include "rules.h"
#include "savemgr.h"
#include "scenario.h"
#include "scheme.h"
#include "session.h"
#include "statehash.h"
#include "stats.h"
#include "stimer.h"
#include "surface.h"
#include "tactical.h"
#include "theme.h"
#include "timer.h"
#include "tracker.h"
#include "ui/screens/diplomacy/uidiplomacy.h"
#include "ui/uienginehost.h"
#include "ui/uishell.h"
#include "video.h"

#include "bench.hh"
#include "special.hh"

#include <algorithm>
#include <chrono>
#include <thread>

void Message_Input(KeyNumType &input);
void Sync_Delay(void);
void Multiplayer_Debug_Print(void);


/// <summary>
/// For debugging. Call it once per frame. The pictures are saved as cap*.pcx after MovieTime
/// minutes.
/// </summary>
void Motion_Capture(void)
{
	if (Debug_MotionCapture) {
		static Surface ** _array = NULL;
		static int _sequence = 0;
		static int _seqsize = Rule->MovieTime * TICKS_PER_MINUTE;

		if (_array == NULL) {
			_array = new Surface * [_seqsize];
			memset(_array, '\0', _seqsize * sizeof(Surface*));
		}

		if (_array == NULL) {
			Debug_MotionCapture = false;
		}

		Rect rect = VisibleSurface->Get_Rect();

		// Leave out the empty edge while the screen is shaking.
		if (Map.ScreenX != 0 || Map.ScreenY != 0) {
			if (Map.ScreenX > 0) {
				rect.X += Map.ScreenX;
				rect.Width -= Map.ScreenX;
			} else if (Map.ScreenX < 0) {
				rect.Width += Map.ScreenX;
			}
			if (Map.ScreenY > 0) {
				rect.Y += Map.ScreenY;
				rect.Height -= Map.ScreenY;
			} else if (Map.ScreenY < 0) {
				rect.Height += Map.ScreenY;
			}
		}

		if (_sequence < _seqsize) {
			if (_array[_sequence] == NULL) {
				_array[_sequence] = new BSurface(rect.Width, rect.Height, 2);
			}

			if (_array[_sequence] != NULL) {
				_array[_sequence]->Blit_From(Rect(0, 0, rect.Width, rect.Height), *VisibleSurface, rect);
			}
			_sequence++;

		} else {
			Debug_MotionCapture = false;

			DSurface temp_page(rect.Width, rect.Height);

			for (int index = 0; index < _sequence; index++) {
				char filename[30];
				sprintf(filename, "cap%04d.pcx", index);
				CCFileClass file(filename);
				temp_page.Blit_From(*_array[index], false, true);
				Write_PCX_File(file, temp_page, & GamePalette);
			}

			_sequence = 0;
		}
	}
}


// In multiplayer, the game always continues without the focus.
static void Check_For_Focus_Loss(void)
{
	bool parks = (Session.Type == GAME_NORMAL || Session.Type == GAME_SKIRMISH) && !Options.SimulateWhileUnfocused;

	bool const stops_clock = parks && !GameInFocus && Scen->ElapsedTimer.Is_Active();
	if (stops_clock) {
		Scen->ElapsedTimer.Stop();
	}

	while (!GameInFocus) {
		if (!parks) {
			Windows_Message_Handler();
			break;
		}
		std::this_thread::sleep_for(std::chrono::milliseconds(10));
		Windows_Message_Handler();
	}

	if (stops_clock) {
		Scen->ElapsedTimer.Start();
	}
}

// Unused.
bool InMainLoop = false;


static void Finish_Decided_Game(void)
{
	UI_Diplomacy_Close();
	Unlock_Scenario_Input();

	if (Session.Type == GAME_INTERNET && !GameStatisticsPacketSent) {
		if (WestwoodOnline_Tournament) {
			Session.SawGameCompletion = true;
		}
		Register_Game_End_Time();
		Send_Statistics_Packet();
	}

	bool const won = PlayerWins;
	PlayerWins = false;
	PlayerLoses = false;
	PlayerRestarts = false;
	PlayerAborts = false;
	bool const local_win = Launch::Local_Win(Session.Type == GAME_NORMAL, won, PlayerPtr != NULL && PlayerPtr->IsDefeated);
	Launcher.On_Scenario_Ended(local_win ? Launch::ScenarioEnd::WON : Launch::ScenarioEnd::LOST);
	if (won) {
		Do_Win();
	} else {
		Do_Lose();
	}

	// The next mission of the campaign has started, or the same one again.
	if (GameActive) {
		Launcher.On_Scenario_Started();
	}
}


static void Abort_Game(void)
{
	PlayerWins = false;
	PlayerLoses = false;
	PlayerRestarts = false;
	PlayerAborts = false;
	Launcher.On_Scenario_Ended(Launch::ScenarioEnd::LEFT);
	Do_Abort();
}


// 0 means no limit. In a replay, call ReplayPlayback.Begin_Frame first.
static int Target_Frame_Rate(void)
{
	if (Session.Type == GAME_NORMAL || Session.Type == GAME_SKIRMISH) {
		return(ReplayPlayback.Get_Frame_Rate((int)NetTiming::Solo_Game_Speed_Frame_Rate(Session.Options.GameSpeed)));
	}

	return(ReplayPlayback.Get_Frame_Rate(Session.DesiredFrameRate));
}


// Set Session.ProcessTimer first.
static void Run_Simulation(void)
{
	/*
	**	Sort the map's ground layer by y-coordinate value.  This is done
	**	outside the IsToRedraw check, for the purposes of game sync'ing
	**	between machines; this way, all machines will sort the Map's
	**	layer in the same way, and any processing done that's based on
	**	the order of this layer will remain in sync.
	*/
	DisplayClass::Layer[LAYER_GROUND].Sort();

	/*
	**	AI logic operations are performed here.
	*/
	Logic.AI();

	/*
	**	Manage the inter-player message list.  If Manage() returns true, it means
	**	a message has expired & been removed, and the entire map must be updated.
	*/
	Session.Messages.Manage();

	//
	// Measure how long it took to process the AI
	//
	// Do this before Queue_AI, which sends the average to the other players.
	Session.ProcessTicks += std::min<int>(1000, (timeGetTime() - Session.ProcessTimer));
	Session.ProcessFrames++;

	/*
	**	Process all commands that are ready to be processed.
	*/
	Queue_AI();
}


/// <summary>
/// Runs one frame without input, drawing or a frame rate limit.
/// </summary>
void Run_Logic_Frame(void)
{
	Reset_Float_State();
	Session.ProcessTimer = timeGetTime();
	Run_Simulation();
	Frame++;
	Process_Deferred_Deletion();
}


/***********************************************************************************************
 * Main_Loop -- This is the main game loop (as a single loop).                                 *
 *                                                                                             *
 *    This function will perform one game loop.                                                *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  bool; Should the game end?                                                         *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   10/01/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
bool Main_Loop(void)
{
	KeyNumType	input;					// Player input.
	int x;
	int y;

	//Mono_Set_Cursor(0,0);

	if (!GameActive) {return(!GameActive);}

	if (PlayerWins || PlayerLoses) {
		if (UIShell.Screen_Shown()) {
			return(true);
		}
		Finish_Decided_Game();
		return(!GameActive);
	}

	InMainLoop = true;

	// Do this before the player can change anything in this frame.
	if (StateHash::Take_Start()) {
		if (ReplayPlayback.Is_Active()) {
			Launcher.Start_Playback();
		} else {
			Launcher.Start_Recording();
		}
	}

	// At the end of a replay, close the game as if the player had left it.
	if (ReplayPlayback.Is_Active() && !ReplayPlayback.Begin_Frame(Frame)) {
		Unlock_Scenario_Input();
		Abort_Game();
		InMainLoop = false;
		return(!GameActive);
	}

	/*
	**	Call the focus loss handler
	*/
	Check_For_Focus_Loss();

	// Writing to the recording must not count as processing time.
	ReplayRecorder.Begin_Frame(Frame, Target_Frame_Rate());
	Launcher.On_Frame_Begun(Frame);

	//
	// Initialize our AI processing timer
	//
	Session.ProcessTimer = timeGetTime();

	if (Session.TrapCheckHeap) {
		Debug_Trap_Check_Heap = true;
	}

#ifdef _DEBUG

	/*
	**	Update the running status debug display.
	*/
	Self_Regulate();
#endif

	BStart(BENCH_GAME_FRAME);

	/*
	**	If there is no theme playing, but it looks like one is required, then start one
	**	playing. This is usually the symptom of there being no transition score.
	*/
	if (AudioEngine.Is_Available() && Theme.What_Is_Playing() == THEME_NONE) {
		Theme.Queue_Song(THEME_PICK_ANOTHER);
	}

	/*
	**	Setup the timer so that the Main_Loop function processes at the correct rate.
	*/
	static NetTiming::FramePacer pacer;
	FrameTimer = pacer.Next_Wait(Target_Frame_Rate());

	/*
	**	Update the display, unless we're inside a dialog.
	*/
	if (SpecialDialog == SDLG_NONE && GameInFocus) {
		UI_Diplomacy_Update();
		UIShell.Tick();
		Map.Input(input, x, y);
		if (input) {
			Keyboard_Process(input);
		}
		if ((Frame & 7) == 7 && Session.Type == GAME_INTERNET) {
			Ipx.Store_Stats();
		}
		Update_Fogged_Objects();
		Map.Render();
	}

	drag_select_aborted = false;

	// A graphics driver can have changed the floating-point settings, which the simulation depends
	// on.
	Reset_Float_State();

	Run_Simulation();

	Call_Back();

	bool done = false;
	if (PlayerWins || PlayerLoses || PlayerRestarts || PlayerAborts) {
		if (PlayerWins || PlayerLoses) {
			if (UIShell.Screen_Shown()) {
				BEnd(BENCH_GAME_FRAME);
				InMainLoop = false;
				return(true);
			}
			Finish_Decided_Game();
			done = true;
		} else {
			Unlock_Scenario_Input();
		}
	}

	if (!done) {
		if (Session.Is_Connected() && TournamentTime > 0 && TournamentTimer == 0) {
			if (Single_Score_Presentation(PlayerPtr)) {
				PlayerPtr->Flag_To_Win();
			} else {
				PlayerPtr->Flag_To_Lose();
			}
		}

		if (PlayerRestarts) {
			PlayerWins = false;
			PlayerLoses = false;
			PlayerRestarts = false;
			PlayerAborts = false;
			Launcher.On_Scenario_Ended(Launch::ScenarioEnd::LEFT);
			Do_Restart();
			Launcher.On_Scenario_Started();
			done = true;
		} else if (PlayerAborts) {
			Abort_Game();
			done = true;
		}
	}

	if (!done) {
		// Do this after Run_Simulation. Otherwise, a save made in the menu could miss the player's
		// last orders. A pending load drops the request.
		if (OptionsMenuRequested && !SaveManager.Multiplayer_Load_Is_Pending()) {
			OptionsMenuRequested = false;
			// A quick load comes first.
			if (SpecialDialog == SDLG_NONE) {
				SpecialDialog = SDLG_OPTIONS;
			}
		}

		/*
		**	The frame logic has been completed. Increment the frame
		**	counter.
		*/
		Frame++;

#ifdef _DEBUG
		/*
		**	Is there a memory trasher altering the map??
		*/
		if (Debug_Check_Map) {
			if (!Map.Validate()) {
				if (WWMessageBox().Process (TXT_MAP_ERROR, TXT_STOP, TXT_CONTINUE)==0) {
					GameActive = 0;
				}
				Map.Validate();		// give debugger a chance to catch it
			}
		}
#endif

		Sync_Delay();
		Process_Deferred_Deletion();
		SaveManager.Service();
	}

	BEnd(BENCH_GAME_FRAME);

	InMainLoop = false;

	return(!GameActive);
}


void Ingame_Menu_Dialog(void);

/***********************************************************************************************
 * Keyboard_Process -- Processes the tactical map input codes.                                 *
 *                                                                                             *
 *    This routine is used to process the input codes while the player                         *
 *    has the tactical map displayed. It handles all the keys that                             *
 *    are appropriate to that mode.                                                            *
 *                                                                                             *
 * INPUT:   input -- Input code as returned from Input_Num().                                  *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   01/21/1992 JLB : Created.                                                                 *
 *   07/04/1995 JLB : Handles team and map control hotkeys.                                    *
 *=============================================================================================*/
void Keyboard_Process(KeyNumType & input)
{
	/*
	**	Don't do anything if there is not keyboard event.
	*/
	if (input == KN_NONE) {
		return;
	}
	/*
	**	For network, process user input for inter-player messages.
	*/
	Message_Input(input);

	/*
	**	The VK_BIT must be stripped from the "plain" value of the key so that a comparison to
	**	KN_1, for example, will yield TRUE if in fact the "1" key was pressed.
	*/
	KeyNumType plain = KeyNumType(input & ~(WWKEY_SHIFT_BIT|WWKEY_ALT_BIT|WWKEY_CTRL_BIT|WWKEY_VK_BIT));
	KeyNumType key = KeyNumType(input /*& ~WWKEY_VK_BIT*/);

	const CommandClass * cmd = HotkeyCommands[key];

	if (cmd != NULL) {

		// While a trigger has locked the input, only the options menu can be opened.
		if (!Scen->IsInputLocked || strcmp(cmd->Get_Unique_Name(), "Options") == 0) {
			cmd->Execute();
		}

	} else {

		/*
		**	Brings up the options dialog box.
		*/
		if (plain == KN_SPACE || plain == KN_ESC) {
			Request_Options_Menu();
		}

#ifdef _DEBUG
		// The debug keys change the game, so ignore them in a replay.
		if (Session.Is_Replay()) {
			return;
		}

		if (Debug_Flag) {
			switch (int(input)) {
				case int(int(KN_M) | int(KN_SHIFT_BIT)):
				case int(int(KN_M) | int(KN_ALT_BIT)):
				case int(int(KN_M) | int(KN_CTRL_BIT)):
					for (int h = 0; h < Houses.Count(); h++) {
						Houses[h]->Refund_Money(10000, INCOME_DEBUG);
					}
					break;

				default:
					break;
			}
		}

		if (Debug_Playtest && input == (KN_W|KN_ALT_BIT)) {
			PlayerPtr->Blockage = false;
			PlayerPtr->Flag_To_Win();
		}

		if ((Debug_Flag || Debug_Playtest) && plain == KN_F4) {
			if (Session.Type == GAME_NORMAL) {
				Debug_Unshroud = (Debug_Unshroud == false);
				Map.Flag_To_Redraw(GS_REDRAW_ALL);
			}
		}

		if (Debug_Flag && input == KN_SLASH) {
			if (Session.Type != GAME_NORMAL) {
				SpecialDialog = SDLG_SPECIAL;
				input = KN_NONE;
			} else {
				Ingame_Menu_Dialog();
			}
		}

		if (input != 0 && Debug_Flag && input && (input & KN_RLSE_BIT) == 0) {
			Debug_Key(input);
		}
#endif

	}
}


/// <summary>
/// Waits until the time of the frame is over. The player can still give orders, and the map is
/// drawn again if there is enough time.
/// </summary>
void Sync_Delay(void)
{
	/*
	**	Accumulate the number of 'spare' ticks that are frittered away here.
	*/
	SpareTicks += FrameTimer;

	while (FrameTimer) {
		Call_Back();
		if (SpecialDialog == SDLG_NONE && GameInFocus == true) {
			KeyNumType input = KN_NONE;
			int x, y;
			if (FrameTimer > 10) {	// milliseconds
				Map.Input(input, x, y);
				Keyboard_Process(input);
				TacticalMap->AI();
				Map.Render();
			} else {
				std::this_thread::yield();
			}
			if (!FrameTimer()) {
				break;
			}
		} else {
			UI_Serve_Screen();
		}

		if (GameInFocus) {
			std::this_thread::yield();
		} else {
			std::this_thread::sleep_for(std::chrono::milliseconds(1));
		}
	}

	static CDTimerClass<MillisecondSystemTimerClass> fps_timer;
	if (!fps_timer) {
		LastFramesPerSecond = FramesThisSecond;
		FramesThisSecond = 0;
		TotalFrames += LastFramesPerSecond;
		SecondsPassed++;
		if (TotalFrames > 0x7FFFFFFF) {
			TotalFrames = 0;
			SecondsPassed = 0;
		}
		fps_timer = 1000;
	}
}


/***********************************************************************************************
 * Message_Input -- allows inter-player message input processing                               *
 *                                                                                             *
 * INPUT:                                                                                      *
 *      input      key value                                                                   *
 *                                                                                             *
 * OUTPUT:                                                                                     *
 *      none.                                                                                  *
 *                                                                                             *
 * WARNINGS:                                                                                   *
 *      none.                                                                                  *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   05/22/1995 BRR : Created.                                                                 *
 *=============================================================================================*/
//#pragma off (unreferenced)
void Message_Input(KeyNumType &input)
{
	int rc;
	KeyNumType copy_input;

	/*
	**	Check keyboard input for a request to send a message.
	**	The 'to' argument for Add_Edit is prefixed to the message buffer; the
	**	message buffer is big enough for the 'to' field plus MAX_MESSAGE_LENGTH.
	**	To send the message, calling Get_Edit_Buf retrieves the buffer minus the
	**	'to' portion.  At the other end, the buffer allocated to display the
	**	message must be MAX_MESSAGE_LENGTH plus the size of "From: xxx (house)".
	*/
	if (Session.Type != GAME_NORMAL && Session.Type != GAME_SKIRMISH && input >= KN_F1 && input < (KN_F1 + Session.MaxPlayers) && !Session.Messages.Is_Edit() && !Scen->IsInputLocked) {
		if (Session.Is_Network_Game()) {
			/*
			**	For a network game:
			**	F1-F7 = "To <name> (house):" (only allowed if we're not in ObiWan mode)
			**	F8 = "To All:"
			*/
			if (input==(KN_F1 + Session.MaxPlayers - 1)) {
				Chat_Begin(ChatScopeType::Everyone);
			} else if ((input - KN_F1) < Ipx.Num_Connections()) {
				Chat_Begin(ChatScopeType::Player, Ipx.Connection_ID(input - KN_F1));
			}
		}
	}

	/*
	**	Process message-system input; send the message out if RETURN is hit.
	*/
	copy_input = input;
	rc = Session.Messages.Input(input);

	/*
	**	If a single character has been added to an edit buffer, update the display.
	*/
	if (rc == 1 && Session.Type != GAME_NORMAL) {
		Map.Flag_To_Redraw();
	}

	/*
	**	If backspace was hit, redraw the map.  If the edit message was removed,
	**	the map must be force-drawn, since it won't be able to compute the
	**	cells to redraw; otherwise, let the map compute the cells to redraw,
	**	by not force-drawing it, but just setting the IsToRedraw bit.
	*/
	if (rc==2 && Session.Type != GAME_NORMAL) {
		if (copy_input==KN_ESC) {
			Map.Flag_To_Redraw(GS_REDRAW_ALL);
		} else {
			Map.Flag_To_Redraw();
		}
	}

	/*
	**	Send a message
	*/
	if ((rc==3 || rc==4) && Session.Type != GAME_NORMAL && Session.Type != GAME_SKIRMISH) {
		if (Session.Is_Network_Game()) {
			if (rc==3) {
				Chat_Send(Session.Messages.Get_Edit_Buf());
			} else {
				Chat_Send(Session.Messages.Get_Overflow_Buf());
				Session.Messages.Clear_Overflow_Buf();
			}
		}

		/*
		**	Tell the map to completely update itself, since a message is now missing.
		*/
		Map.Flag_To_Redraw(GS_REDRAW_ALL);
	}
}
//#pragma on (unreferenced)


/// <summary>
/// Draws the network statistics at the bottom of the screen.
/// </summary>
void Multiplayer_Debug_Print(void)
{
	if (Session.Type == GAME_NORMAL) {
		return;
	}

	int const top = LogicalSurface->Get_Height() - 80;
	LogicalSurface->Fill_Rect(Rect(0, top, LogicalSurface->Get_Width(), 80), 0);

	char buffer[256];

	sprintf(buffer, "Frame : %d", Frame);
	Fancy_Text_Print(buffer, *LogicalSurface, LogicalSurface->Get_Rect(), Point2D(0, top + 2), Fetch_Scheme_By_Name("Grey"), 0, (TextPrintType)(TPF_EFNT | TPF_NOSHADOW));

	sprintf(buffer, "FPS : %d", LastFramesPerSecond);
	Fancy_Text_Print(buffer, *LogicalSurface, LogicalSurface->Get_Rect(), Point2D(0, top + 10), Fetch_Scheme_By_Name("Grey"), 0, (TextPrintType)(TPF_EFNT | TPF_NOSHADOW));

	sprintf(buffer, "MaxAhead : %d", Session.MaxAhead);
	Fancy_Text_Print(buffer, *LogicalSurface, LogicalSurface->Get_Rect(), Point2D(0, top + 18), Fetch_Scheme_By_Name("Grey"), 0, (TextPrintType)(TPF_EFNT | TPF_NOSHADOW));

	sprintf(buffer, "Resp Time : %d ms", (int)(Ipx.Response_Time() * TIMER_TICK_MILLISECONDS));
	Fancy_Text_Print(buffer, *LogicalSurface, LogicalSurface->Get_Rect(), Point2D(0, top + 26), Fetch_Scheme_By_Name("Grey"), 0, (TextPrintType)(TPF_EFNT | TPF_NOSHADOW));

	sprintf(buffer, "Req fps : %d", Session.DesiredFrameRate);
	Fancy_Text_Print(buffer, *LogicalSurface, LogicalSurface->Get_Rect(), Point2D(0, top + 34), Fetch_Scheme_By_Name("Grey"), 0, (TextPrintType)(TPF_EFNT | TPF_NOSHADOW));

	sprintf(buffer, "Process : %d", Session.Players[0]->Player.ProcessTime);
	Fancy_Text_Print(buffer, *LogicalSurface, LogicalSurface->Get_Rect(), Point2D(0, top + 42), Fetch_Scheme_By_Name("Grey"), 0, (TextPrintType)(TPF_EFNT | TPF_NOSHADOW));

	Ipx.Multiplayer_Debug_Print(top);
}
