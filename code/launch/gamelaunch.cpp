/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "launch/gamelaunch.h"

#include "launch/launchfields.hh"

#include "utf8.h"

#include <algorithm>
#include <cctype>
#include <climits>
#include <cstdarg>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <set>
#include <type_traits>
#include <utility>
#include <variant>


using Launch::Fault;
using Launch::Is_Address;
using Launch::Is_Tunnel_Number;


std::uint32_t const Launch::RESULT_CRASH_PATH_FIELD = Launch::Field::Result::CRASH_PATH;


namespace {

// The result file needs valid UTF-8, so don't cut a character in half.
std::string Fault_Text(char const * format, va_list args)
{
	constexpr std::size_t LENGTH_MAX = 255;
	char buffer[LENGTH_MAX + 2];
	std::vsnprintf(buffer, sizeof(buffer), format, args);
	return(std::string(buffer, UTF8::Boundary_Before(buffer, LENGTH_MAX)));
}

}


/// <summary>
/// Always returns false, so that you can write "return(Fault(...))".
/// </summary>
bool Launch::Fault(std::string & fault, char const * format, ...)
{
	va_list args;
	va_start(args, format);
	fault = Fault_Text(format, args);
	va_end(args);
	return(false);
}


bool Launch::Is_Address(std::string const & text)
{
	unsigned quad[4] = {};
	char tail = '\0';

	if (std::sscanf(text.c_str(), "%u.%u.%u.%u%c", &quad[0], &quad[1], &quad[2], &quad[3], &tail) != 4) {
		return(false);
	}

	for (unsigned part : quad) {
		if (part > 255) {
			return(false);
		}
	}

	return(quad[0] != 0 || quad[1] != 0 || quad[2] != 0 || quad[3] != 0);
}


/// <summary>
/// For the number of a player on a tunnel, which is used instead of a port.
/// </summary>
bool Launch::Is_Tunnel_Number(int value)
{
	return(value != 0 && value >= -65535 && value <= 65535);
}


