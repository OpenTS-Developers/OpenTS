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

/* $Header: /counterstrike/SESSION.CPP 3     3/10/97 6:23p Steve_tall $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : SESSION.CPP                                                  *
 *                                                                                             *
 *                   Programmer : Bill R. Randolph                                             *
 *                                                                                             *
 *                   Start Date : 11/30/95                                                     *
 *                                                                                             *
 *                  Last Update : September 10, 1996 [JLB]                                     *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 *   SessionClass::SessionClass -- Constructor                                                 *
 *   SessionClass::~SessionClass -- Destructor                                                 *
 *   SessionClass::One_Time -- one-time initializations                                        *
 *   SessionClass::Init -- Initializes all values                                              *
 *   SessionClass::Create_Connections -- forms connections to other players                    *
 *   SessionClass::Am_I_Master -- tells if the local system is the "master"                    *
 *   SessionClass::Save -- Saves this class to a file                                          *
 *   SessionClass::Load -- Loads this class from a file                                        *
 *   SessionClass::Read_MultiPlayer_Settings -- reads settings from INI                        *
 *   SessionClass::Write_MultiPlayer_Settings -- writes settings to INI                        *
 *   SessionClass::Read_Scenario_Descriptions -- reads scen. descriptions                      *
 *   SessionClass::Free_Scenario_Descriptions -- frees scen. descriptions                      *
 *   SessionClass::Trap_Object -- searches for an object, for debugging                        *
 *   SessionClass::Compute_Unique_ID -- computes unique local ID number                        *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#include "always.h"

#include "session.h"

#include "_deploymentconfig.h"
#include "_keyboar.h"
#include "_map.h"
#include "_rules.h"
#include "addon.h"
#include "ccini.h"
#include "conquer.h"
#include "data.h"
#include "dbgprint.h"
#include "deploymentconfig.h"
#include "gamedirs.h"
#include "globals.h"
#include "ipxmgr.h"
#include "language/language.h"
#include "launcher.h"
#include "msgloop.h"
#include "netglobal.h"
#include "progress.h"
#include "queue.h"
#include "rules.h"
#include "savemgr.h"
#include "savestream.h"
#include "scenario.h"
#include "scheme.h"
#include "spawnhouse.h"
#include "special.h"
#include "stats.h"
#include "xstraw.h"

#include <algorithm>
#include <chrono>
#include <ctime> // for station ID computation
#include <dos.h> // for station ID computation
#include <thread>
#include <winsock.h>


/***************************** Globals *************************************/
/*---------------------------------------------------------------------------
Min & Max unit count values; index0 = bases OFF, index1 = bases ON
---------------------------------------------------------------------------*/
int SessionClass::CountMin[2] = {1,1};
int SessionClass::CountMax[2] = {50,10};

//---------------------------------------------------------------------------
// This is a list of all the names of the multiplayer scenarios
//---------------------------------------------------------------------------
char SessionClass::Descriptions[100][40];

#if _DEBUG

//---------------------------------------------------------------------------
// These values are used purely for the Mono debug display.  They show the
// names of the Global Channel packet types, and the event types.
//---------------------------------------------------------------------------
char const * SessionClass::GlobalPacketNames[] = {
	"NET_QUERY_GAME",
	"NET_ANSWER_GAME",
	"NET_QUERY_PLAYER",
	"NET_ANSWER_PLAYER",
	"NET_CHAT_ANNOUNCE",
	"NET_CHAT_REQUEST",
	"NET_QUERY_JOIN",
	"NET_CONFIRM_JOIN",
	"NET_REJECT_JOIN",
	"NET_GAME_OPTIONS",
	"NET_SIGN_OFF",
	"NET_GO",
	"NET_MESSAGE",
	"NET_PING",
	"NET_LOADGAME",
	"NET_PROGRESS_REPORT",
	"NET_REQ_SCENARIO",
	"NET_FILE_INFO",
	"NET_FILE_CHUNK",
	"NET_READY_TO_GO",
	"NET_NO_SCENARIO",
	"NET_FILE_INFO_ACK",
	"NET_PUB_GAMEOPT",
	"NET_PRIV_GAMEOPT",
	"NET_PREVIEW_MODE",
	"NET_PREVIEW_ACK",
	"NET_REQ_PREVIEW",
	"NET_PROPOSE_KICK",
	"NET_MOVIE_SKIP",
};

#endif

/***************************************************************************
 * SessionClass::SessionClass -- Constructor                               *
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
 *   11/30/1995 BRR : Created.                                             *
 *=========================================================================*/
