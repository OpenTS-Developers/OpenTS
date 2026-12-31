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

/* $Header: /counterstrike/SESSION.H 4     3/10/97 6:23p Steve_tall $ */
/***************************************************************************
 **   C O N F I D E N T I A L --- W E S T W O O D    S T U D I O S        **
 *                                                                         *
 *                 Project Name : Command & Conquer                        *
 *                                                                         *
 *                    File Name : SESSION.H                                *
 *                                                                         *
 *                   Programmer : Bill R. Randolph                         *
 *                                                                         *
 *                   Start Date : 11/30/95                                 *
 *                                                                         *
 *                  Last Update : November 30, 1995 [BRR]                  *
 *                                                                         *
 * The purpose of this class is to contain those variables & routines      *
 * specifically related to a multiplayer game.                             *
 *                                                                         *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#pragma once

#include "ccfile.h"
#include "connect.h"
#include "event.h"
#include "house.h" // needed for HOUSE_NAME_MAX
#include "ipxaddr.h"
#include "msglist.h"
#include "nettiming.h"
#include "special.h"
#include "sun.h" // needed for MAX_PLAYERS
#include "typelist.h"
#include "version.h"
#include "win.h"

#include <cstring>

#include "chat.hh"
#include "dialog.hh"
#include "diff.hh"

#include <array>
#include <optional>
#include <string>
#include <vector>

//---------------------------------------------------------------------------
// Forward declarations
//---------------------------------------------------------------------------
class AircraftClass;
class AnimClass;
class BuildingClass;
class BulletClass;
class InfantryClass;
class UnitClass;
class CellClass;
class INIClass;
class SaveStreamClass;

//---------------------------------------------------------------------------
// Defines
//---------------------------------------------------------------------------
//...........................................................................
// Various limiting values
//...........................................................................
#define	MPLAYER_BUILD_LEVEL_MAX		10		// max build level in multiplay
#define	MAX_MPLAYER_COLORS			8		// max # of colors

//...........................................................................
// Max sizes of packets we want to send
// The IPX packet's size is IPX's max size (546), rounded down to accommodate
// the max number of events possible.
//...........................................................................
#define	MAX_IPX_PACKET_SIZE			(((546 - sizeof(CommHeaderType)) / \
												sizeof(EventClass) ) * sizeof(EventClass))
// Sets the size of the blocks in file transfers, so all players need the same value.
#define	MAX_SERIAL_PACKET_SIZE		256

//...........................................................................
// Max length of player names fields; attempt to use the constant for the
// HouseClass, if it's been defined; otherwise, define it myself.
//...........................................................................
#ifdef HOUSE_NAME_MAX
#define	MPLAYER_NAME_MAX			HOUSE_NAME_MAX
#else
#define	MPLAYER_NAME_MAX			12		// max length of a player's name
#endif

//...........................................................................
// Values to control the multiplayer score screen
//...........................................................................
#define	MAX_MULTI_NAMES	8		// max # names (rows) on the score screen
#define	MAX_MULTI_GAMES	4		// max # games (columns) on the score screen

//...........................................................................
// Min value for MaxAhead; only applies for COMM_PROTOCOL_MULTI_E_COMP.
//...........................................................................
#define NETWORK_MIN_MAX_AHEAD		2

//...........................................................................
// Send period (in frames) for COMM_PROTOCOL_MULTI_E_COMP and above
//...........................................................................
#define DEFAULT_FRAME_SEND_RATE		3

//---------------------------------------------------------------------------
// Enums
//---------------------------------------------------------------------------
//...........................................................................
// Types of games; used to tell which protocol we're using
//...........................................................................
enum GameType {
	GAME_NORMAL,									// not multiplayer
	GAME_MODEM,										// Unused, but saved games contain these numbers.
	GAME_NULL_MODEM,								// Unused.
	GAME_IPX,										// IPX Network game
	GAME_INTERNET,									// Internet H2H
	GAME_SKIRMISH,									// 1 plr vs. AI's
	GAME_WDT,										// World Domination Tour game
};

//...........................................................................
// Commands sent over the network Global Channel
//...........................................................................
enum NetCommandType {
	NET_QUERY_GAME,				// Hey, what games are out there?
	NET_ANSWER_GAME,			// Yo, Here's my game's name!
	NET_QUERY_PLAYER,			// Hey, what players are in this game?
	NET_ANSWER_PLAYER,			// Yo, I'm in that game!
	NET_CHAT_ANNOUNCE,			// I'm at the chat screen
	NET_CHAT_REQUEST,			// Respond with a CHAT_ANNOUNCE, please.
	NET_QUERY_JOIN,				// Hey guys, can I play too?
	NET_CONFIRM_JOIN,			// Well, OK, if you really want to.
	NET_REJECT_JOIN,			// No, you can't join; sorry, dude.
	NET_GAME_OPTIONS,			// Hey, dudes, here's some new game options
	NET_SIGN_OFF,				// Bogus, dudes, my boss is coming; I'm outta here!
	NET_GO,						// OK, jump into the game loop!
	NET_MESSAGE,				// Here's a message
	NET_PING,					// I'm pinging you to take a time measurement
	NET_LOADGAME,				// start a game by loading a saved game
	NET_PROGRESS_REPORT,		//
	NET_REQ_SCENARIO,			// Reqest that host sends the scenario file to the other players.
	NET_FILE_INFO,				// Info about the file that is going to be transferred
	NET_FILE_CHUNK,				// A chunk of scenario
	NET_READY_TO_GO,			// Sent in response to a 'GO' command
	NET_NO_SCENARIO,			// Scenario isnt available on remote machine so we cant play
	NET_FILE_INFO_ACK,			//
	NET_PUB_GAMEOPT,			//
	NET_PRIV_GAMEOPT,			//
	NET_PREVIEW_MODE,			//
	NET_PREVIEW_ACK,			//
	NET_REQ_PREVIEW,			//
	NET_PROPOSE_KICK,			//
	NET_MOVIE_SKIP,				// The fullscreen movie that the sender is watching, and if they want to skip it
	NET_HOST_ANNOUNCE,			// Tells the others who the host is, for games from a launch file.
	NET_DESYNC_HEARTBEAT,		// Sent every second while the out-of-sync dialog is open.
	NET_DESYNC_CONTINUE,		// The master continues without the players who are out of sync.
	NET_LOAD_GAME,				// The saved game that everybody has to load.
};

//---------------------------------------------------------------------------
// Structures
//---------------------------------------------------------------------------
//...........................................................................
// An entry on the score screen is defined by this structure
//...........................................................................
struct MPlayerScoreType {
	char Name[MPLAYER_NAME_MAX];

	int Scheme;

	int Wins;

	int Lost[MAX_MULTI_GAMES];
	int Kills[MAX_MULTI_GAMES];	// -1 if the player didn't take part.

	int Built[MAX_MULTI_GAMES];

	int Score[MAX_MULTI_GAMES];
};

#pragma pack(1)
//...........................................................................
// This is a "node", used for the lists of available games & players.  The
// 'Game' structure is used for games; the 'Player' structure for players.
//...........................................................................
struct NodeNameType {
	char Name[MPLAYER_NAME_MAX];		// player or game name
		IPXAddressClass Address;
	union {
		struct {
			unsigned char IsOpen;		// is the game open?
			unsigned char Addon;
			unsigned int LastTime;		// last time we heard from this guy
		} Game;
		struct {
			int House;					// "ActLike" House of this player
			int Color;					// Color of this player
			int ID;						// Actual House of this player
			int ProcessTime;			// Length of time to process players main loop
			int Status;					//
			int SquadID;				//
			int SpawnChoice;			// Waypoint, or -1 for a random one.
			int Handicap;				// DiffType of an AI player, or -1 for the difficulty of the match.
			unsigned AlliesMask;		// One bit per player ID.
			bool IsObserver;
		} Player;
		struct {
			unsigned int LastTime;		// last time we heard from this guy
			unsigned char LastChance;	// we're about to remove him from the list
			int Color;					// chat player's color
		} Chat;
	};

	NodeNameType(void)
	{
		memset(this, 0, sizeof(*this));
		Player.SpawnChoice = -1;
		Player.Handicap = -1;

		// The default is a broadcast address, not zeros.
		Address = IPXAddressClass();
	}
};


//...........................................................................
//...........................................................................
#define MAX_SEND_FILE_PACKET_SIZE MAX_SERIAL_PACKET_SIZE - 64
struct RemoteFileTransferType {
	NetCommandType	Command;                        // Enum defined above. Should be a file transfer enum.
	unsigned short 	BlockNumber;                    // Index position of this file chunk in the file
	unsigned short		BlockLength;                // Length of data in the RawData buffer

	unsigned char 		RawData	[546 - 64 - 3];
};


// With this length, GlobalPacketType is as large as a packet can be in a CnCNet tunnel.
#define MAX_GAMEOPT_LENGTH	923


//...........................................................................
// Packet sent over the network Global Channel
//...........................................................................
struct GlobalPacketType {
	NetCommandType Command;						// One of the enum's defined above
	char Name[MPLAYER_NAME_MAX];				// Player or Game Name
	union {
		struct {
			unsigned int IsOpen		: 1;		// 1 = game is open for joining
			unsigned int IsFirestorm : 1;		//
		} GameInfo;
		struct {
			int House;							// player's House
			int Color;							// player's color
			unsigned int NameCRC;				// CRC of player's game's name
			unsigned int MinVersion;			// game's min supported version
			unsigned int MaxVersion;			// game's max supported version
			int CheatCheck;						// Unique ID of "rules.ini" file.
			int AICheatCheck;					// Unique ID of "ai.ini" file.
			int ArtCheatCheck;					// Unique ID of "art.ini" file.
			unsigned int BuildNumber;
		} PlayerInfo;
		struct {
			unsigned int FileLength;			// Length of scenario file to expect from host.
			char ShortFileName[13];				// Name of scenario file to expect from host
			unsigned char FileDigest[32];		// Digest of scenario file to expect from host
												// ajw - This is not necessarily null-terminated.
		} ScenarioInfo;
		struct {
			char Buf[MAX_MESSAGE_LENGTH];		// inter-user message
			int Color;							// color of sender of message
			unsigned int NameCRC;				// CRC of sender's Game Name
			ChatScopeType Scope;
			unsigned char Salt[16];	// Unused. Always 0.
		} Message;
		struct {
			int OneWay;							// one-way response time
		} ResponseTime;
		struct {
			int Why;							// why were we rejected from the game?
		} Reject;
		struct {
			unsigned int ID;   // unique ID for this chat node
			int Color;          // my color
		} Chat;

		struct {
			int Percent;
		} Progress;

		struct {
			unsigned int KickeeID;
			unsigned int KickerID;
		} Kick;

		struct {
			unsigned int Movie;	// Checksum of the file name.
			unsigned int Instance;
			unsigned int Vote;
		} MovieSkip;

		struct {
			char Buf[MAX_GAMEOPT_LENGTH];
			int Color;
			unsigned int NameCRC;
		} Options;

		struct {
			unsigned short Slot;
		} LoadGame;
	};
};
#pragma pack()

/*
**	This is the identifier for a multiplayer mission. This can be used to
**	identify the filename of the mission as well as display the mission in a
**	mission selection list.
*/
class MultiMission
{
	public:
		MultiMission(INIClass const & ini, char const * filename = NULL);
		MultiMission(const char * filename = NULL, char const * description = NULL, char const *digest = NULL, bool official = true);