namespace {

using G = Launch::Game;
using O = Launch::Game::OptionsType;

constexpr unsigned MATCH = G::KIND_SKIRMISH | G::KIND_MULTIPLAYER;
constexpr unsigned EVERY = G::KIND_CAMPAIGN | MATCH;

constexpr std::int64_t FLAG_LOW = 0;
constexpr std::int64_t FLAG_HIGH = 1;

// Always the same seed, so that the same map gives the same picture.
constexpr std::uint32_t PICTURE_SEED = 1;

// Keep this in the order of the names. Recordings need them sorted.
G::OptionEntry const OPTIONS[] = {
	{ "AIDifficulty", G::OptionType::NUMBER, MATCH, &O::AIDifficulty, 0, G::DIFFICULTY_COUNT - 1 },
	{ "AlliesAllowed", G::OptionType::FLAG, MATCH, &O::AlliesAllowed, FLAG_LOW, FLAG_HIGH },
	{ "AttackNeutralUnits", G::OptionType::FLAG, MATCH, &O::AttackNeutralUnits, FLAG_LOW, FLAG_HIGH },
	{ "AutoDeployMCV", G::OptionType::FLAG, MATCH, &O::AutoDeployMCV, FLAG_LOW, FLAG_HIGH },
	{ "Bases", G::OptionType::FLAG, MATCH, &O::Bases, FLAG_LOW, FLAG_HIGH },
	{ "BridgeDestruction", G::OptionType::FLAG, MATCH, &O::BridgeDestruction, FLAG_LOW, FLAG_HIGH },
	{ "BuildOffAlly", G::OptionType::FLAG, MATCH, &O::BuildOffAlly, FLAG_LOW, FLAG_HIGH },
	{ "Campaign", G::OptionType::NUMBER, G::KIND_CAMPAIGN, &O::Campaign, -1, INT_MAX },
	{ "CampaignComputerDifficulty", G::OptionType::NUMBER, G::KIND_CAMPAIGN, &O::CampaignComputerDifficulty, 0, G::DIFFICULTY_COUNT - 1 },
	{ "CampaignPlayerDifficulty", G::OptionType::NUMBER, G::KIND_CAMPAIGN, &O::CampaignPlayerDifficulty, 0, G::DIFFICULTY_COUNT - 1 },
	{ "CoachMode", G::OptionType::FLAG, MATCH, &O::CoachMode, FLAG_LOW, FLAG_HIGH },
	{ "Crates", G::OptionType::FLAG, MATCH, &O::Crates, FLAG_LOW, FLAG_HIGH },
	{ "Credits", G::OptionType::NUMBER, MATCH, &O::Credits, INT_MIN, INT_MAX },
	{ "Firestorm", G::OptionType::FLAG, EVERY, &O::Firestorm, FLAG_LOW, FLAG_HIGH },
	{ "FogOfWar", G::OptionType::FLAG, MATCH, &O::FogOfWar, FLAG_LOW, FLAG_HIGH },
	{ "GameSpeed", G::OptionType::NUMBER, EVERY, &O::GameSpeed, 0, G::GAME_SPEED_COUNT - 1 },
	{ "HarvesterTruce", G::OptionType::FLAG, MATCH, &O::HarvesterTruce, FLAG_LOW, FLAG_HIGH },
	{ "MCVRedeploy", G::OptionType::FLAG, MATCH, &O::MCVRedeploy, FLAG_LOW, FLAG_HIGH },
	{ "MultiEngineer", G::OptionType::FLAG, MATCH, &O::MultiEngineer, FLAG_LOW, FLAG_HIGH },
	{ "PlayMovies", G::OptionType::FLAG, MATCH, &O::PlayMovies, FLAG_LOW, FLAG_HIGH },
	{ "ScrapMetal", G::OptionType::FLAG, MATCH, &O::ScrapMetal, FLAG_LOW, FLAG_HIGH },
	{ "SharedControl", G::OptionType::FLAG, MATCH, &O::SharedControl, FLAG_LOW, FLAG_HIGH },
	{ "ShortGame", G::OptionType::FLAG, MATCH, &O::ShortGame, FLAG_LOW, FLAG_HIGH },
	{ "SurrenderOnDisconnect", G::OptionType::FLAG, MATCH, &O::SurrenderOnDisconnect, FLAG_LOW, FLAG_HIGH },
	{ "TechLevel", G::OptionType::NUMBER, MATCH, &O::TechLevel, INT_MIN, INT_MAX },
	{ "UnitCount", G::OptionType::NUMBER, MATCH, &O::UnitCount, INT_MIN, INT_MAX },
};


struct FaultOut {
	std::string & Text;
	Launch::FaultSite * Site;
};


bool Fault(FaultOut & fault, char const * format, ...)
{
	va_list args;
	va_start(args, format);
	fault.Text = Fault_Text(format, args);
	va_end(args);
	return(false);
}


bool Fault_At(FaultOut & fault, int player, std::string const & field, char const * format, ...)
{
	va_list args;
	va_start(args, format);
	fault.Text = Fault_Text(format, args);
	va_end(args);

	if (fault.Site != nullptr) {
		fault.Site->Player = player;
		fault.Site->Field = field;
	}
	return(false);
}


bool Same_Name(std::string const & one, std::string const & two)
{
	return(std::equal(one.begin(), one.end(), two.begin(), two.end(), [](char a, char b) {
		return(std::tolower((unsigned char)a) == std::tolower((unsigned char)b));
	}));
}


unsigned Kind_Bit(Launch::GameKind kind)
{
	switch (kind) {
		case Launch::GameKind::CAMPAIGN: return(G::KIND_CAMPAIGN);
		case Launch::GameKind::SKIRMISH: return(G::KIND_SKIRMISH);
		case Launch::GameKind::MULTIPLAYER: return(G::KIND_MULTIPLAYER);
		default: return(0);
	}
}


char const * Kind_Name(unsigned kind)
{
	switch (kind) {
		case G::KIND_CAMPAIGN: return("campaign");
		case G::KIND_SKIRMISH: return("skirmish");
		default: return("multiplayer");
	}
}


bool Is_Port(int value)
{
	return(value >= 1 && value <= 65535);
}


G::OptionEntry const * Find_Option(std::string const & key)
{
	for (G::OptionEntry const & entry : OPTIONS) {
		if (key == entry.Key) {
			return(&entry);
		}
	}
	return(nullptr);
}


bool Take_Option(Launch::Message::Option const & option, unsigned kind, G::LimitsType const & limits, O & options, FaultOut & fault)
{
	G::OptionEntry const * entry = Find_Option(option.Key);
	if (entry == nullptr) {
		return(Fault_At(fault, -1, "options." + option.Key, "Unknown option: %s.", option.Key.c_str()));
	}
	if ((entry->Kinds & kind) == 0) {
		return(Fault_At(fault, -1, "options." + option.Key, "The option %s can't be used in a %s game.", entry->Key, Kind_Name(kind)));
	}

	std::int64_t value = 0;
	if (entry->Type == G::OptionType::FLAG) {
		bool const * flag = std::get_if<bool>(&option.Value);
		if (flag == nullptr) {
			return(Fault_At(fault, -1, "options." + option.Key, "The option %s must be a flag (true or false).", entry->Key));
		}
		value = *flag ? 1 : 0;
	} else {
		std::int64_t const * number = std::get_if<std::int64_t>(&option.Value);
		if (number == nullptr) {
			return(Fault_At(fault, -1, "options." + option.Key, "The option %s must be a number.", entry->Key));
		}
		value = *number;
	}

	std::int64_t highest = entry->Highest;
	if (std::strcmp(entry->Key, "Campaign") == 0) {
		highest = limits.Campaigns - 1;
	}
	if (value < entry->Lowest || value > highest) {
		return(Fault_At(fault, -1, "options." + option.Key, "The option %s is %lld, but it must be from %lld to %lld.", entry->Key, (long long)value, (long long)entry->Lowest, (long long)highest));
	}

	std::visit([&](auto member) {
		using Value = std::remove_reference_t<decltype(options.*member)>;
		options.*member = Value(value);
	}, entry->Member);
	return(true);
}


bool Take_Player(Launch::Message::Game const & request, std::size_t index, unsigned kind, G::LimitsType const & limits, G::PlayerType & taken, FaultOut & fault)
{
	Launch::Message::Player const & player = request.Players[index];
	int const number = int(index);

	// Check the name and the kind of player.
	if (player.Name.size() > G::NAME_LENGTH_MAX) {
		return(Fault_At(fault, number, "name", "The name of player %d is longer than %d bytes.", number, G::NAME_LENGTH_MAX));
	}
	if (player.Human && player.Name.empty()) {
		return(Fault_At(fault, number, "name", "Player %d has no name.", number));
	}
	if (player.Observer && !player.Human) {
		return(Fault_At(fault, number, "observer", "Player %d is an AI player, so it can't be an observer.", number));
	}
	if (player.AILevel) {
		if (player.Human) {
			return(Fault_At(fault, number, "ai_level", "Player %d is human, but ai_level is only for AI players.", number));
		}
		if (*player.AILevel < 0 || *player.AILevel >= G::DIFFICULTY_COUNT) {
			return(Fault_At(fault, number, "ai_level", "The ai_level of player %d is %d, but it must be from 0 to %d.", number, *player.AILevel, G::DIFFICULTY_COUNT - 1));
		}
	}

	// Check the country, the color and the start position. In the campaign, the mission sets them.
	if (kind != G::KIND_CAMPAIGN) {
		if (player.Country < -1 || player.Country >= limits.Countries) {
			return(Fault_At(fault, number, "country", "The country of player %d is %d, but it must be from -1 to %d.", number, player.Country, limits.Countries - 1));
		}
		if (player.Color < -1 || player.Color >= limits.Colors) {
			return(Fault_At(fault, number, "color", "The color of player %d is %d, but it must be from -1 to %d.", number, player.Color, limits.Colors - 1));
		}
		if (player.Start < -1 || player.Start >= G::START_MAX) {
			return(Fault_At(fault, number, "start", "The start position of player %d is %d, but it must be from -1 to %d.", number, player.Start, G::START_MAX - 1));
		}
	}

	// Check the allies.
	int previous = -1;
	for (std::uint32_t ally : player.Allies) {
		if (ally >= request.Players.size()) {
			return(Fault_At(fault, number, "allies", "Player %d is allied with player %u, but there is no such player.", number, ally));
		}
		if (int(ally) == number) {
			return(Fault_At(fault, number, "allies", "Player %d is allied with itself.", number));
		}
		if (request.Players[ally].Observer) {
			return(Fault_At(fault, number, "allies", "Player %d is allied with player %u, who is an observer.", number, ally));
		}
		if (int(ally) <= previous) {
			return(Fault_At(fault, number, "allies", "The allies of player %d aren't in ascending order, or one is there twice.", number));
		}
		previous = int(ally);
		taken.Allies.push_back(int(ally));
	}

	taken.Name = player.Name;
	taken.Human = player.Human;
	taken.Observer = player.Observer;
	taken.Country = player.Country;
	taken.Color = player.Color;
	taken.Start = player.Start;
	taken.AILevel = player.AILevel;
	return(true);
}

}