SessionClass::SessionClass(void)
{
	Type = GAME_NORMAL;
	CommProtocol = DEFAULT_COMM_PROTOCOL;

	Options.ScenarioIndex = 0;
	Options.Bases = false;
	Options.Credits = 0;
	//Options.Tiberium = 0;
	Options.BridgeDestruction = 0;
	Options.Goodies = 0;
	Options.Ghosts = 0;
	Options.UnitCount = 0;
	Options.ShortGame = 0;
	Options.GameSpeed = 0;
	Options.CrapEngineers = 0;

	Options.AlliesAllowed=0;
	Options.HarvTruce=0;
	Options.CTF=0;
	Options.FogOfWar=false;
	Options.MCVRedeploy=false;
	Options.CoachMode = false;
	Options.AITakeover = true;
	Options.BuildOffAlly = false;
	Options.AutoDeployMCV = false;
	Options.AttackNeutralUnits = false;
	Options.ScrapMetal = false;
	Options.SharedControl = false;
	Options.PlayMovies = false;
	Options.AIDifficulty = DIFF_NORMAL;

	UniqueID = 0;

	Handle[0] = 0;
	PrefColor = 0;
	ColorIdx = 0;
	House = HOUSE_FIRST;

	ObiWan = 0;
	AIOnly = false;
	Solo = 0;
	CampaignDifficulty = DIFF_NORMAL;
	CampaignCDifficulty = DIFF_NORMAL;

	MasterPlayerID = -1;
	memset(MasterPlayerName, 0, sizeof(MasterPlayerName));

	SquadAlliances = false;
	SawGameCompletion = false;
	OutOfSync = false;

	MaxPlayers = MAX_PLAYERS;
	NumPlayers = 0;

	FrameSendRate = DEFAULT_FRAME_SEND_RATE;

	MaxAhead = FrameSendRate * 3;
	MaxMaxAhead = MaxAhead;
	NetworkTimingReports.Reset();
	NetworkTimingPolicy.Reset(0);
	PendingNetworkTiming.reset();
	NetworkTimingPolicyOwner = -1;

	ConnTimeout = 60 * TIMER_SECOND;
	ReconnectTimeout = 40 * TIMER_SECOND;

	memset(ConnectionStats, 0, sizeof(ConnectionStats));

	ShowInternetDebug = false;

	LoadGame = 0;
	EmergencySave = 0;

	MessageScope = ChatScopeType::Everyone;
	MessageTarget = -1;
	LastMessage[0] = 0;

	NetStealth = 0;
	NetOpen = 0;
	SkipScoreScreen = false;
	QuickMatch = false;
	LocalPlayer = -1;
	LoadScreen[0] = '\0';
	LoadScreenX = 0;
	LoadScreenY = 0;
	DifficultyName[0] = '\0';
	GameName[0] = 0;
	GProductID = 0;
	Suspended = 0;

	LatencyFudge = 1;

	MetaSize = MAX_IPX_PACKET_SIZE;

	PlayerHouse = HOUSE_FIRST;

	memset(KickVoteCount, 0, sizeof(KickVoteCount));
	memset(KickVoteWho, -1, sizeof(KickVoteWho));

	TrapCheckHeap = 0;          // start checking the Heap
	ForceDesyncFrame = -1;
}	// end of SessionClass


/***************************************************************************
 * SessionClass::~SessionClass -- Destructor                               *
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
 *   11/30/1995 BRR : Created.                                             *
 *=========================================================================*/
SessionClass::~SessionClass(void)
{
}	// end of ~SessionClass


/***************************************************************************
 * SessionClass::One_Time -- one-time initializations                      *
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
 *   12/01/1995 BRR : Created.                                             *
 *=========================================================================*/
void SessionClass::One_Time(void)
{
	//Read_MultiPlayer_Settings();

	if (!Launch::Is_Game_Requested()) {
		Read_Scenario_Descriptions();
	}

	UniqueID = Compute_Unique_ID();
	DebugString("Session one time init. UniqueID is %08x\n", UniqueID);
}	// end of One_Time


/***************************************************************************
 * SessionClass::Init -- Initializes all values                            *
 *                                                                         *
 * This function should be called for every new game played; it only sets  *
 * those variables that should be set for a new game.                      *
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
 *   11/30/1995 BRR : Created.                                             *
 *=========================================================================*/
void SessionClass::Init(void)
{

}	// end of Init


/***************************************************************************
 * SessionClass::Create_Connections -- forms connections to other players  *
 *                                                                         *
 * This routine uses the contents of the Players vector, combined with     *
 * that of the Houses array, to create connections to each other player.   *
 * It is assumed that 'Players' contains all the other players to connect  *
 * to, and that the HouseClass's have been filled in with players' data.   *
 *                                                                         *
 * INPUT:                                                                  *
 *      none.                                                              *
 *                                                                         *
 * OUTPUT:                                                                 *
 *      1 = success, 0 = failure                                           *
 *                                                                         *
 * WARNINGS:                                                               *
 *      none.                                                              *
 *                                                                         *
 * HISTORY:                                                                *
 *   11/30/1995 BRR : Created.                                             *
 *=========================================================================*/
int SessionClass::Create_Connections(void)
{
	int i;

	DebugString("Entering Create_Connections\n");


	if (!Session.Is_Network_Game()) {
		return(0);
	}

	//------------------------------------------------------------------------
	// Loop through all entries in 'Players'
	//------------------------------------------------------------------------
	for (i = 0; i < Players.Count(); i++) {
		DebugString("Player %d, Name: %s, ID %d\n", i, Players[i]->Name, Players[i]->Player.ID);

		//.....................................................................
		// Make sure the name matches before creating the connection
		//.....................................................................
		if (!stricmp(Players[i]->Name,
			Houses[Players[i]->Player.ID]->IniName)) {

			if (stricmp(Players[i]->Name, MasterPlayerName) == 0) {
				MasterPlayerID = Players[i]->Player.ID;
			}

			Houses[Players[i]->Player.ID]->SquadID = Players[i]->Player.SquadID;

			unsigned int ip = ntohl(Session.Players[i]->Address.Get_IP());

			DebugString("House[%d] IP = %X  Clan=%d\n",Players[i]->Player.ID, ip, Players[i]->Player.SquadID);

			Houses[Players[i]->Player.ID]->IPAddress = ip;
			Houses[Players[i]->Player.ID]->LostConnection = false;

			// To avoid connecting to myself, skip the 1st entry.
			if (i > 0) {
				Ipx.Create_Connection((int)Players[i]->Player.ID, Players[i]->Name,
					&(Players[i]->Address) );
				Players[i]->Player.ProcessTime = -1;
			}
		} else {
			return(0);
		}
	}

	Reset_Network_Timing(Frame >= 0 ? static_cast<unsigned int>(Frame) : 0u);

	DebugString("Leaving Create_Connections\n");

	return(1);

}	// end of Create_Connections


/***************************************************************************
 * SessionClass::Am_I_Master -- tells if the local system is the "master"  *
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
 *   11/29/1995 BRR : Created.                                             *
 *=========================================================================*/