		void Set_Description(char const * description);
		void Set_Filename(char const * filename);
		void Set_Digest(char const * digest);
		void Set_Official(bool official);
		char const * Description(void) const {return(ScenarioDescription);}
		char const * Get_Filename(void) const {return(Filename);}
		char const * Get_Digest(void) const {return(Digest);}
		bool Get_Official(void) { return(IsOfficial); }

	private:
		char ScenarioDescription[DESCRIP_MAX];
		char Filename[_MAX_PATH];
		char Digest[32];
		bool IsOfficial;

		// Read from the map, but nothing uses them.
		int MinPlayers;
		int MaxPlayers;
};


struct GameOptionsType {
	int 		ScenarioIndex;		//Used on host machine only as index into scenario list
	bool 		Bases;
	int 		Credits;
	bool		BridgeDestruction;
	bool 		Goodies;
	bool		ShortGame;			// Players lose when they have no buildings and no MCV.
	int			GameSpeed;
	bool		CrapEngineers;		// Engineers only capture buildings at red health.
	bool 		Ghosts;
	int 		UnitCount;
	int 		AIPlayers;			// # of AI players allowed to be built
	DiffType	AIDifficulty;
	bool		AlliesAllowed;		// Players can form and break alliances.
	bool		HarvTruce;			// Harvesters can't be damaged.
	bool		CTF;				// Capture the flag.
	bool		FogOfWar;
	bool		MCVRedeploy;		// Construction Yards can undeploy.
	bool		CoachMode;			// Defeated players don't see the whole map.
	bool		AITakeover;			// If a player leaves, the AI continues.
	bool		BuildOffAlly;		// Players can build next to the buildings of allies.
	bool		AutoDeployMCV;
	bool		AttackNeutralUnits;
	bool		ScrapMetal;
	bool		SharedControl;
	bool		PlayMovies;
	char		ScenarioDescription [DESCRIP_MAX];	//Used on client machines only