std::span<Launch::Game::OptionEntry const> Launch::Game::Option_Table(void)
{
	return(OPTIONS);
}


/// <summary>
/// If something is wrong, fault gets a message for the player, and the object doesn't change.
/// </summary>
bool Launch::Game::From_Message(Launch::Message::Game const & request, LimitsType const & limits, std::string & fault, Launch::FaultSite * site)
{
	FaultOut out{ fault, site };
	if (site != nullptr) {
		*site = Launch::FaultSite();
	}

	// Check the kind of game and the number of players.
	unsigned const kind = Kind_Bit(request.Kind);
	if (kind == 0) {
		return(Fault_At(out, -1, "kind", "Unknown kind of game: %d.", int(request.Kind)));
	}
	if (request.Players.size() > PLAYER_MAX) {
		return(Fault_At(out, -1, "players", "There are %d players, but the maximum is %d.", int(request.Players.size()), PLAYER_MAX));
	}

	int const humans = int(std::count_if(request.Players.begin(), request.Players.end(), [](Launch::Message::Player const & player) { return(player.Human); }));
	if (kind == KIND_CAMPAIGN) {
		if (request.Players.size() != 1 || humans != 1) {
			return(Fault_At(out, -1, "players", "A campaign must have exactly one player, who must be human."));
		}
	} else if (humans == 0) {
		return(Fault_At(out, -1, "players", "There is no human player."));
	} else if ((humans > 1) != (kind == KIND_MULTIPLAYER)) {
		return(Fault_At(out, -1, "kind", "A skirmish must have one human player, and a multiplayer game at least two."));
	}
	if (kind == KIND_MULTIPLAYER && !request.Seed) {
		return(Fault_At(out, -1, "seed", "A multiplayer game needs a seed."));
	}

	// Get the players.
	Launch::Game game;
	game.Kind = request.Kind;
	game.Seed = request.Seed;
	game.Anonymous = request.Anonymous;

	for (std::size_t index = 0; index < request.Players.size(); index++) {
		PlayerType player;
		if (!Take_Player(request, index, kind, limits, player, out)) {
			return(false);
		}
		game.Players.push_back(std::move(player));
	}

	if (kind != KIND_CAMPAIGN) {
		for (std::size_t index = 1; index < game.Players.size(); index++) {
			PlayerType const & player = game.Players[index];
			if (!player.Human) {
				continue;
			}
			if (!game.Players[index - 1].Human) {
				return(Fault_At(out, int(index), "human", "Player %d is human, but comes after an AI player. The human players must come first.", int(index)));
			}
			for (std::size_t other = 0; other < index; other++) {
				if (player.Color != -1 && game.Players[other].Color == player.Color) {
					return(Fault_At(out, int(index), "color", "Players %d and %d are both human and have the same color, %d.", int(other), int(index), player.Color));
				}
			}
		}
	}

	if (kind == KIND_MULTIPLAYER) {
		for (std::size_t index = 0; index < game.Players.size(); index++) {
			for (std::size_t other = 0; other < index; other++) {
				if (game.Players[index].Human && game.Players[other].Human && Same_Name(game.Players[other].Name, game.Players[index].Name)) {
					return(Fault_At(out, int(index), "name", "Players %d and %d have the same name.", int(other), int(index)));
				}
			}
		}
	}

	// Get the options.
	std::set<std::string> seen;
	for (Launch::Message::Option const & option : request.Options) {
		if (!seen.insert(option.Key).second) {
			return(Fault_At(out, -1, "options." + option.Key, "The option %s is there twice.", option.Key.c_str()));
		}
		if (!Take_Option(option, kind, limits, game.Options, out)) {
			return(false);
		}
	}

	// Get the global flags.
	if (kind != KIND_CAMPAIGN && !request.GlobalFlags.empty()) {
		return(Fault_At(out, -1, "global_flags", "Global flags can only be used in a campaign."));
	}
	for (std::size_t index = 0; index < request.GlobalFlags.size(); index++) {
		std::uint32_t const flag = request.GlobalFlags[index];
		if (flag >= std::uint32_t(limits.GlobalFlags)) {
			return(Fault_At(out, -1, "global_flags", "The global flag %u doesn't exist. The last one is %d.", flag, limits.GlobalFlags - 1));
		}
		if (index > 0 && flag <= request.GlobalFlags[index - 1]) {
			return(Fault_At(out, -1, "global_flags", "The global flag %u isn't in ascending order, or it is there twice.", flag));
		}
		game.GlobalFlags.push_back(int(flag));
	}

	*this = std::move(game);
	return(true);
}


