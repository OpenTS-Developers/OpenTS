/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/


#include "launch/launchini.h"

#include "dbgprint.h"
#include "ini.h"
#include "launch/gamelaunch.h"
#include "launch/launchmessages.h"
#include "utf8.h"

#include "diff.hh"

#include <algorithm>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <iterator>
#include <utility>
#include <variant>
#include <vector>


namespace {

using Launch::Fault;
using Launch::Is_Address;
using Launch::Is_Tunnel_Number;

char const * const SETTINGS = "Settings";


std::string Read_Text(INIClass const & ini, char const * section, char const * entry, std::string const & fallback)
{
	std::string text = ini.Get_String(section, entry);
	return(text.empty() ? fallback : text);
}


int Clamp_Timeout(int ticks)
{
	return(std::clamp(ticks, Launch::INIConfig::TIMEOUT_MIN, Launch::INIConfig::TIMEOUT_MAX));
}


int Read_Slot_Int(INIClass const & ini, char const * section, int slot, int fallback)
{
	std::string entry = "Multi" + std::to_string(slot + 1);
	return(ini.Get_Int(section, entry.c_str(), fallback));
}


std::string Seat_Section(int position)
{
	return(position == 0 ? SETTINGS : "Other" + std::to_string(position));
}


void Log_Handicaps(Launch::INIConfig const & config)
{
	for (int index = config.HumanCount; index < Launch::INIConfig::SLOT_COUNT; index++) {
		Launch::INIConfig::SlotType const & seat = config.Slots[index];
		if (seat.Occupancy != Launch::INIConfig::OccupancyType::Computer) {
			continue;
		}

		int played = Launch::INIConfig::Playable_Handicap(seat.Handicap);
		if (played != seat.Handicap) {
			DebugString("[Launch] Seat %d asked for difficulty %d and is played at %d.\n", index + 1, seat.Handicap, played);
		}
	}
}


// If the key is missing, this returns true and doesn't change choice.
bool Read_Choice(INIClass const & ini, char const * section, char const * key, char const * const * names, int count, int & choice, std::string & fault)
{
	char value[64];
	if (ini.Get_String(section, key, "", value, sizeof(value)) == 0) {
		return(true);
	}

	for (int index = 0; index < count; index++) {
		if (stricmp(value, names[index]) == 0) {
			choice = index;
			return(true);
		}
	}

	return(Launch::Fault(fault, "[%s] %s=%s is not one of the values it accepts.", section, key, value));
}


void Read_Listed_Players(INIClass const & ini, std::string const & name, Launch::Message::Picture & picture, std::optional<Launch::INIConfig> & players)
{
	Launch::INIConfig listed;
	listed.File = name;
	listed.Read_INI(ini);

	Launch::Message::Request request;
	listed.To_Request(request);
	if (Launch::Message::Play * play = std::get_if<Launch::Message::Play>(&request.Verb)) {
		// 0 means that the file has no seed.
		if (listed.Seed == 0) {
			play->Game.Seed.reset();
		}

		picture.Game = std::move(play->Game);
		picture.ViewPlayer = play->Session.LocalPlayer;
	}
	players = std::move(listed);
}

}