bool SessionClass::Am_I_Master(void)
{
	return(PlayerPtr != NULL && PlayerPtr->HeapID == Master_Player_ID());

}	// end of Am_I_Master


/// <summary>
/// The game speed after the commands that are still waiting to be executed.
/// </summary>
int SessionClass::Pending_Game_Speed(void) const
{
	int speed = Options.GameSpeed;
	if (PlayerPtr != NULL) {
		for (EventClass const & event : DoList) {
			if (!event.IsExecuted && event.Type == EventClass::GAMESPEED && event.ID == PlayerPtr->HeapID) {
				speed = event.Data.General.Value;
			}
		}
	}
	for (EventClass const & event : OutList) {
		if (event.Type == EventClass::GAMESPEED) {
			speed = event.Data.General.Value;
		}
	}
	return(speed);
}


/// <summary>
/// The ID of the player's house, or -1 if there is none. Another player can become the master
/// during the game.
/// </summary>
int SessionClass::Master_Player_ID(void) const
{
	if (CommProtocol == COMM_PROTOCOL_MULTI_E_COMP && NetworkTimingPolicyOwner >= 0) {
		for (int index = 0; index < Houses.Count(); index++) {
			HouseClass const * house = Houses[index];
			if (house != NULL && house->HeapID == NetworkTimingPolicyOwner && house->IsHuman
				&& Is_Network_Timing_Player_Active(house->HeapID)) {
				return(house->HeapID);
			}
		}

		for (int index = 0; index < Houses.Count(); index++) {
			HouseClass const * house = Houses[index];
			if (house != NULL && house->IsHuman && Is_Network_Timing_Player_Active(house->HeapID)) {
				return(house->HeapID);
			}
		}
		return(-1);
	}

	int lowest = -1;
	for (int index = 0; index < Players.Count(); index++) {
		if (Players[index] == NULL) {
			continue;
		}
		int house = Players[index]->Player.ID;
		if (MasterPlayerID >= 0 && house == MasterPlayerID) {
			return(MasterPlayerID);
		}
		if (house >= 0 && (lowest < 0 || house < lowest)) {
			lowest = house;
		}
	}
	return(lowest);
}


/// <summary>
/// Makes the local player the master and tells the other players.
/// </summary>
void SessionClass::Announce_Master(void)
{
	if (Players.Count() == 0) {
		return;
	}

	Adopt_Master(Players[0]->Player.ID, Players[0]->Name);

	GlobalPacketType packet;
	NetGlobal::Initialize_Packet(packet, NET_HOST_ANNOUNCE);
	std::snprintf(packet.Name, sizeof(packet.Name), "%s", Players[0]->Name);

	for (int index = 1; index < Players.Count(); index++) {
		Ipx.Send_Global_Message(&packet, sizeof(packet), 1, &Players[index]->Address);
		Ipx.Service();
	}
}


void SessionClass::Adopt_Master(int house, char const * name)
{
	MasterPlayerID = house;
	std::snprintf(MasterPlayerName, sizeof(MasterPlayerName), "%s", name != NULL ? name : "");
}


bool SessionClass::Is_Network_Timing_Player_Active(int id) const
{
	return(id >= 0 && id < static_cast<int>(NetTiming::MAX_TIMING_PLAYERS) && NetworkTimingReports.Is_Player_Active(id));
}


void SessionClass::Reset_Network_Timing(unsigned int frame)
{
	if (CommProtocol == COMM_PROTOCOL_MULTI_E_COMP) {
		NetTiming::TimingSettings const initial = NetTiming::Settings_For_Rung(NetTiming::INITIAL_TIMING_RUNG);
		FrameSendRate = initial.FrameSendRate;
		MaxAhead = initial.MaxAhead;
		MaxMaxAhead = MaxAhead;
	}
	NetworkTimingReports.Reset();
	WaitedOn.Reset();
	NetworkTimingPolicy.Reset(frame);
	PendingNetworkTiming.reset();
	NetworkTimingPolicyOwner = -1;

	for (int i = 0; i < Players.Count(); i++) {
		int const id = Players[i] != NULL ? Players[i]->Player.ID : -1;
		if (id >= 0 && id < static_cast<int>(NetTiming::MAX_TIMING_PLAYERS)) {
			NetworkTimingReports.Set_Player_Active(id, true, frame);
		}
	}
	Prepare_Network_Timing_Master(Master_Player_ID(), frame);
}


bool SessionClass::Record_Network_Report(int id, unsigned int process_milliseconds, unsigned int round_trip_milliseconds, unsigned int stall_milliseconds,
	unsigned int frame)
{
	std::optional<NetTiming::Milliseconds> round_trip;
	if (round_trip_milliseconds != EventClass::NETWORK_RTT_UNAVAILABLE) {
		round_trip = round_trip_milliseconds;
	}
	if (!NetworkTimingReports.Record_Report(id, process_milliseconds, round_trip, frame, stall_milliseconds)) {
		return(false);
	}

	for (int i = 0; i < Players.Count(); i++) {
		if (Players[i] != NULL && Players[i]->Player.ID == id) {
			Players[i]->Player.ProcessTime = process_milliseconds;
			break;
		}
	}
	return(true);
}


void SessionClass::Remove_Network_Timing_Player(int id, unsigned int frame)
{
	if (Is_Network_Timing_Player_Active(id)) {
		NetworkTimingReports.Set_Player_Active(id, false, frame);
		Prepare_Network_Timing_Master(Master_Player_ID(), frame);
	}
}