Launch::Message::Game Launch::Game::To_Message(void) const
{
	Launch::Message::Game launch;
	launch.Kind = Kind;
	launch.Seed = Seed;
	launch.Anonymous = Anonymous;

	for (PlayerType const & player : Players) {
		Launch::Message::Player message;
		message.Name = player.Name;
		message.Human = player.Human;
		message.Observer = player.Observer;
		message.Country = player.Country;
		message.Color = player.Color;
		message.Start = player.Start;
		message.AILevel = player.AILevel;
		for (int ally : player.Allies) {
			message.Allies.push_back(std::uint32_t(ally));
		}
		launch.Players.push_back(std::move(message));
	}

	unsigned const kind = Kind_Bit(Kind);
	for (OptionEntry const & entry : OPTIONS) {
		if ((entry.Kinds & kind) == 0) {
			continue;
		}
		Launch::Message::Option option;
		option.Key = entry.Key;
		std::visit([&](auto member) {
			if (entry.Type == OptionType::FLAG) {
				option.Value = Options.*member != 0;
			} else {
				option.Value = std::int64_t(Options.*member);
			}
		}, entry.Member);
		launch.Options.push_back(std::move(option));
	}
	launch.GlobalFlags.assign(GlobalFlags.begin(), GlobalFlags.end());
	return(launch);
}


bool Launch::Can_Combine_Switches(char const * launch_switch, char const * other, std::string & reason)
{
	if (other != nullptr) {
		return(Fault(reason, "%s can't be used together with %s.", launch_switch, other));
	}

	reason.clear();
	return(true);
}


/// <summary>
/// fault is the result of Decode_Request. This doesn't check the game of a play request.
/// </summary>
bool Launch::Can_Run_Request(Launch::RequestFault fault, Launch::Message::Request const & request, std::string & reason)
{
	switch (fault) {
		case Launch::RequestFault::NONE:
			break;
		case Launch::RequestFault::VERSION:
			return(Fault(reason, "The launch request has version %u, but this version of the game needs version %u.", request.Version, Launch::REQUEST_VERSION));
		case Launch::RequestFault::NO_VERB:
			return(Fault(reason, "The launch request doesn't contain anything that this version can start."));
		case Launch::RequestFault::TEXT:
			return(Fault(reason, "The launch request contains text that isn't valid UTF-8."));
		default:
			return(Fault(reason, "The file isn't a valid launch request."));
	}

	if (Launch::Message::Replay const * replay = std::get_if<Launch::Message::Replay>(&request.Verb)) {
		if (replay->File.empty()) {
			return(Fault(reason, "No replay file was given."));
		}
		if (replay->WatchPlayer) {
			return(Fault(reason, "This version doesn't support watch_player."));
		}
		if (replay->FreeView) {
			return(Fault(reason, "This version doesn't support free_view."));
		}
		if (replay->StartFrame != 0) {
			return(Fault(reason, "This version doesn't support start_frame."));
		}
	}
	if (Launch::Message::Verify const * verify = std::get_if<Launch::Message::Verify>(&request.Verb)) {
		if (verify->File.empty()) {
			return(Fault(reason, "No replay file was given."));
		}
	}

	if (Launch::Message::Play const * play = std::get_if<Launch::Message::Play>(&request.Verb)) {
		if (play->Fixture) {
			return(Fault(reason, "This version doesn't support fixture."));
		}
	}

	if (Launch::Message::Picture const * picture = std::get_if<Launch::Message::Picture>(&request.Verb)) {
		if (picture->MapPath.empty() || picture->OutPath.empty()) {
			return(Fault(reason, "A map picture needs a map and an output file."));
		}
		if (picture->Shroud != Launch::PictureShroud::NONE && picture->Shroud != Launch::PictureShroud::PLAYER) {
			return(Fault(reason, "Unknown value for shroud: %d.", int(picture->Shroud)));
		}
		if (picture->Area != Launch::PictureArea::LOCAL && picture->Area != Launch::PictureArea::FULL) {
			return(Fault(reason, "Unknown value for area: %d.", int(picture->Area)));
		}
	}

	reason.clear();
	return(true);
}