	bool Save(SaveStreamClass & stream);
	bool Load(SaveStreamClass & stream);

	void Serialize(SaveStreamClass & stream);
};

struct MPStatsType {
	char Name[64];		// Empty if the entry isn't used.
	int MaxRoundTrip;	// In milliseconds.
	int Resends;
	int Lost;
	int PercentLost;
	int MaxAvgRoundTrip;	// The highest average so far, in milliseconds.
	int FrameSyncStalls;	// How often the game waited for the frame number of this player.
	int CommandCountStalls;	// How often it waited for the commands of this player.
	IPXAddressClass Address;
};

//---------------------------------------------------------------------------
// Class Definition
//---------------------------------------------------------------------------
class SessionClass
{
	//------------------------------------------------------------------------
	// Public interface
	//------------------------------------------------------------------------
	public:
		struct NetworkTimingTransition
		{
			NetTiming::TimingTransitionState Timing;
			unsigned int DesiredFrameRate = 30;
		};

		//.....................................................................
		// Constructor/Destructor
		//.....................................................................
		SessionClass(void);
		~SessionClass(void);

		//.....................................................................
		// Initialization
		//.....................................................................
		void One_Time(void);
		void Init(void);

		//.....................................................................
		// Reads/writes to the INI file
		//.....................................................................
		void Read_MultiPlayer_Settings (void);
		void Write_MultiPlayer_Settings (void);
		void Read_Scenario_Descriptions (void);
		void Free_Scenario_Descriptions(void);