/// <summary>
/// Records that a player lost the connection to another one. The player is only removed from the
/// match if more than half of the others have reported it.
/// </summary>
void SessionClass::Report_Departure(HouseClass const * reporter, HouseClass * departed, int frame)
{
	DepartureReports[House_Slot(departed)].Set(reporter);

	// Without the removed player, fewer reports can be enough for the others, so check them again.
	bool removed = true;
	while (removed) {
		removed = false;
		for (int i = 0; i < Houses.Count(); i++) {
			HouseClass * target = Houses[i];
			if (target == NULL || RemovedPlayers[target] || !DepartureReports[House_Slot(target)].Any()) {
				continue;
			}

			HouseSet reporters;
			for (int j = 0; j < Houses.Count(); j++) {
				HouseClass const * house = Houses[j];
				if (house != NULL && house != target && house->Is_Human_Player() && !RemovedPlayers[house]) {
					reporters.Set(house);
				}
			}

			int const reports = (DepartureReports[House_Slot(target)] & reporters).Count();
			if (2 * reports <= reporters.Count()) {
				continue;
			}

			DebugString("Removing player %d at frame %d\n", target->HeapID, ::Frame);
			RemovedPlayers.Set(target);
			DepartureReports[House_Slot(target)].Clear();
			SaveManager.Disable_Multiplayer_Saving();
			Remove_Network_Timing_Player(target->HeapID, frame >= 0 ? static_cast<unsigned int>(frame) : 0u);
			if (!target->IsObserver) {
				if ((Type == GAME_INTERNET && WestwoodOnline_Tournament) || !Options.AITakeover) {
					target->Flag_To_Die();
				} else {
					target->AI_Takeover();
				}
			}
			removed = true;
		}
	}
}


void SessionClass::Reset_Departures(void)
{
	DepartureReports.fill(HouseSet());
	RemovedPlayers.Clear();
}


NetTiming::TimingCensus SessionClass::Network_Timing_Census(unsigned int frame)
{
	return(NetworkTimingReports.Inspect(frame));
}


NetTiming::TimingEvaluation SessionClass::Evaluate_Network_Timing(NetTiming::TimingCensus const & census, unsigned int target_fps, unsigned int frame)
{
	return(NetworkTimingPolicy.Evaluate(census, target_fps, frame));
}


NetTiming::TimingSettings SessionClass::Network_Timing_Target(void) const
{
	return(PendingNetworkTiming ? PendingNetworkTiming->Timing.Plan.Settings : NetTiming::TimingSettings{FrameSendRate, MaxAhead});
}


// A new master continues with the current timing settings.
void SessionClass::Prepare_Network_Timing_Master(int master_id, unsigned int frame)
{
	if (master_id == NetworkTimingPolicyOwner) {
		return;
	}
	if (NetworkTimingPolicyOwner >= 0 && master_id >= 0) {
		NetworkTimingPolicy.Reset_From(Network_Timing_Target(), frame);
	}
	NetworkTimingPolicyOwner = master_id;
}


void SessionClass::Apply_Network_Response_Time(unsigned int max_ahead, unsigned int event_frame)
{
	PendingNetworkTiming.reset();
	MaxAhead = max_ahead;
	MaxMaxAhead = std::max(MaxMaxAhead, static_cast<int>(MaxAhead));
	if (CommProtocol == COMM_PROTOCOL_MULTI_E_COMP) {
		NetworkTimingPolicy.Reset_From({FrameSendRate, MaxAhead}, event_frame);
	}
}


NetTiming::ScheduleResult SessionClass::Schedule_Network_Timing(NetTiming::TimingSettings settings, unsigned int desired_frame_rate, unsigned int event_frame)
{
	if (desired_frame_rate == 0 || desired_frame_rate > 60 || !NetTiming::Timing_Settings_Are_Valid(settings)) {
		return(NetTiming::ScheduleResult::Rejected);
	}

	NetTiming::TimingSettings const current{FrameSendRate, MaxAhead};
	if (!NetTiming::Timing_Transition_Source_Is_Valid(current)) {
		return(NetTiming::ScheduleResult::Rejected);
	}

	if (PendingNetworkTiming && settings == PendingNetworkTiming->Timing.Plan.Settings) {
		PendingNetworkTiming->DesiredFrameRate = desired_frame_rate;
		if (PendingNetworkTiming->Timing.Activated) {
			DesiredFrameRate = desired_frame_rate;
		}
		return(NetTiming::ScheduleResult::Staged);
	}

	std::optional<NetTiming::StagedTimingUpdate> const staged = NetTiming::Stage_Timing_Update(current, settings, event_frame);
	if (!staged) {
		return(NetTiming::ScheduleResult::Rejected);
	}
	if (staged->Deferred) {
		NetworkTimingTransition transition;
		transition.Timing.Plan = *staged;
		transition.DesiredFrameRate = desired_frame_rate;
		// The send rate changes now. Advance_Network_Timing reduces MaxAhead step by step.
		if (staged->ActivationFrame == event_frame) {
			std::optional<std::uint32_t> const first_send_boundary = NetTiming::Next_Send_Boundary(event_frame, settings.FrameSendRate);
			if (!first_send_boundary) {
				return(NetTiming::ScheduleResult::Rejected);
			}
			transition.Timing.Activated = true;
			transition.Timing.LastStepFrame = *first_send_boundary;
			DesiredFrameRate = desired_frame_rate;
			FrameSendRate = settings.FrameSendRate;
			MaxAhead = staged->InitialMaxAhead;
			MaxMaxAhead = std::max(MaxMaxAhead, static_cast<int>(MaxAhead));
			PendingNetworkTiming = transition;
			return(NetTiming::ScheduleResult::Applied);
		}
		PendingNetworkTiming = transition;
		return(NetTiming::ScheduleResult::Staged);
	}

	PendingNetworkTiming.reset();
	DesiredFrameRate = desired_frame_rate;
	FrameSendRate = settings.FrameSendRate;
	MaxAhead = settings.MaxAhead;
	MaxMaxAhead = std::max(MaxMaxAhead, static_cast<int>(MaxAhead));
	return(NetTiming::ScheduleResult::Applied);
}