/// <summary>
/// Only checks if game and machine fit together. Check each of them first.
/// </summary>
bool Launch::Can_Play_Setup(Launch::Game const & game, Launch::Machine const & machine, std::string & fault)
{
	bool const campaign = game.Kind == Launch::GameKind::CAMPAIGN;
	bool const multiplayer = game.Kind == Launch::GameKind::MULTIPLAYER;

	if (!campaign && game.Kind != Launch::GameKind::SKIRMISH && !multiplayer) {
		return(Fault(fault, "The game isn't a campaign, a skirmish or a multiplayer game."));
	}
	if (!campaign && (machine.LocalPlayer < 0 || machine.LocalPlayer >= int(game.Players.size()) || !game.Players[machine.LocalPlayer].Human)) {
		return(Fault(fault, "The local player isn't one of the human players."));
	}
	if (machine.Network && machine.Standalone) {
		return(Fault(fault, "A game with all players on one computer can't have network settings."));
	}
	if (machine.Network && machine.Playback) {
		return(Fault(fault, "A replay can't have network settings."));
	}
	if (!multiplayer && machine.Network) {
		return(Fault(fault, "Only a multiplayer game can have network settings."));
	}
	if (multiplayer && !machine.Network && !machine.Standalone && !machine.Playback) {
		return(Fault(fault, "A multiplayer game needs network settings."));
	}

	fault.clear();
	return(true);
}


/// <summary>
/// Without a game in the picture, an observer watches an empty skirmish. If it returns false, game
/// and machine don't change.
/// </summary>
bool Launch::Set_Up_Picture(Launch::Message::Picture const & picture, bool campaign_map, Launch::Game::LimitsType const & limits, Launch::Game & game, Launch::Machine & machine, std::string & fault, Launch::FaultSite * site)
{
	if (site != nullptr) {
		*site = Launch::FaultSite();
	}

	Launch::Message::Game request;
	std::uint32_t const view = campaign_map ? 0 : picture.ViewPlayer.value_or(0);
	if (campaign_map) {
		request.Kind = Launch::GameKind::CAMPAIGN;
		Launch::Message::Player player;
		player.Name = "Player";
		player.Human = true;
		player.Country = -1;
		player.Color = -1;
		player.Start = -1;
		request.Players.push_back(std::move(player));
	} else if (picture.Game) {
		if (picture.Game->Kind == Launch::GameKind::CAMPAIGN) {
			return(Fault(fault, "The players for a map picture can't be from a campaign."));
		}
		request = *picture.Game;
	} else {
		request.Kind = Launch::GameKind::SKIRMISH;
		Launch::Message::Player observer;
		observer.Name = "Observer";
		observer.Human = true;
		observer.Observer = true;
		observer.Country = 0;
		observer.Color = 0;
		observer.Start = -1;
		request.Players.push_back(std::move(observer));

		for (char const * key : { "Bases", "Crates", "FogOfWar" }) {
			request.Options.push_back(Launch::Message::Option{ key, false, {} });
		}
		request.Options.push_back(Launch::Message::Option{ "UnitCount", std::int64_t(0), {} });
	}

	if (!request.Seed) {
		request.Seed = PICTURE_SEED;
	}

	Launch::Game taken;
	if (!taken.From_Message(request, limits, fault, site)) {
		return(false);
	}

	Launch::Machine here;
	here.LocalPlayer = int(std::min<std::uint32_t>(view, INT_MAX));
	here.MapPath = picture.MapPath;
	here.Standalone = true;
	if (!Launch::Can_Play_Setup(taken, here, fault)) {
		return(false);
	}
	bool const player_shroud = picture.Shroud == Launch::PictureShroud::PLAYER;
	if (player_shroud && !campaign_map && taken.Players[here.LocalPlayer].Observer) {
		return(Fault(fault, "The picture can't show the shroud of an observer."));
	}

	game = std::move(taken);
	machine = std::move(here);
	return(true);
}


bool Launch::Is_Headless(Launch::Message::Request const & request)
{
	return(std::holds_alternative<Launch::Message::Picture>(request.Verb) || std::holds_alternative<Launch::Message::Verify>(request.Verb));
}