void Launch::INIConfig::Read_Slots(INIClass const & ini)
{
	std::array<SlotType, SLOT_COUNT> staging;

	for (int index = 0; index < SLOT_COUNT; index++) {
		std::string section = Seat_Section(index);

		SlotType & slot = staging[index];
		slot.FilePosition = index;
		if (ini.Section_Present(section.c_str())) {
			slot.Occupancy = OccupancyType::Human;
			// The order depends on the name, so use it as the game stores it.
			std::string name = Read_Text(ini, section.c_str(), "Name", "");
			slot.Name = name.substr(0, UTF8::Boundary_Before(name.c_str(), HOUSE_NAME_MAX - 1));
			slot.Color = ini.Get_Int(section.c_str(), "Color", -1);
			slot.Country = ini.Get_Int(section.c_str(), "Side", -1);
			slot.Address = Read_Text(ini, section.c_str(), "Ip", slot.Address);
			slot.Port = ini.Get_Int(section.c_str(), "Port", 0);
		} else {
			slot.Color = Read_Slot_Int(ini, "HouseColors", index, -1);
			slot.Country = Read_Slot_Int(ini, "HouseCountries", index, -1);
			slot.Handicap = Read_Slot_Int(ini, "HouseHandicaps", index, -1);
		}
	}

	std::vector<int> humans;
	std::vector<int> rest;
	for (int index = 0; index < SLOT_COUNT; index++) {
		(staging[index].Occupancy == OccupancyType::Human ? humans : rest).push_back(index);
	}
	// Each player has their own section first, but the order has to be the same for all.
	std::stable_sort(humans.begin(), humans.end(), [&staging](int left, int right) {
		if (staging[left].Color != staging[right].Color) {
			return(staging[left].Color < staging[right].Color);
		}
		return(_stricmp(staging[left].Name.c_str(), staging[right].Name.c_str()) < 0);
	});

	HumanCount = (int)humans.size();
	LocalSlot = 0;

	// Players first, then the AI.
	int filled = 0;
	for (int index : humans) {
		// [Settings] is the local player.
		if (index == 0) {
			LocalSlot = filled;
		}
		Slots[filled++] = staging[index];
	}

	for (int index : rest) {
		SlotType & slot = Slots[filled];
		slot = staging[index];
		slot.Occupancy = (filled - HumanCount) < AIPlayers ? OccupancyType::Computer : OccupancyType::Empty;
		filled++;
	}

	static char const * const _ordinals[SLOT_COUNT] = {
		"HouseAllyOne", "HouseAllyTwo", "HouseAllyThree", "HouseAllyFour",
		"HouseAllyFive", "HouseAllySix", "HouseAllySeven", "HouseAllyEight"
	};

	// In these sections, Multi1 is the first player after sorting.
	for (int index = 0; index < SLOT_COUNT; index++) {
		SlotType & slot = Slots[index];

		std::string entry = "Multi" + std::to_string(index + 1);
		slot.IsSpectator = ini.Get_Bool("IsSpectator", entry.c_str(), false);
		slot.StartingPosition = Read_Slot_Int(ini, "SpawnLocations", index, -1);

		if (slot.StartingPosition < -1 || slot.StartingPosition >= SLOT_COUNT) {
			slot.StartingPosition = -1;
		}

		std::string section = "Multi" + std::to_string(index + 1) + "_Alliances";
		if (!ini.Section_Present(section.c_str())) {
			continue;
		}

		for (int ally = 0; ally < SLOT_COUNT; ally++) {
			slot.Alliances[ally] = ini.Get_Int(section.c_str(), _ordinals[ally], -1);
		}
	}
}


/// <summary>
/// For a saved game, this is Resume, even in multiplayer.
/// </summary>
Launch::INIConfig::LaunchType Launch::INIConfig::Launch_Type(void) const
{
	if (LoadSaveGame) {
		return(LaunchType::Resume);
	}
	if (IsCampaign) {
		return(LaunchType::Campaign);
	}
	if (HumanCount > 1) {
		return(LaunchType::Multiplayer);
	}
	return(LaunchType::Skirmish);
}


/// <summary>
/// Clients can use easier levels than the game has. They become DIFF_HARD, the easiest AI. -1 means
/// that AIDifficulty is used.
/// </summary>
int Launch::INIConfig::Playable_Handicap(int asked)
{
	if (asked < 0) {
		return(-1);
	}
	if (asked > DIFF_HARD) {
		return(DIFF_HARD);
	}
	return(asked);
}


/// <summary>
/// If this is empty, the game chooses the name.
/// </summary>
std::string Launch::INIConfig::Computer_Name(SlotType const & slot) const
{
	// The difficulty of a house is reversed: with DIFF_EASY, the house has it easy.
	static char const * const _ai_names[DIFF_COUNT] = { "Hard AI", "Medium AI", "Easy AI" };

	if (!AINamesByDifficulty) {
		return(std::string());
	}

	int played = Playable_Handicap(slot.Handicap);
	if (played < 0) {
		played = DIFF_COUNT - 1 - AIDifficulty;
	}
	return(_ai_names[std::clamp(played, 0, DIFF_COUNT - 1)]);
}