/// <summary>
/// Call this every frame. Returns true if the settings have changed.
/// </summary>
bool SessionClass::Advance_Network_Timing(unsigned int frame)
{
	if (!PendingNetworkTiming) {
		return(false);
	}

	NetworkTimingTransition & transition = *PendingNetworkTiming;
	bool const was_activated = transition.Timing.Activated;
	std::optional<NetTiming::TimingTransitionAdvance> const advance = NetTiming::Advance_Timing_Transition(
		transition.Timing, {FrameSendRate, MaxAhead}, frame);
	if (!advance || !advance->Changed) {
		return(false);
	}

	if (!was_activated && transition.Timing.Activated) {
		DesiredFrameRate = transition.DesiredFrameRate;
	}
	FrameSendRate = advance->Settings.FrameSendRate;
	MaxAhead = advance->Settings.MaxAhead;
	MaxMaxAhead = std::max(MaxMaxAhead, static_cast<int>(MaxAhead));
	if (advance->Complete) {
		PendingNetworkTiming.reset();
	}
	return(true);
}


/***************************************************************************
 * SessionClass::Read_MultiPlayer_Settings -- reads settings INI           *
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
 *   02/14/1995 BR : Created.                                              *
 *=========================================================================*/
void SessionClass::Read_MultiPlayer_Settings(void)
{
	Rule->Do_HouseTypes(*RuleINI);

	// Get the player's last-used Handle
	ConfigINI.Get_String("MultiPlayer", "Handle", Fetch_String(TXT_NONAME), Handle, sizeof(Handle));

	// Get the player's last-used Color
	PrefColor = ConfigINI.Get_Int("MultiPlayer", "Color", 0);

	if (!Session.IsWDT) {
		int previous = House;
		House = (int)ConfigINI.Get_HousesType("MultiPlayer", "Side", (HousesType)House);
		if (Spawn_House_Waypoint((HousesType)House) != -1) {
			House = previous;
		}
	}

	TrapCheckHeap = ConfigINI.Get_Int("MultiPlayer", "CheckHeap", 0);
}


bool SessionClass::Log_To_File(FILE *out)
{
	int i;

	if (Session.Options.ScenarioIndex < 0) {
		fprintf(out, "BOGUS scenario index!?!\n");
		Session.Options.ScenarioIndex = 0;
	}

	fprintf(out, "Scenario = %s\n", Session.Scenarios[Session.Options.ScenarioIndex]->Description());
	fprintf(out, "Handle = %s\n", Handle);

	for (i = 0; i < NumPlayers; i++) {
		fprintf(out, "Player Addr[%d] = %s\n", i, Session.Players[i]->Address.As_String());
	}
	fprintf(out, "\n");

	fprintf(out, "Address = %s\n\n", Session.HostAddress.As_String());
	fprintf(out,"MaxAhead = %d\n", MaxAhead);
	fprintf(out,"ConnTimeout = %d\n", ConnTimeout);
	fprintf(out,"ReconnectTimeout = %d\n", ReconnectTimeout);
	fprintf(out,"LoadGame = %d\n", LoadGame);
	fprintf(out,"PrefColor = %d\n", PrefColor);
	fprintf(out,"ColorIdx = %d\n", ColorIdx);
	fprintf(out,"House = %d\n", House);
	fprintf(out,"NumPlayers = %d\n", NumPlayers);
	fprintf(out,"Options.Bases = %d\n", Options.Bases);
	fprintf(out,"Options.Credits = %d\n", Options.Credits);
	fprintf(out,"Options.BridgeDestruction = %d\n", Options.BridgeDestruction);
	fprintf(out,"Options.Goodies = %d\n", Options.Goodies);
	fprintf(out,"Options.Ghosts = %d\n", Options.Ghosts);
	fprintf(out,"Options.UnitCount = %d\n", Options.UnitCount);
	fprintf(out,"Options.AIPlayers = %d\n", Options.AIPlayers);
	fprintf(out,"Options.AIDifficulty = %d\n", Options.AIDifficulty);
	fprintf(out,"Options.CoachMode = %d\n", Options.CoachMode);
	fprintf(out,"Options.AITakeover = %d\n", Options.AITakeover);
	fprintf(out,"Options.BuildOffAlly = %d\n", Options.BuildOffAlly);
	fprintf(out,"Options.AutoDeployMCV = %d\n", Options.AutoDeployMCV);
	fprintf(out,"Options.AttackNeutralUnits = %d\n", Options.AttackNeutralUnits);
	fprintf(out,"Options.ScrapMetal = %d\n", Options.ScrapMetal);
	fprintf(out,"Options.SharedControl = %d\n", Options.SharedControl);
	fprintf(out,"ObiWan = %d\n", ObiWan);
	fprintf(out,"AIOnly = %d\n", AIOnly);

	if (Session.Type == GAME_IPX) {
		fprintf(out, "Type = IPX\n");
	} else if (Session.Type == GAME_INTERNET) {
		fprintf(out, "Type = INTERNET\n");
	} else {
		fprintf(out, "Type = !!Unknown!!\n");
	}

	return(true);
}


/***************************************************************************
 * SessionClass::Write_MultiPlayer_Settings -- writes settings INI         *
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
 *   02/14/1995 BR : Created.                                              *
 *=========================================================================*/
void SessionClass::Write_MultiPlayer_Settings(void)
{
	CDFileClass file(DeploymentConfig.SettingsFile.c_str());
	{
		// Save the player's last-used Handle & Color
		ConfigINI.Put_Int("MultiPlayer", "Color", (int)PrefColor);
		ConfigINI.Put_HousesType("MultiPlayer", "Side", (HousesType)House);
		ConfigINI.Put_String("MultiPlayer", "Handle", Handle);

		// Write the INI data out to a file.
		ConfigINI.Save(file, false);
	}
}