/// <summary>
/// local gets the index of the player who recorded the game.
/// </summary>
bool Launch::From_Recording(Launch::Message::Game const & recorded, std::optional<std::uint32_t> recorder, Launch::Message::Game & request, int & local, std::string & fault)
{
	if (!recorder || *recorder >= recorded.Players.size()) {
		return(Fault(fault, "The replay doesn't say which player recorded it."));
	}
	if (!recorded.Seed) {
		return(Fault(fault, "The replay has no seed."));
	}

	Launch::Message::Game game = recorded;
	for (std::size_t index = 0; index < game.Players.size(); index++) {
		Launch::Message::Player & player = game.Players[index];
		for (std::uint32_t & ally : player.Allies) {
			auto const found = std::find_if(recorded.Players.begin(), recorded.Players.end(), [&](Launch::Message::Player const & other) { return(other.House == ally); });
			if (found == recorded.Players.end()) {
				return(Fault(fault, "Player %d in the replay is allied with house %u, but no player has that house.", int(index), ally));
			}
			ally = std::uint32_t(found - recorded.Players.begin());
		}
		std::sort(player.Allies.begin(), player.Allies.end());

		player.House = 0;
		player.CountryName.clear();
		player.ResolvedCountry.reset();
		player.ResolvedColor.reset();
		player.ResolvedStart.reset();
	}

	request = std::move(game);
	local = int(*recorder);
	return(true);
}


int Launch::Exit_Code_Of(Launch::ResultCode code)
{
	return(code == Launch::ResultCode::OK ? 0 : 1);
}


/// <summary>
/// The players are sorted by house, so recorder gets the new index of the local player.
/// </summary>
/// <param name="seats">In the order of the players in launch.</param>
Launch::Message::Game Launch::To_Recording(Launch::Message::Game launch, std::vector<Launch::SeatType> const & seats, int local, std::uint32_t & recorder)
{
	for (std::size_t index = 0; index < launch.Players.size(); index++) {
		Launch::Message::Player & player = launch.Players[index];
		Launch::SeatType const & seat = seats[index];

		player.House = seat.House;
		player.CountryName = seat.CountryName;
		player.ResolvedCountry = seat.Country;
		player.ResolvedColor = seat.Color;
		player.ResolvedStart = seat.Start;
		for (std::uint32_t & ally : player.Allies) {
			ally = seats[ally].House;
		}
		std::sort(player.Allies.begin(), player.Allies.end());
	}

	std::sort(launch.Players.begin(), launch.Players.end(), [](Launch::Message::Player const & a, Launch::Message::Player const & b) { return(a.House < b.House); });
	recorder = 0;
	for (std::size_t index = 0; index < launch.Players.size(); index++) {
		if (launch.Players[index].House == seats[std::size_t(local)].House) {
			recorder = std::uint32_t(index);
		}
	}
	return(launch);
}


Launch::Message::ScenarioResult Launch::Scenario_Result(std::string const & map_path)
{
	Launch::Message::ScenarioResult result;
	result.MapPath = map_path;
	result.NotRecorded = Launch::NotRecorded::DISABLED;
	return(result);
}


/// <summary>
/// all_loaded is false if the game ended before all players had finished loading.
/// </summary>
void Launch::Close_Scenario(Launch::Message::ScenarioResult & entry, Launch::ScenarioEnd end, bool all_loaded, bool observer, std::uint32_t frame)
{
	using Launch::GameOutcome;
	using Launch::ScenarioEnd;

	GameOutcome outcome = GameOutcome::ABORTED;
	switch (end) {
		case ScenarioEnd::LEFT:
			outcome = GameOutcome::ABORTED;
			break;
		case ScenarioEnd::WON:
			outcome = GameOutcome::WON;
			break;
		case ScenarioEnd::LOST:
			outcome = GameOutcome::LOST;
			break;
		case ScenarioEnd::DESYNC:
			outcome = GameOutcome::DESYNC;
			break;
		case ScenarioEnd::CONNECTION_LOST:
			outcome = all_loaded ? GameOutcome::CONNECTION_LOST : GameOutcome::NOT_STARTED;
			break;
		case ScenarioEnd::WAIT_CANCELLED:
			outcome = all_loaded ? GameOutcome::ABORTED : GameOutcome::NOT_STARTED;
			break;
		case ScenarioEnd::START_MISMATCH:
			outcome = all_loaded ? GameOutcome::DESYNC : GameOutcome::NOT_STARTED;
			break;
	}

	// An observer can't win, lose or give up.
	bool const personal = outcome == GameOutcome::WON || outcome == GameOutcome::LOST || outcome == GameOutcome::ABORTED;
	entry.Outcome = observer && personal ? GameOutcome::UNKNOWN : outcome;
	entry.Completed = end == ScenarioEnd::WON || end == ScenarioEnd::LOST;
	if (outcome == GameOutcome::NOT_STARTED) {
		entry.LastFrame.reset();
	} else {
		entry.LastFrame = frame;
	}
}


Launch::GameOutcome Launch::House_Outcome(Launch::HouseEndType const & house, Launch::ScenarioEnd end)
{
	bool const is_decided = end == Launch::ScenarioEnd::WON || end == Launch::ScenarioEnd::LOST;

	if (!house.IsPlaying) {
		return(Launch::GameOutcome::UNKNOWN);
	}
	if (house.IsLocal && is_decided) {
		return(end == Launch::ScenarioEnd::WON ? Launch::GameOutcome::WON : Launch::GameOutcome::LOST);
	}
	// A mission is only won or lost by the player.
	if (house.IsCampaign) {
		return(Launch::GameOutcome::UNKNOWN);
	}
	if (house.HasLeft || !house.CanWin) {
		return(Launch::GameOutcome::LOST);
	}
	if (!is_decided) {
		return(Launch::GameOutcome::UNKNOWN);
	}
	return(house.HasEnemy ? Launch::GameOutcome::DRAW : Launch::GameOutcome::WON);
}