void Launch::INIConfig::To_Session(Launch::Message::Session & session) const
{
	session.LocalPlayer = Launch_Type() == LaunchType::Campaign ? 0u : std::uint32_t(LocalSlot);
	session.Host = IsHost;

	session.AutosaveInterval = std::uint32_t(std::max(AutoSaveInterval, 0));
	session.NextCampaignAutosave = std::uint32_t(std::max(NextCampaignAutoSave, 0));
	session.NextSkirmishAutosave = std::uint32_t(std::max(NextSkirmishAutoSave, 0));

	session.SkipScoreScreen = SkipScoreScreen;
	session.WriteStatistics = WriteStatistics;
	session.GameId = std::uint32_t(GameID);
	session.MapHash = MapHash;
	session.MapName = MapName;
	session.DifficultyName = DifficultyName;
	session.LoadScreen.Image = CustomLoadScreen;

	if (CustomLoadScreenX != 0 || CustomLoadScreenY != 0) {
		session.LoadScreen.X = CustomLoadScreenX;
		session.LoadScreen.Y = CustomLoadScreenY;
	}
}


void Launch::INIConfig::To_Network(Launch::Message::Network & network) const
{
	bool const tunnel = TunnelPort != 0;
	if (tunnel) {
		network.Port = TunnelId;
		network.Tunnel.emplace();
		network.Tunnel->Address = TunnelAddress;
		network.Tunnel->Port = std::uint32_t(TunnelPort);
	} else {
		network.Port = ListenPort;
	}

	for (int index = 0; index < HumanCount; index++) {
		if (index == LocalSlot) {
			continue;
		}
		Launch::Message::Peer peer;
		peer.Player = std::uint32_t(index);
		peer.Address = tunnel ? std::string() : Slots[index].Address;
		peer.Port = Slots[index].Port;
		network.Peers.push_back(std::move(peer));
	}

	// 16 milliseconds per tick.
	network.ConnectTimeout = std::uint32_t(Clamp_Timeout(ConnTimeout)) * 16;
	network.ReconnectTimeout = std::uint32_t(Clamp_Timeout(ReconnectTimeout)) * 16;
}