		//.....................................................................
		// Utility functions
		//.....................................................................
		int Create_Connections(void);
		bool Am_I_Master(void);
		int Host_Player_ID(void) const;
		int Timing_Master_ID(void) const;
		void Announce_Master(void);
		void Adopt_Master(int house, char const * name);
		bool Is_Network_Timing_Player_Active(int id) const;
		void Reset_Network_Timing(unsigned int frame);
		bool Record_Network_Report(int id, unsigned int process_milliseconds, unsigned int round_trip_milliseconds, unsigned int stall_milliseconds,
			unsigned int frame);
		void Remove_Network_Timing_Player(int id, unsigned int frame);
		void Report_Departure(HouseClass const * reporter, HouseClass * departed, int frame);
		bool Is_Player_Removed(HouseClass const * house) const {return(RemovedPlayers[house]);}
		void Reset_Departures(void);
		bool Is_Network_Game(void) const {return(Type == GAME_IPX || Type == GAME_INTERNET);}
		bool Is_Connected(void) const;
		bool Is_Replay(void) const;
		int Pending_Game_Speed(void) const;
		NetTiming::TimingCensus Network_Timing_Census(unsigned int frame);
		NetTiming::TimingEvaluation Evaluate_Network_Timing(NetTiming::TimingCensus const & census, unsigned int target_fps, unsigned int frame);
		NetTiming::TimingSettings Network_Timing_Target(void) const;
		void Prepare_Network_Timing_Master(int master_id, unsigned int frame);
		void Apply_Network_Response_Time(unsigned int max_ahead, unsigned int event_frame);
		NetTiming::ScheduleResult Schedule_Network_Timing(NetTiming::TimingSettings settings, unsigned int desired_frame_rate, unsigned int event_frame);
		bool Advance_Network_Timing(unsigned int frame);
		unsigned int Compute_Unique_ID(void);
		void Update_Progress(int percent);
		void Init_Fixed_Alliances(void);
		int Color_Count(void) const;
		int Color_Choice(int choice) const;
		int Color_Index_To_Scheme(int id) const;
		std::string Shown_Name(int house, char const * name) const;
		std::string Shown_Name(HouseClass const * house) const;
		std::vector<NodeNameType *> Humans_In_House_Order(void) const;
		std::string Shown_Seat_Name(NodeNameType const * node) const;