/// <summary>
/// Returns ResultCode::UNKNOWN if the way it ended doesn't need a result code of its own.
/// </summary>
Launch::ResultCode Launch::Scenario_End_Code(Launch::ScenarioEnd end, bool all_loaded)
{
	if (end == Launch::ScenarioEnd::START_MISMATCH && !all_loaded) {
		return(Launch::ResultCode::START_MISMATCH);
	}
	return(Launch::ResultCode::UNKNOWN);
}


/// <summary>
/// Prepare this before anything goes wrong. It is written if the game crashes.
/// </summary>
Launch::Message::Result Launch::Crash_Result(Launch::Message::Result const & result)
{
	Launch::Message::Result crashed = result;
	crashed.Code = Launch::ResultCode::CRASHED;
	crashed.Message = "The game crashed.";
	crashed.OutputPath.clear();
	crashed.CrashPath.clear();
	return(crashed);
}


int Launch::Game::Human_Count(void) const
{
	return(int(std::count_if(Players.begin(), Players.end(), [](PlayerType const & player) { return(player.Human); })));
}


int Launch::Machine::Timeout_Ticks(std::uint32_t milliseconds, int fallback)
{
	if (milliseconds == 0) {
		return(fallback);
	}
	return(int(std::clamp<std::uint32_t>(milliseconds / 16, TIMEOUT_MIN, TIMEOUT_MAX)));
}


namespace {

using M = Launch::Machine;


bool Take_Session(Launch::Message::Session const & session, M & machine, FaultOut & fault)
{
	for (std::uint32_t value : { session.AutosaveInterval, session.NextCampaignAutosave, session.NextSkirmishAutosave }) {
		if (value > std::uint32_t(INT_MAX)) {
			return(Fault(fault, "An autosave setting is %u, but the maximum is %d.", value, INT_MAX));
		}
	}

	machine.Host = session.Host;
	machine.MapName = session.MapName;
	machine.GameMode = session.GameMode;
	machine.AutosaveInterval = int(session.AutosaveInterval);
	machine.NextCampaignAutosave = int(session.NextCampaignAutosave);
	machine.NextSkirmishAutosave = int(session.NextSkirmishAutosave);
	machine.SkipScoreScreen = session.SkipScoreScreen;
	machine.WriteStatistics = session.WriteStatistics;
	machine.GameId = session.GameId;
	machine.MapHash = session.MapHash;
	machine.DifficultyName = session.DifficultyName;
	machine.LoadScreen = session.LoadScreen.Image;
	machine.LoadScreenX = session.LoadScreen.X;
	machine.LoadScreenY = session.LoadScreen.Y;
	return(true);
}


bool Take_Network(Launch::Message::Network const & network, std::vector<bool> const & humans, std::uint32_t local, M::NetworkType & taken, FaultOut & fault)
{
	taken = M::NetworkType();
	taken.Port = network.Port;

	if (network.Tunnel) {
		if (!Is_Address(network.Tunnel->Address)) {
			return(Fault_At(fault, -1, "network.tunnel.address", "The tunnel address %s isn't a valid IPv4 address.", network.Tunnel->Address.c_str()));
		}
		if (network.Tunnel->Port < 1 || network.Tunnel->Port > 65535) {
			return(Fault_At(fault, -1, "network.tunnel.port", "The tunnel port is %u, but it must be from 1 to 65535.", network.Tunnel->Port));
		}
		if (!Is_Tunnel_Number(network.Port)) {
			return(Fault_At(fault, -1, "network.port", "The network port is %d. With a tunnel, it must be from -65535 to 65535 and not 0.", network.Port));
		}
		taken.Tunnel = M::TunnelType{ network.Tunnel->Address, int(network.Tunnel->Port) };
	} else if (!Is_Port(network.Port)) {
		return(Fault_At(fault, -1, "network.port", "The network port is %d, but it must be from 1 to 65535.", network.Port));
	}

	std::vector<bool> reached(humans.size(), false);
	for (Launch::Message::Peer const & peer : network.Peers) {
		if (peer.Player >= humans.size() || !humans[peer.Player] || peer.Player == local) {
			return(Fault_At(fault, -1, "network.peers", "The peers contain player %u, who isn't another human player.", peer.Player));
		}
		if (reached[peer.Player]) {
			return(Fault_At(fault, -1, "network.peers", "The peers contain player %u twice.", peer.Player));
		}
		reached[peer.Player] = true;

		if (network.Tunnel) {
			if (!Is_Tunnel_Number(peer.Port)) {
				return(Fault_At(fault, int(peer.Player), "peer.port", "With a tunnel, the port of player %u must be from -65535 to 65535 and not 0.", peer.Player));
			}
		} else {
			if (!Is_Port(peer.Port)) {
				return(Fault_At(fault, int(peer.Player), "peer.port", "The port of player %u is %d, but it must be from 1 to 65535.", peer.Player, peer.Port));
			}
			if (!Is_Address(peer.Address)) {
				return(Fault_At(fault, int(peer.Player), "peer.address", "The address of player %u is %s, which isn't a valid IPv4 address.", peer.Player, peer.Address.c_str()));
			}
		}
		taken.Peers.push_back(M::PeerType{ int(peer.Player), peer.Address, peer.Port });
	}
	for (std::size_t index = 0; index < humans.size(); index++) {
		if (humans[index] && index != local && !reached[index]) {
			return(Fault_At(fault, int(index), "peer.port", "Player %d is missing from the peers.", int(index)));
		}
	}

	taken.ConnectTimeout = M::Timeout_Ticks(network.ConnectTimeout, M::CONNECT_TIMEOUT_DEFAULT);
	taken.ReconnectTimeout = M::Timeout_Ticks(network.ReconnectTimeout, M::RECONNECT_TIMEOUT_DEFAULT);
	return(true);
}

}