/// <summary>
/// Only use the request if Is_Launchable returns true. A load request always gets the players and
/// the network, because only the save shows if they are needed.
/// </summary>
void Launch::INIConfig::To_Request(Launch::Message::Request & request) const
{
	request = Launch::Message::Request();
	request.Version = Launch::REQUEST_VERSION;

	if (!ReplayFile.empty()) {
		request.Verb.emplace<Launch::Message::Replay>().File = ReplayFile;
		return;
	}

	LaunchType const type = Launch_Type();
	if (type == LaunchType::Resume) {
		Launch::Message::Load load;
		load.Save = SaveGameName;
		To_Session(load.Session);
		load.GameSpeed = GameSpeed;
		load.Anonymous = QuickMatch;

		if (HumanCount > 0) {
			for (int index = 0; index < HumanCount; index++) {
				SlotType const & slot = Slots[index];
				Launch::Message::Player player;
				player.Name = (slot.Name.empty() && HumanCount == 1) ? "Player" : slot.Name;
				player.Human = true;
				player.Observer = slot.IsSpectator;
				player.Country = slot.Country;
				player.Color = slot.Color;
				player.Start = slot.StartingPosition;
				load.Players.push_back(std::move(player));
			}
			To_Network(load.Network.emplace());
		}

		request.Verb = std::move(load);
		return;
	}

	Launch::Game game;
	game.Anonymous = QuickMatch;

	// Without a seed, a random one is used.
	if (type == LaunchType::Multiplayer || Seed != 0) {
		game.Seed = std::uint32_t(Seed);
	}

	Launch::Game::OptionsType & options = game.Options;
	options.AlliesAllowed = AlliesAllowed;
	options.AttackNeutralUnits = AttackNeutralUnits;
	options.AutoDeployMCV = AutoDeployMCV;
	options.Bases = Bases;
	options.BridgeDestruction = BridgeDestroy;
	options.BuildOffAlly = BuildOffAlly;
	options.CoachMode = CoachMode;
	options.Crates = Crates;
	options.FogOfWar = FogOfWar;
	options.HarvesterTruce = HarvesterTruce;
	options.MCVRedeploy = MCVRedeploy;
	options.MultiEngineer = MultiEngineer;
	options.PlayMovies = PlayMoviesInMultiplayer;
	options.ScrapMetal = ScrapMetal;
	options.SharedControl = SharedControl;
	options.ShortGame = ShortGame;
	options.SurrenderOnDisconnect = AutoSurrender;
	options.AIDifficulty = AIDifficulty;
	options.Credits = Credits;
	options.TechLevel = TechLevel;
	options.UnitCount = UnitCount;
	options.Firestorm = Firestorm;
	options.GameSpeed = GameSpeed;
	options.Campaign = CampaignID;
	options.CampaignPlayerDifficulty = CampaignDifficulty;
	options.CampaignComputerDifficulty = CampaignCDifficulty;

	if (type == LaunchType::Campaign) {
		game.Kind = Launch::GameKind::CAMPAIGN;
		for (int index = 0; index < GLOBAL_FLAG_COUNT; index++) {
			if (GlobalFlags[index]) {
				game.GlobalFlags.push_back(index);
			}
		}

		Launch::Game::PlayerType player;
		player.Human = true;
		player.Name = HumanCount > 0 ? Slots[LocalSlot].Name : std::string();
		if (player.Name.empty()) {
			player.Name = "Player";
		}
		game.Players.push_back(std::move(player));
	} else {
		game.Kind = type == LaunchType::Multiplayer ? Launch::GameKind::MULTIPLAYER : Launch::GameKind::SKIRMISH;

		// The empty slots are at the end.
		int occupied = 0;
		while (occupied < SLOT_COUNT && Slots[occupied].Occupancy != OccupancyType::Empty) {
			occupied++;
		}

		for (int index = 0; index < occupied; index++) {
			SlotType const & slot = Slots[index];

			Launch::Game::PlayerType player;
			player.Human = slot.Occupancy == OccupancyType::Human;
			player.Observer = player.Human && slot.IsSpectator;
			player.Country = slot.Country;
			player.Color = slot.Color;
			player.Start = slot.StartingPosition;

			if (player.Human) {
				player.Name = (slot.Name.empty() && type == LaunchType::Skirmish) ? "Player" : slot.Name;
			} else {
				player.Name = Computer_Name(slot);
				int level = Playable_Handicap(slot.Handicap);
				if (level >= 0) {
					player.AILevel = level;
				}
			}

			if (!player.Observer) {
				// Skip alliances with observers and with the player itself.
				for (int ally : slot.Alliances) {
					if (ally < 0 || ally == index) {
						continue;
					}
					if (ally < occupied && Slots[ally].Occupancy == OccupancyType::Human && Slots[ally].IsSpectator) {
						continue;
					}
					player.Allies.push_back(ally);
				}
				std::sort(player.Allies.begin(), player.Allies.end());
				player.Allies.erase(std::unique(player.Allies.begin(), player.Allies.end()), player.Allies.end());
			}

			game.Players.push_back(std::move(player));
		}
	}

	Launch::Message::Play play;
	play.Game = game.To_Message();
	play.MapPath = ScenarioName;
	To_Session(play.Session);
	if (type == LaunchType::Multiplayer) {
		To_Network(play.Network.emplace());
	}
	play.Recording.Enabled = EnableReplayRecording;

	request.Verb = std::move(play);
}


/// <summary>
/// Only checks what To_Request would change without an error. The rest is checked when the game is
/// set up.
/// </summary>
bool Launch::INIConfig::Is_Launchable(std::string & fault) const
{
	// A replay has its own settings, so nothing else in the file is used.
	LaunchType const kind = Launch_Type();
	if (!ReplayFile.empty() || kind == LaunchType::Resume || kind == LaunchType::Campaign) {
		return(true);
	}

	int const free_seats = SLOT_COUNT - HumanCount;
	if (AIPlayers < 0 || AIPlayers > free_seats) {
		return(Fault(fault, "%s [Settings] AIPlayers: %d is outside 0 to %d, the free seats.", File.c_str(), AIPlayers, free_seats));
	}

	for (int index = 0; index < SLOT_COUNT; index++) {
		SlotType const & slot = Slots[index];
		if (slot.Occupancy == OccupancyType::Empty) {
			continue;
		}

		if (slot.Handicap < -1 || slot.Handicap > 6) {
			return(Fault(fault, "%s [HouseHandicaps] Multi%d: %d is outside -1 to 6.", File.c_str(), slot.FilePosition + 1, slot.Handicap));
		}

		for (int ally : slot.Alliances) {
			if (ally < -1) {
				return(Fault(fault, "%s [Multi%d_Alliances]: %d is not a seat; use 0 to %d, or -1 for none.", File.c_str(), index + 1, ally, SLOT_COUNT - 1));
			}
		}
	}

	return(true);
}