		//.....................................................................
		// File I/O
		//.....................................................................

		//.....................................................................
		// Debugging / Sync Bugs
		//.....................................................................
		bool Log_To_File(FILE *out);

		//---------------------------------------------------------------------
		// Public Data
		//---------------------------------------------------------------------
		//.....................................................................
		// The type of session being played
		//.....................................................................
		GameType Type;
		bool IsWDT;
		int WDTTerritory;

		//.....................................................................
		// The current communications protocol
		//.....................................................................
		CommProtocolType CommProtocol;

		//.....................................................................
		// Game options
		//.....................................................................
		GameOptionsType Options;

		//.....................................................................
		// Unique workstation ID, for detecting my own packets
		//.....................................................................
		unsigned int UniqueID;

		//.....................................................................
		// Player's local options
		//.....................................................................
		char Handle[MPLAYER_NAME_MAX];      // player name
		int PrefColor;                      // preferred color index
		int ColorIdx;                       // actual color index
		int House;                          // GDI / NOD
		int ObiWan;                         // 1 = player can see all
		bool AIOnly;                        // All human players are observers.
		int Solo;                           // 1 = player can play alone

		DiffType CampaignDifficulty;
		DiffType CampaignCDifficulty;

		HousesType PlayerHouse;	// The country of the local player.

		//.....................................................................
		// Max allowable # of players & actual # of (human) players
		//.....................................................................
		int MaxPlayers;
		int NumPlayers;

		//.....................................................................
		// Frame-sync'ing timing variables
		// 'MaxAhead' is the number of frames ahead of this one to execute
		// a given packet.  It's set by the RESPONSE_TIME event.
		// 'FrameSendRate' is the # frames between data packets
		//.....................................................................
		unsigned int MaxAhead;
		unsigned int FrameSendRate;
		NetTiming::TimingReportCensus NetworkTimingReports;

		std::array<HouseSet, HOUSE_MAX> DepartureReports;	// For each player, who has reported that they left.
		HouseSet RemovedPlayers;
		NetTiming::BalancedTimingPolicy NetworkTimingPolicy;
		std::optional<NetworkTimingTransition> PendingNetworkTiming;
		int NetworkTimingPolicyOwner;

		int ConnTimeout;		// In ticks. How long a player can load without any progress.
		int ReconnectTimeout;	// In ticks. How long the game waits for a player.

		int			DesiredFrameRate;

		// The time for a frame. ProcessTimer and ProcessTicks are in milliseconds, despite the
		// names.
		int			ProcessTimer;
		int			ProcessTicks;
		int			ProcessFrames;
		// The longest single wait for other players, in ticks, in this report interval and the one
		// before.
		int			WorstStallTicks;
		int			PreviousWorstStallTicks;
		NetTiming::WaitLedger WaitedOn;

		int			MaxMaxAhead;	// The highest MaxAhead of this match. Only for reports.