/***************************************************************************
 * SessionClass::Read_Scenario_Descriptions -- reads scen. descriptions    *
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
 *   02/14/1995 BR : Created.                                              *
 *   09/10/1996 JLB : Searches using different method.                     *
 *=========================================================================*/
void SessionClass::Read_Scenario_Descriptions(void)
{
	INIClass ini;
	char name_buffer[64];

	// Clear the scenario description lists
	for (int index = 0; index < Scenarios.Count(); index++) {
		delete Scenarios[index];
	}
	Scenarios.Clear();

	/*
	**	Fetch the main multiplayer scenario packet data.
	*/
	CCFileClass file("MISSIONS.PKT");
	if (file.Is_Available()) {
		ini.Load(file);
		int count = ini.Entry_Count("MultiMaps");
//DebugString( "Found %i missions in Missions.pkt\n", count );
		for (int index = 0; index < count; index++) {
			if (ini.Get_String("MultiMaps", ini.Get_Entry("MultiMaps", index), "", name_buffer, sizeof(name_buffer))) {
				Scenarios.Add(new MultiMission(ini, name_buffer));
			}
		}
/*		//	ajw Copy file for viewing.
		CCFileClass fileCopy( "msns_pkt.txt" );
		file.Seek( 0, SEEK_SET );
		long lSize = file.Size();
		char * pData = new char[ lSize + 1 ];
		file.Read( pData, lSize );
		fileCopy.Write( pData, lSize );
		fileCopy.Close();
*/	}

	/*
	**	Fetch any scenario packet lists and apply them first.
	*/
	for (AddonType addon = ADDON_COUNT; addon > ADDON_BASE_GAME; --addon) {
		if (Addon_Enabled(addon) == true) {
			sprintf(name_buffer, "MULTI%02d.PKT", addon);
			file.Close();
			file.Set_Name(name_buffer);
			if (CCFileClass(name_buffer).Is_Available()) {
				ini.Clear();
				ini.Load(file);

				int count = ini.Entry_Count("MultiMaps");
				for (int index = 0; index < count; index++) {
					if (ini.Get_String("MultiMaps", ini.Get_Entry("MultiMaps", index), "", name_buffer, sizeof(name_buffer))) {
						Scenarios.Add(new MultiMission(ini, name_buffer));
					}
				}
			}
		}
	}

	for (std::string const & name : Search_Files("*.PKT")) {
		if (stricmp(name.c_str(), "MISSIONS.PKT")) {
			file.Close();
			file.Set_Name(name.c_str());
			ini.Clear();
			ini.Load(file);

			int count = ini.Entry_Count("MultiMaps");
			for (int index = 0; index < count; index++) {
				if (ini.Get_String("MultiMaps", ini.Get_Entry("MultiMaps", index), "", name_buffer, sizeof(name_buffer))) {
					Scenarios.Add(new MultiMission(ini, name_buffer));
				}
			}
		}
	}

	ini.Clear();
	file.Close();


	/*
	**	Scan the current directory for any loose .MPR files and build the appropriate entries
	**	into the scenario list list
	*/
	char digest_buffer[32];

	for (std::string const & file_name : Search_Files("*.MPR")) {
		file.Set_Name(file_name.c_str());
		ini.Load(file);

		ini.Get_String("Basic", "Name", "No Name", name_buffer, sizeof(name_buffer) );
		ini.Get_String("Digest", "1", "No Digest", digest_buffer, sizeof(digest_buffer) );
		Scenarios.Add(new MultiMission(file_name.c_str(), name_buffer, digest_buffer,ini.Get_Bool("Basic", "Official", false)));
	}

	Options.ScenarioIndex = 0;
}


/***************************************************************************
 * SessionClass::Free_Scenario_Descriptions -- frees scen. descriptions    *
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
 *   06/05/1995 BRR : Created.                                             *
 *=========================================================================*/
void SessionClass::Free_Scenario_Descriptions(void)
{
	//------------------------------------------------------------------------
	// Clear the scenario descriptions & filenames
	//------------------------------------------------------------------------
	for (int index = 0; index < Scenarios.Count(); index++) {
		delete Scenarios[index];
	}
	Scenarios.Clear();
//	Filenum.Clear();

}	/* end of Free_Scenario_Descriptions */


// The colors of the lobby, as numbers for ColorSchemes. Each color has two schemes there, so the
// index of a scheme is 2 * color + 1.
static int const ColorChoiceEntries[MAX_MPLAYER_COLORS] = { 1, 10, 23, 36, 13, 27, 19, 16 };


int SessionClass::Color_Count(void) const
{
	if (Launch::Is_Active()) {
		return(ColorSchemes.Count() / 2);
	}
	return(MAX_MPLAYER_COLORS);
}


int SessionClass::Color_Choice(int choice) const
{
	if (Launch::Is_Active()) {
		return(ColorChoiceEntries[choice]);
	}
	return(choice);
}


int SessionClass::Color_Index_To_Scheme(int id) const
{
	if (Launch::Is_Active()) {
		return((2 * id) + 1);
	}

	if (id >= 0 && id < MAX_MPLAYER_COLORS) {
		return((2 * ColorChoiceEntries[id]) + 1);
	}
	return(id);
}


/// <summary>
/// In a quick match, the name is hidden. The result is then text such as "Player 1".
/// </summary>
std::string SessionClass::Shown_Name(int house, char const * name) const
{
	if (!QuickMatch) {
		return(name != NULL ? name : "");
	}

	char shown[MPLAYER_NAME_MAX];
	std::snprintf(shown, sizeof(shown), Fetch_String(TXT_PLAYER_NUMBER), house + 1);
	return(shown);
}