/// <summary>
/// Adds the file name, the section and the key to the error text.
/// </summary>
std::string Launch::INIConfig::Describe_Fault(Launch::FaultSite const & site, std::string const & text) const
{
	static constexpr struct { char const * Field; char const * Key; } _settings[] = {
		{ "seed", "Seed" },
		{ "map_path", "Scenario" },
		{ "save", "SaveGameName" },
		{ "game_speed", "GameSpeed" },
		{ "network.port", "Port" },
	};

	// All other options have the same name in both.
	static constexpr struct { char const * Option; char const * Key; } _renamed[] = {
		{ "BridgeDestruction", "BridgeDestroy" },
		{ "Campaign", "CampaignID" },
		{ "CampaignComputerDifficulty", "DifficultyModeComputer" },
		{ "CampaignPlayerDifficulty", "DifficultyModeHuman" },
		{ "PlayMovies", "PlayMoviesInMultiplayer" },
		{ "SurrenderOnDisconnect", "AutoSurrender" },
	};

	std::string where;
	if (site.Field.rfind("options.", 0) == 0) {
		std::string key = site.Field.substr(std::strlen("options."));
		for (auto const & renamed : _renamed) {
			if (key == renamed.Option) {
				key = renamed.Key;
			}
		}
		where = "[Settings] " + key;
	} else if (site.Field == "network.tunnel.address") {
		where = "[Tunnel] Ip";
	} else if (site.Field == "network.tunnel.port") {
		where = "[Tunnel] Port";
	} else if (site.Field == "global_flags") {
		where = "[GlobalFlags]";
	} else if (site.Player >= 0 && site.Player < SLOT_COUNT) {
		// In a campaign, the request only has one player.
		int const index = Launch_Type() == LaunchType::Campaign ? LocalSlot : site.Player;
		SlotType const & slot = Slots[index];
		bool const human = slot.Occupancy == OccupancyType::Human;
		std::string const section = "[" + Seat_Section(slot.FilePosition) + "] ";
		std::string const entry = " Multi" + std::to_string(slot.FilePosition + 1);
		std::string const slot_entry = "Multi" + std::to_string(index + 1);

		if (site.Field == "name") {
			where = section + "Name";
		} else if (site.Field == "country") {
			where = human ? section + "Side" : "[HouseCountries]" + entry;
		} else if (site.Field == "color") {
			where = human ? section + "Color" : "[HouseColors]" + entry;
		} else if (site.Field == "ai_level") {
			where = "[HouseHandicaps]" + entry;
		} else if (site.Field == "observer") {
			where = "[IsSpectator] " + slot_entry;
		} else if (site.Field == "start") {
			where = "[SpawnLocations] " + slot_entry;
		} else if (site.Field == "allies") {
			where = "[" + slot_entry + "_Alliances]";
		} else if (site.Field == "peer.port") {
			where = section + "Port";
		} else if (site.Field == "peer.address") {
			where = section + "Ip";
		}
	} else {
		for (auto const & setting : _settings) {
			if (site.Field == setting.Field) {
				where = std::string("[Settings] ") + setting.Key;
			}
		}
	}

	return(where.empty() ? File + ": " + text : File + " " + where + ": " + text);
}