/// <summary>
/// If something is wrong, fault gets a message for the player, and the object doesn't change.
/// </summary>
bool Launch::Machine::From_Request(Launch::Message::Play const & request, Launch::Game const & game, std::string & fault, Launch::FaultSite * site)
{
	FaultOut out{ fault, site };
	if (site != nullptr) {
		*site = Launch::FaultSite();
	}

	if (request.Fixture) {
		return(Fault(out, "This version doesn't support fixture."));
	}
	if (request.MapPath.empty()) {
		return(Fault_At(out, -1, "map_path", "No map was given."));
	}

	Launch::Message::Session const & session = request.Session;
	if (!session.LocalPlayer) {
		return(Fault_At(out, -1, "session.local_player", "local_player is missing."));
	}
	std::uint32_t const local = *session.LocalPlayer;
	if (game.Kind == Launch::GameKind::CAMPAIGN) {
		if (local != 0) {
			return(Fault_At(out, -1, "session.local_player", "local_player is %u, but it must be 0 in a campaign.", local));
		}
	} else if (local >= game.Players.size() || !game.Players[local].Human) {
		return(Fault_At(out, -1, "session.local_player", "local_player is %u, but that isn't a human player.", local));
	}

	bool const multiplayer = game.Kind == Launch::GameKind::MULTIPLAYER;
	if (multiplayer != request.Network.has_value()) {
		return(Fault(out, multiplayer ? "A multiplayer game needs network settings." : "Only a multiplayer game can have network settings."));
	}

	Launch::Machine machine;
	if (!Take_Session(session, machine, out)) {
		return(false);
	}

	if (multiplayer) {
		std::vector<bool> humans;
		for (Launch::Game::PlayerType const & player : game.Players) {
			humans.push_back(player.Human);
		}
		NetworkType taken;
		if (!Take_Network(*request.Network, humans, local, taken, out)) {
			return(false);
		}
		machine.Network = std::move(taken);
	}

	machine.LocalPlayer = int(local);
	machine.MapPath = request.MapPath;
	machine.Recording = request.Recording;

	*this = std::move(machine);
	return(true);
}


/// <summary>
/// network is true for a saved multiplayer game. If something is wrong, fault gets a message for
/// the player, and the object doesn't change.
/// </summary>
bool Launch::Machine::From_Load(Launch::Message::Load const & request, bool network, std::string & fault, Launch::FaultSite * site)
{
	FaultOut out{ fault, site };
	if (site != nullptr) {
		*site = Launch::FaultSite();
	}

	if (request.Save.empty()) {
		return(Fault_At(out, -1, "save", "No saved game was given."));
	}
	if (request.Save.find_first_of("/\\:") != std::string::npos) {
		return(Fault_At(out, -1, "save", "The saved game %s must be a file name without a folder.", request.Save.c_str()));
	}
	if (request.GameSpeed && (*request.GameSpeed < 0 || *request.GameSpeed >= Launch::Game::GAME_SPEED_COUNT)) {
		return(Fault_At(out, -1, "game_speed", "The game speed is %d, but it must be from 0 to %d.", *request.GameSpeed, Launch::Game::GAME_SPEED_COUNT - 1));
	}

	Launch::Machine machine;
	if (!Take_Session(request.Session, machine, out)) {
		return(false);
	}
	machine.MapPath = request.Save;

	// A multiplayer game needs the names of the players and the network settings.
	if (network) {
		if (!request.Network || request.Players.empty()) {
			return(Fault(out, "A saved multiplayer game needs players and network settings."));
		}
		if (request.Players.size() > Launch::Game::PLAYER_MAX) {
			return(Fault(out, "There are %d players, but the maximum is %d.", int(request.Players.size()), Launch::Game::PLAYER_MAX));
		}
		for (std::size_t index = 0; index < request.Players.size(); index++) {
			Launch::Message::Player const & player = request.Players[index];
			if (player.Name.empty() || player.Name.size() > G::NAME_LENGTH_MAX) {
				return(Fault_At(out, int(index), "name", "The name of player %d must have 1 to %d bytes.", int(index), G::NAME_LENGTH_MAX));
			}
			for (std::size_t other = 0; other < index; other++) {
				// The name decides which house of the saved game a player gets.
				if (Same_Name(request.Players[other].Name, player.Name)) {
					return(Fault_At(out, int(index), "name", "Players %d and %d have the same name.", int(other), int(index)));
				}
			}
		}

		Launch::Message::Session const & session = request.Session;
		if (!session.LocalPlayer || *session.LocalPlayer >= request.Players.size()) {
			return(Fault_At(out, -1, "session.local_player", "local_player is missing or isn't one of the players."));
		}

		std::vector<bool> const humans(request.Players.size(), true);
		NetworkType taken;
		if (!Take_Network(*request.Network, humans, *session.LocalPlayer, taken, out)) {
			return(false);
		}
		machine.Network = std::move(taken);
		machine.LocalPlayer = int(*session.LocalPlayer);
	}

	*this = std::move(machine);
	return(true);
}