std::string SessionClass::Shown_Name(HouseClass const * house) const
{
	return(Shown_Name(house->HeapID, house->IniName));
}


/// <summary>
/// Returns the players in an order that is the same on all computers. Players always starts with
/// the local player.
/// </summary>
std::vector<NodeNameType *> SessionClass::Humans_In_House_Order(void) const
{
	std::vector<NodeNameType *> humans;
	int const local = LocalPlayer;
	for (int seat = 0; seat < Players.Count(); seat++) {
		int const index = (local == -1) ? seat : (seat == local ? 0 : (seat < local ? seat + 1 : seat));
		humans.push_back(Players[index]);
	}

	if (local == -1) {
		std::stable_sort(humans.begin(), humans.end(), [](NodeNameType const * a, NodeNameType const * b) {
			return(a->Player.Color < b->Player.Color);
		});
	}
	return(humans);
}


std::string SessionClass::Shown_Seat_Name(NodeNameType const * node) const
{
	std::vector<NodeNameType *> const humans = Humans_In_House_Order();
	int const house = int(std::find(humans.begin(), humans.end(), node) - humans.begin());
	return(Shown_Name(house, node->Name));
}


/***************************************************************************
 * SessionClass::Compute_Unique_ID -- computes unique local ID number      *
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
 *   12/07/1995 BRR : Created.                                             *
 *=========================================================================*/
unsigned int SessionClass::Compute_Unique_ID(void)
{
//	time_t tm;
	unsigned int id;
//	struct diskfree_t dtable;
	char *path;
	unsigned i;

	//------------------------------------------------------------------------
	// Start with the seconds since Jan 1, 1970 (system local time)
	//------------------------------------------------------------------------
//	time(&tm);
//	id = (unsigned long)tm;
	id = timeGetTime();

	//------------------------------------------------------------------------
	// Now add in the free space on the hard drive
	//------------------------------------------------------------------------
	unsigned int space_available = Disk_Space_Available();
	Add_CRC(&id, space_available);

	//------------------------------------------------------------------------
	// Add in every byte in the user's path environment variable
	//------------------------------------------------------------------------
	path = getenv("PATH");
	if (path) {
		for (i = 0; i < strlen(path); i++) {
			Add_CRC(&id, (unsigned int)path[i]);
		}
	}

	return(id);
}	// end of Compute_Unique_ID


MultiMission::MultiMission(INIClass const & ini, char const * name)
{
	char buffer[128];
	char *token;

	assert(name != NULL);

	ScenarioDescription[0] = '\0';
	Digest[0] = '\0';
	Set_Digest(NULL);
	IsOfficial = true;
	MinPlayers = 2;
	MaxPlayers = 4;

	if (name != NULL) {

		strcpy(Filename, name);
		strcat(Filename, ".MAP");

		ini.Get_String(name, "Description", "", ScenarioDescription, sizeof(ScenarioDescription));
		MinPlayers = ini.Get_Int(name, "MinPlayers", MinPlayers);
		MaxPlayers = ini.Get_Int(name, "MaxPlayers", MaxPlayers);

		CCFileClass file(Filename);

		if (!file.Is_Available()) {
			DebugString("Unable to locate scenario %s - No digest info will be loaded\n", Filename);
		}else{
			if (!file.Open()) {
				return;
			}
			char digestbuf[128];

			// The digest is in the last 100 bytes of the file.
			file.Seek(-((int)sizeof(digestbuf) - 28), SEEK_END);
			memset(digestbuf, 0, sizeof(digestbuf));
			file.Read(digestbuf, sizeof(digestbuf) - 28);
			file.Close();

			char *digest = strstr(digestbuf, "[Digest]");

			if (digest != NULL) {
				CCINIClass mapini;
				BufferStraw straw(digestbuf, sizeof(digestbuf) - 28);
				mapini.Load(straw, false, false);
				mapini.Get_String("Digest", "1", NULL, digestbuf, sizeof(digestbuf));
				Set_Digest(digestbuf);
			}
		}
	}
}


MultiMission::MultiMission(char const * filename, char const * description, char const * digest, bool official)
{
	Set_Filename(filename);
	Set_Description(description);
	Set_Digest(digest);
	Set_Official(official);
	MinPlayers = 2;
	MaxPlayers = 4;

	CCFileClass file(filename);

	if (file.Is_Available() == true) {
		char buffer[256];

		CCINIClass ccini;
		ccini.Load(file, false, false);
		ccini.Get_String( "Multiplay", "Description", "", buffer, sizeof(buffer));

		if (strlen(buffer) != 0) {
			Set_Description(buffer);
		}

		MinPlayers = ccini.Get_Int("Multiplay", "MinPlayers", MinPlayers);
		MaxPlayers = ccini.Get_Int("Multiplay", "MaxPlayers", MaxPlayers);
	}
}


void MultiMission::Set_Description(char const * description)
{
	if (description != NULL) {
		strncpy(ScenarioDescription, description, ARRAY_SIZE(ScenarioDescription));
		ScenarioDescription[ARRAY_SIZE(ScenarioDescription) - 1] = '\0';
	} else {
		strcpy(ScenarioDescription, "No Description");
	}
}


void MultiMission::Set_Filename(char const * filename)
{
	if (filename != NULL) {
		strncpy(Filename, filename, ARRAY_SIZE(Filename));
		Filename[ARRAY_SIZE(Filename) - 1] = '\0';
	} else {
		strcpy(Filename, "No File Name");
	}
}


void MultiMission::Set_Digest(char const * digest)
{
	if (digest != NULL) {
		strncpy(Digest, digest, ARRAY_SIZE(Digest));
		Digest[ARRAY_SIZE(Digest) - 1] = '\0';
	} else {
		strcpy(Digest, "No Digest");
	}
}