/// <summary>
/// Missing keys use their default.
/// </summary>
void Launch::INIConfig::Read_INI(INIClass const & ini)
{
	IsCampaign = ini.Get_Bool(SETTINGS, "IsSinglePlayer", IsCampaign);
	IsHost = ini.Get_Bool(SETTINGS, "Host", IsHost);
	CampaignID = ini.Get_Int(SETTINGS, "CampaignID", CampaignID);

	ScenarioName = Read_Text(ini, SETTINGS, "Scenario", ScenarioName);
	MapName = Read_Text(ini, SETTINGS, "UIMapName", MapName);

	LoadSaveGame = ini.Get_Bool(SETTINGS, "LoadSaveGame", LoadSaveGame);

	// Saved games can only be loaded from their folder.
	SaveGameName = std::filesystem::path(Read_Text(ini, SETTINGS, "SaveGameName", SaveGameName)).filename().string();

	AutoSaveInterval = ini.Get_Int(SETTINGS, "AutoSaveGame", AutoSaveInterval);

	// The file counts from 1.
	NextCampaignAutoSave = ini.Get_Int(SETTINGS, "NextSPAutoSaveId", 1) - 1;
	NextSkirmishAutoSave = ini.Get_Int(SETTINGS, "NextSkirmishAutoSaveId", 1) - 1;

	Bases = ini.Get_Bool(SETTINGS, "Bases", Bases);
	Credits = ini.Get_Int(SETTINGS, "Credits", Credits);
	BridgeDestroy = ini.Get_Bool(SETTINGS, "BridgeDestroy", BridgeDestroy);
	Crates = ini.Get_Bool(SETTINGS, "Crates", Crates);
	ShortGame = ini.Get_Bool(SETTINGS, "ShortGame", ShortGame);
	BuildOffAlly = ini.Get_Bool(SETTINGS, "BuildOffAlly", BuildOffAlly);
	GameSpeed = ini.Get_Int(SETTINGS, "GameSpeed", GameSpeed);
	MultiEngineer = ini.Get_Bool(SETTINGS, "MultiEngineer", MultiEngineer);
	UnitCount = ini.Get_Int(SETTINGS, "UnitCount", UnitCount);
	AIPlayers = ini.Get_Int(SETTINGS, "AIPlayers", AIPlayers);
	AIDifficulty = ini.Get_Int(SETTINGS, "AIDifficulty", AIDifficulty);
	AlliesAllowed = ini.Get_Bool(SETTINGS, "AlliesAllowed", AlliesAllowed);
	HarvesterTruce = ini.Get_Bool(SETTINGS, "HarvesterTruce", HarvesterTruce);
	FogOfWar = ini.Get_Bool(SETTINGS, "FogOfWar", FogOfWar);
	MCVRedeploy = ini.Get_Bool(SETTINGS, "MCVRedeploy", MCVRedeploy);
	AutoDeployMCV = ini.Get_Bool(SETTINGS, "AutoDeployMCV", AutoDeployMCV);
	Seed = ini.Get_Int(SETTINGS, "Seed", Seed);
	TechLevel = ini.Get_Int(SETTINGS, "TechLevel", TechLevel);
	Firestorm = ini.Get_Bool(SETTINGS, "Firestorm", Firestorm);
	CampaignDifficulty = ini.Get_Int(SETTINGS, "DifficultyModeHuman", CampaignDifficulty);
	CampaignCDifficulty = ini.Get_Int(SETTINGS, "DifficultyModeComputer", CampaignCDifficulty);

	// With a tunnel, Port is the number of the player in the tunnel.
	TunnelId = ini.Get_Int(SETTINGS, "Port", TunnelId);
	ListenPort = ini.Get_Int(SETTINGS, "Port", ListenPort);
	TunnelAddress = Read_Text(ini, "Tunnel", "Ip", TunnelAddress);
	TunnelPort = ini.Get_Int("Tunnel", "Port", TunnelPort);

	ConnTimeout = Clamp_Timeout(ini.Get_Int(SETTINGS, "ConnTimeout", ConnTimeout));
	ReconnectTimeout = Clamp_Timeout(ini.Get_Int(SETTINGS, "ReconnectTimeout", ReconnectTimeout));

	QuickMatch = ini.Get_Bool(SETTINGS, "QuickMatch", QuickMatch);
	SkipScoreScreen = ini.Get_Bool(SETTINGS, "SkipScoreScreen", SkipScoreScreen);
	AINamesByDifficulty = ini.Get_Bool(SETTINGS, "DifficultyBasedAINames", AINamesByDifficulty);
	CoachMode = ini.Get_Bool(SETTINGS, "CoachMode", CoachMode);
	AutoSurrender = ini.Get_Bool(SETTINGS, "AutoSurrender", AutoSurrender);
	AttackNeutralUnits = ini.Get_Bool(SETTINGS, "AttackNeutralUnits", AttackNeutralUnits);
	ScrapMetal = ini.Get_Bool(SETTINGS, "ScrapMetal", ScrapMetal);
	SharedControl = ini.Get_Bool(SETTINGS, "SharedControl", SharedControl);
	PlayMoviesInMultiplayer = ini.Get_Bool(SETTINGS, "PlayMoviesInMultiplayer", PlayMoviesInMultiplayer);
	CustomLoadScreen = Read_Text(ini, SETTINGS, "CustomLoadScreen", CustomLoadScreen);
	DifficultyName = Read_Text(ini, SETTINGS, "DifficultyName", DifficultyName);

	WriteStatistics = ini.Get_Bool(SETTINGS, "WriteStatistics", WriteStatistics);
	EnableReplayRecording = ini.Get_Bool(SETTINGS, "EnableReplayRecording", EnableReplayRecording);
	ReplayFile = Read_Text(ini, SETTINGS, "ReplayFile", ReplayFile);
	GameID = ini.Get_Int(SETTINGS, "GameID", GameID);
	MapHash = Read_Text(ini, SETTINGS, "MapHash", MapHash);

	std::string position = Read_Text(ini, SETTINGS, "CustomLoadScreenPos", "");
	if (!position.empty()) {
		int x = 0;
		int y = 0;
		if (std::sscanf(position.c_str(), "%d,%d", &x, &y) == 2) {
			CustomLoadScreenX = x;
			CustomLoadScreenY = y;
		}
	}

	for (int index = 0; index < GLOBAL_FLAG_COUNT; index++) {
		std::string entry = "GlobalFlag" + std::to_string(index);
		GlobalFlags[index] = ini.Get_Bool("GlobalFlags", entry.c_str(), false);
	}

	Read_Slots(ini);
}