		MPStatsType ConnectionStats[MAX_PLAYERS];

		// The host. The ID is -1 until it is known.
		char MasterPlayerName[MPLAYER_NAME_MAX + 1];
		int MasterPlayerID;

		bool ShowInternetDebug;

		//.....................................................................
		// This flag is set when we've loaded a multiplayer game.
		//.....................................................................
		int LoadGame;

		//.....................................................................
		// This flag is set when the modem game saves the game due to a lost
		// connection.
		//.....................................................................
		int EmergencySave;

		bool SquadAlliances;	// The alliances come from the clans and can't be changed.

		bool SawGameCompletion;

		bool OutOfSync;

		unsigned int PlayingAgainstVersion;		// Negotiated version number

		//.....................................................................
		// List of scenarios & their file numbers
		//.....................................................................
		DynamicVectorClass<MultiMission *> Scenarios;

		char ScenarioFileName[_MAX_FNAME+_MAX_EXT+2];	//File name of scenario to load

		char ScenarioDigest [32+2];						//Digest of scenario to load
		unsigned int ScenarioFileLength;
		bool ScenarioIsOfficial;

		char ScenarioRequests[MAX_PLAYERS];		//Which players requested scenario files
		int  RequestCount;
		IPXAddressClass	HostAddress;

		DynamicVectorClass<GlobalPacketType *> KickProposals;

		int KickVoteCount[MAX_PLAYERS];	// Votes against each player.

		int KickVoteWho[MAX_PLAYERS][MAX_PLAYERS];	// The IDs of the players who voted against each player.

		//.....................................................................
		// This is the multiplayer messaging system
		//.....................................................................
		MessageListClass Messages;
		IPXAddressClass MessageAddress;
		ChatScopeType MessageScope;
		int MessageTarget;	// The player for a private message, or -1.
		char LastMessage[MAX_MESSAGE_LENGTH];

		//.....................................................................
		// This is the multiplayer scorekeeping system
		//.....................................................................
		MPlayerScoreType Score[MAX_MULTI_NAMES];
		int GamesPlayed;		// # games played this run
		int NumScores;			// # active entries in MPlayerScore
		int Winner;				// index of winner of last game
		int CurGame;			// index of current game being played

		//.....................................................................
		// Static arrays
		//.....................................................................
		static char Descriptions[100][40];
		static int CountMin[2];
		static int CountMax[2];
		static char const * GlobalPacketNames[];

		//.....................................................................
		//.....................................................................
		bool NetStealth;                                // makes us invisible
		bool NetOpen;                                   // 1 = game is open for joining
		bool SkipScoreScreen;
		bool QuickMatch;	// Player names are hidden.
		int LocalPlayer;	// Index among all players of the launch request, or -1 without one.
		char LoadScreen[_MAX_PATH];
		int LoadScreenX;
		int LoadScreenY;
		char DifficultyName[32];
		char GameName[MPLAYER_NAME_MAX];                // game's name
		GlobalPacketType GPacket;                       // global packet
		int GPacketlen;                                 // global packet length
		IPXAddressClass GAddress;                       // address of sender
		unsigned short GProductID;                      // product ID of sender
		char MetaPacket[MAX_IPX_PACKET_SIZE];           // packet building buffer
		int MetaSize;                                   // size of MetaPacket
		DynamicVectorClass <NodeNameType *> Games;      // list of games
		DynamicVectorClass <NodeNameType *> Players;    // list of players
		DynamicVectorClass <NodeNameType *> Chat;       // list of chat nodes

		DynamicVectorClass <NodeNameType *> Computers;	// AI players.
		int Suspended;									// Unused.

		// Frames, and 0 except in internet games. Only for the debug display.
		int PlayerLatency[MAX_PLAYERS];

		int LatencyFudge;	// Only appears in reports.

		//.....................................................................
		// For finding Sync Bugs
		//.....................................................................
		int TrapCheckHeap;
		int ForceDesyncFrame;	// For testing. The checksum is changed in this frame, or never if this is -1.
};

extern SessionClass Session;

/*************************** end of session.h ******************************/