void MultiMission::Set_Official(bool official)
{
	IsOfficial = official;
}


void SessionClass::Update_Progress(int percent)
{
	if (Debug_Map) return;

	int new_percent = percent;
	if (Scen->IsRandom) {
		// The map generator continues with 100 to 199.
		new_percent = new_percent / 2;
	}

	if (Progress.Get_Current_Progress(0) * 100.0 < new_percent) {
		Progress.Set_Progress_Percent(0, new_percent);
	}

	if ( Players.Count() == 1 ) return;

	CDTimerClass<SystemTimerClass> timer = 4 * TIMER_SECOND;

	switch (Type) {
		case GAME_IPX:
		case GAME_INTERNET: {
				GlobalPacketType prog_packet;
				memset((void *)&prog_packet, 0, sizeof(prog_packet));

				prog_packet.Command = NET_PROGRESS_REPORT;
				prog_packet.Progress.Percent = std::clamp(int(100.0 * Progress.Get_Current_Progress(0)), 0, 100);

				// The last report must arrive, so request an acknowledgment.
				if (prog_packet.Progress.Percent < 99.95) {
					Ipx.Send_Global_Message(&prog_packet, sizeof(prog_packet), 0, NULL);
				}else{
					for (int p=1 ; p<Session.Players.Count() ; p++) {
						Ipx.Send_Global_Message(&prog_packet, sizeof(prog_packet), 1, &Session.Players[p]->Address);
					}
				}

				Call_Back();

				// Wait up to 4 seconds until most packets are sent.
				while (Ipx.Global_Num_Send() > 5 && timer > 0) {
					std::this_thread::sleep_for(std::chrono::milliseconds(20));
					Windows_Message_Handler();
					Call_Back();
				}
			}
			break;

		default:
			break;
	}

	Call_Back();
}


void SessionClass::Init_Fixed_Alliances(void)
{
	HouseClass *hptr;
	int i;
	int j;

	SquadAlliances = false;

	if (Type != GAME_INTERNET) {
		return;
	}

	Scen->Special.IsAllianceFixed = false;

	char * names1 = WestwoodOnline_Clan1_Players;
	char * names2 = WestwoodOnline_Clan2_Players;

	DebugString("Squad 1 = %s\n", names1);
	DebugString("Squad 2 = %s\n", names2);

	if (strlen(names1) == 0 || strlen(names2) == 0) {
		return;
	}

	DynamicVectorClass<HouseClass *> squad1;
	DynamicVectorClass<HouseClass *> squad2;

	char * buffer = new char [std::max(strlen(names1), strlen(names2)) + 32];

	// Find the players of both clans.
	strcpy(buffer, names1);
	char * token = strtok(buffer, ",");

	while (token != NULL && *token != '\0') {
		for (i = 0; i < Houses.Count(); i++) {
			hptr = Houses[i];
			if (hptr->IsHuman && (_stricmp(hptr->IniName, token) == 0)) {
				squad1.Add(hptr);
			}
		}
		token = strtok(NULL, ",");
	}

	strcpy(buffer, names2);
	token = strtok(buffer, ",");

	while (token != NULL && *token != '\0') {
		for (i = 0; i < Houses.Count(); i++) {
			hptr = Houses[i];
			if (hptr->IsHuman && (_stricmp(hptr->IniName, token) == 0)) {
				squad2.Add(hptr);
			}
		}
		token = strtok(NULL, ",");
	}

	// Make the players of each clan allies.
	if (squad1.Count() > 1) {
		for (i = 0; i<squad1.Count(); i++) {
			for (j = 0; j < squad1.Count(); j++) {
				if (squad1[i]->HeapID != squad1[j]->HeapID) {
					squad1[i]->Make_Ally(squad1[j]);
				}
			}
		}
	}

	if (squad2.Count() > 1) {
		for (i = 0; i<squad2.Count(); i++) {
			for (j = 0; j < squad2.Count(); j++) {
				if (squad2[i]->HeapID != squad2[j]->HeapID) {
					squad2[i]->Make_Ally(squad2[j]);
				}
			}
		}
	}

	delete [] buffer;

	SquadAlliances = true;
	Scen->Special.IsAllianceFixed = true;
}


bool GameOptionsType::Save(SaveStreamClass & stream)
{

	Serialize(stream);
	return(!stream.Was_Error());
}


bool GameOptionsType::Load(SaveStreamClass & stream)
{

	stream.Set_Context("GameOptionsType");
	Serialize(stream);
	ScenarioIndex = -1;
	return(!stream.Was_Error());
}


void GameOptionsType::Serialize(SaveStreamClass & stream)
{
	stream.Serialize(ScenarioIndex);
	stream.Serialize(Bases);
	stream.Serialize(Credits);
	stream.Serialize(BridgeDestruction);
	stream.Serialize(Goodies);
	stream.Serialize(ShortGame);
	stream.Serialize(GameSpeed);
	stream.Serialize(CrapEngineers);
	stream.Serialize(Ghosts);
	stream.Serialize(UnitCount);
	stream.Serialize(AIPlayers);
	stream.Serialize(AIDifficulty);
	stream.Serialize(AlliesAllowed);
	stream.Serialize(HarvTruce);
	stream.Serialize(CTF);
	stream.Serialize(FogOfWar);
	stream.Serialize(MCVRedeploy);
	stream.Serialize(CoachMode);
	stream.Serialize(AITakeover);
	stream.Serialize(BuildOffAlly);
	stream.Serialize(AutoDeployMCV);
	stream.Serialize(AttackNeutralUnits);
	stream.Serialize(ScrapMetal);
	stream.Serialize(SharedControl);
	stream.Serialize(PlayMovies);
	stream.Serialize(ScenarioDescription);
}

/************************** end of session.cpp *****************************/