/// <summary>
/// This doesn't check the settings. Call Is_Launchable of config before you use the request.
/// </summary>
void Launch::Read_Spawn_INI(INIClass const & ini, Message::Request & request, INIConfig & config)
{
	config = INIConfig();
	config.Read_INI(ini);
	config.To_Request(request);
	if (std::holds_alternative<Message::Play>(request.Verb)) {
		Log_Handicaps(config);
	}
}


/// <summary>
/// A relative Output starts in the folder of the settings file. players is only set with
/// Seats=Listed. Unless the map is a mission, call Check_Listed_Players next.
/// </summary>
bool Launch::Read_Picture_INI(INIClass const & ini, std::string const & path, Message::Picture & picture, std::optional<INIConfig> & players, std::string & fault)
{
	static char const * const _shrouds[] = { "None", "Player" };
	static char const * const _seats[] = { "Observer", "Listed" };
	static char const * const _areas[] = { "Local", "Full" };

	picture = Message::Picture();
	players.reset();

	char const * const section = "Picture";

	int shroud = 0;
	int seats = 0;
	int area = 0;
	if (!Read_Choice(ini, section, "Shroud", _shrouds, int(std::size(_shrouds)), shroud, fault) || !Read_Choice(ini, section, "Seats", _seats, int(std::size(_seats)), seats, fault) || !Read_Choice(ini, section, "Area", _areas, int(std::size(_areas)), area, fault)) {
		return(false);
	}

	int const frames = ini.Get_Int(section, "Frames", 0);
	if (frames < 0) {
		return(Fault(fault, "[%s] Frames=%d is negative.", section, frames));
	}

	char value[_MAX_PATH];
	ini.Get_String(section, "Map", "", value, sizeof(value));
	std::string const map = value;
	ini.Get_String(section, "Output", "", value, sizeof(value));
	std::filesystem::path output(value);
	if (map.empty() || output.empty()) {
		return(Fault(fault, "[%s] needs both Map= and Output=.", section));
	}

	std::filesystem::path const file(path);
	if (output.is_relative()) {
		output = std::filesystem::absolute(file).parent_path() / output;
	}

	picture.MapPath = map;
	picture.OutPath = output.string();
	picture.Shroud = PictureShroud(shroud);
	picture.Area = PictureArea(area);
	picture.Frames = std::uint32_t(frames);

	if (seats == 1) {
		Read_Listed_Players(ini, file.filename().string(), picture, players);
	}
	return(true);
}


/// <summary>
/// Call this before you use the players from Read_Picture_INI.
/// </summary>
bool Launch::Check_Listed_Players(INIConfig const & players, std::string & fault)
{
	if (!players.ReplayFile.empty()) {
		return(Fault(fault, "%s plays a replay.", players.File.c_str()));
	}
	if (players.Launch_Type() == INIConfig::LaunchType::Resume) {
		return(Fault(fault, "%s loads a saved game.", players.File.c_str()));
	}
	return(players.Is_Launchable(fault));
}
