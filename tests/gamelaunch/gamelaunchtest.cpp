/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

// Tests the rules a launch request is checked by, without the engine or game data: what is
// rejected, what is accepted, and the bytes an accepted game encodes to.

#include "doctest/doctest.h"
#include "launch/gamelaunch.h"
#include "proto/wire.h"

#include <algorithm>
#include <optional>
#include <string>
#include <utility>
#include <vector>

using Launch::GameKind;

namespace {

Launch::Game::LimitsType const LIMITS = { 2, 16, 4, 50 };


Launch::Message::Player Human(char const * name, int color)
{
	Launch::Message::Player player;
	player.Name = name;
	player.Human = true;
	player.Color = color;
	return(player);
}


Launch::Message::Player Computer(int color = -1)
{
	Launch::Message::Player player;
	player.Country = -1;
	player.Color = color;
	player.Start = -1;
	return(player);
}


Launch::Message::Option Flag(char const * key, bool value)
{
	Launch::Message::Option option;
	option.Key = key;
	option.Value = value;
	return(option);
}


Launch::Message::Option Number(char const * key, std::int64_t value)
{
	Launch::Message::Option option;
	option.Key = key;
	option.Value = value;
	return(option);
}


Launch::Message::Game Skirmish(void)
{
	Launch::Message::Game launch;
	launch.Kind = GameKind::SKIRMISH;
	launch.Players = { Human("Alpha", 3), Computer(), Computer(5) };
	return(launch);
}


Launch::Message::Game Match(void)
{
	Launch::Message::Game launch;
	launch.Kind = GameKind::MULTIPLAYER;
	launch.Seed = 0;
	launch.Players = { Human("Alpha", 1), Human("Bravo", 4), Computer() };
	return(launch);
}


Launch::Message::Game Campaign(void)
{
	Launch::Message::Game launch;
	launch.Kind = GameKind::CAMPAIGN;
	launch.Players = { Human("Commander", -1) };
	launch.Players[0].Country = -1;
	return(launch);
}


std::string Rejection(Launch::Message::Game const & launch)
{
	Launch::Game game;
	std::string fault;
	bool const taken = game.From_Message(launch, LIMITS, fault);
	CHECK_MESSAGE(!taken, "the launch was accepted");
	CHECK(!fault.empty());
	return(fault);
}


Launch::Game Accepted(Launch::Message::Game const & launch)
{
	Launch::Game game;
	std::string fault;
	bool const taken = game.From_Message(launch, LIMITS, fault);
	CHECK_MESSAGE(taken, fault);
	return(game);
}


Launch::Message::Play Play_Request(Launch::Message::Game const & launch)
{
	Launch::Message::Play request;
	request.Game = launch;
	request.MapPath = "maps/two.map";
	request.Session.LocalPlayer = 0;
	if (launch.Kind == GameKind::MULTIPLAYER) {
		Launch::Message::Network network;
		network.Port = 1234;
		Launch::Message::Peer peer;
		peer.Player = 1;
		peer.Address = "10.0.0.2";
		peer.Port = 1235;
		network.Peers = { peer };
		request.Network = network;
	}
	return(request);
}


Launch::Message::Picture Picture_Of(std::optional<Launch::Message::Game> const & game, std::uint32_t view_player, bool player_shroud, char const * map)
{
	Launch::Message::Picture picture;
	picture.MapPath = map;
	picture.OutPath = "out.png";
	picture.Game = game;
	picture.ViewPlayer = view_player;
	picture.Shroud = player_shroud ? Launch::PictureShroud::PLAYER : Launch::PictureShroud::NONE;
	return(picture);
}


std::string Machine_Rejection(Launch::Message::Play const & request)
{
	Launch::Game const game = Accepted(request.Game);
	Launch::Machine machine;
	std::string fault;
	bool const taken = machine.From_Request(request, game, fault);
	CHECK_MESSAGE(!taken, "the request was accepted");
	CHECK(!fault.empty());
	return(fault);
}

}


TEST_CASE("the option table is in ascending key order and names each key once")
{
	auto const table = Launch::Game::Option_Table();
	REQUIRE(table.size() == 26);
	for (std::size_t index = 1; index < table.size(); index++) {
		CHECK_MESSAGE(std::string(table[index - 1].Key) < std::string(table[index].Key), table[index].Key);
	}
}


TEST_CASE("a skirmish, a multiplayer game, and a campaign that keep the rules are accepted")
{
	Launch::Game const skirmish = Accepted(Skirmish());
	CHECK(skirmish.Human_Count() == 1);
	CHECK(skirmish.Players.size() == 3);
	CHECK(skirmish.Options.Credits == 10000);
	CHECK(skirmish.Options.SurrenderOnDisconnect);

	Launch::Game const match = Accepted(Match());
	CHECK(match.Human_Count() == 2);
	CHECK(match.Seed == std::optional<std::uint32_t>(0));

	// A campaign's country and color are ignored, so -1 is accepted there.
	Launch::Message::Game campaign = Campaign();
	campaign.Options = { Number("Campaign", 3), Number("GameSpeed", 6) };
	campaign.GlobalFlags = { 0, 49 };
	Launch::Game const mission = Accepted(campaign);
	CHECK(mission.Options.Campaign == 3);
	CHECK(mission.GlobalFlags == std::vector<int>{ 0, 49 });
	CHECK(mission.Options.GameSpeed == 6);
}


TEST_CASE("the kind of game must match the number of human players")
{
	Launch::Message::Game launch = Skirmish();
	launch.Kind = GameKind::UNKNOWN;
	Rejection(launch);

	launch = Skirmish();
	launch.Kind = GameKind::MULTIPLAYER;
	launch.Seed = 1;
	Rejection(launch);

	launch = Match();
	launch.Kind = GameKind::SKIRMISH;
	Rejection(launch);

	// An observer counts as a human player.
	launch = Skirmish();
	launch.Players.insert(launch.Players.begin() + 1, Human("Watcher", 4));
	launch.Players[1].Observer = true;
	Rejection(launch);

	launch = Skirmish();
	launch.Players = { Computer(), Computer() };
	Rejection(launch);

	launch = Campaign();
	launch.Players.push_back(Computer());
	Rejection(launch);
}


TEST_CASE("a multiplayer game needs a seed and takes 0 as one")
{
	Launch::Message::Game launch = Match();
	launch.Seed.reset();
	Rejection(launch);
	launch.Seed = 0;
	Accepted(launch);
}


TEST_CASE("a launch lists at most eight players")
{
	Launch::Message::Game launch = Skirmish();
	while (launch.Players.size() < 9) {
		launch.Players.push_back(Computer());
	}
	Rejection(launch);
	launch.Players.pop_back();
	Accepted(launch);
}


TEST_CASE("a player's name, observer flag, and ai_level are checked")
{
	Launch::Message::Game launch = Skirmish();
	launch.Players[0].Name.assign(64, 'n');
	Rejection(launch);
	launch.Players[0].Name.assign(63, 'n');
	Accepted(launch);

	launch = Skirmish();
	launch.Players[0].Name.clear();
	Rejection(launch);

	// A computer player may be unnamed.
	launch = Skirmish();
	CHECK(launch.Players[1].Name.empty());
	Accepted(launch);

	launch = Skirmish();
	launch.Players[1].Observer = true;
	Rejection(launch);

	launch = Skirmish();
	launch.Players[0].AILevel = 0;
	Rejection(launch);

	launch = Skirmish();
	launch.Players[1].AILevel = 2;
	Accepted(launch);
	launch.Players[1].AILevel = 3;
	Rejection(launch);
	launch.Players[1].AILevel = -1;
	Rejection(launch);
}


TEST_CASE("country, color, and start must be in range, and any player may ask for random")
{
	Launch::Message::Game launch = Skirmish();
	launch.Players[1].Country = 2;
	Rejection(launch);
	launch.Players[1].Country = 1;
	Accepted(launch);

	launch = Skirmish();
	launch.Players[1].Color = 16;
	Rejection(launch);

	launch = Skirmish();
	launch.Players[1].Start = 8;
	Rejection(launch);
	launch.Players[1].Start = -2;
	Rejection(launch);
	launch.Players[1].Start = 7;
	Accepted(launch);

	launch = Skirmish();
	launch.Players[0].Country = -1;
	launch.Players[0].Color = -1;
	Accepted(launch);
	launch.Players[0].Country = -2;
	Rejection(launch);
}


TEST_CASE("human players come first and ask for different colors")
{
	Launch::Message::Game launch = Match();
	std::swap(launch.Players[1], launch.Players[2]);
	Rejection(launch);

	// A player's house is its position, whatever order the colors come in.
	launch = Match();
	std::swap(launch.Players[0], launch.Players[1]);
	Accepted(launch);

	launch = Match();
	launch.Players[1].Color = launch.Players[0].Color;
	Rejection(launch);

	launch.Players[0].Color = -1;
	launch.Players[1].Color = -1;
	Accepted(launch);
}


TEST_CASE("allies are other players that are not observers, ascending, each once")
{
	Launch::Message::Game launch = Skirmish();
	launch.Players[0].Allies = { 1, 2 };
	Accepted(launch);

	launch.Players[0].Allies = { 2, 1 };
	Rejection(launch);
	launch.Players[0].Allies = { 1, 1 };
	Rejection(launch);
	launch.Players[0].Allies = { 0 };
	Rejection(launch);
	launch.Players[0].Allies = { 3 };
	Rejection(launch);

	launch = Match();
	launch.Players.insert(launch.Players.begin() + 2, Human("Watcher", 9));
	launch.Players[2].Observer = true;
	Accepted(launch);
	launch.Players[0].Allies = { 2 };
	Rejection(launch);
}


TEST_CASE("an option the engine does not read, of the wrong type or kind, or set twice is rejected")
{
	Launch::Message::Game launch = Skirmish();
	launch.Options = { Flag("Crates", true), Number("Credits", 5000) };
	Launch::Game const game = Accepted(launch);
	CHECK(game.Options.Crates);
	CHECK(game.Options.Credits == 5000);

	launch.Options = { Number("AIPlayers", 2) };
	Rejection(launch);

	launch.Options = { Number("Crates", 1) };
	Rejection(launch);
	launch.Options = { Flag("Credits", true) };
	Rejection(launch);
	Launch::Message::Option text;
	text.Key = "Credits";
	text.Value = std::string("5000");
	launch.Options = { text };
	Rejection(launch);
	Launch::Message::Option unset;
	unset.Key = "Credits";
	launch.Options = { unset };
	Rejection(launch);

	launch.Options = { Number("Campaign", 0) };
	Rejection(launch);
	launch.Options.clear();
	launch.GlobalFlags = { 0 };
	Rejection(launch);

	launch = Campaign();
	launch.Options = { Flag("Crates", true) };
	Rejection(launch);
	launch.Options = { Number("Credits", 5000) };
	Rejection(launch);

	launch = Skirmish();
	launch.Options = { Flag("Bases", false), Flag("Bases", false) };
	Rejection(launch);
}


TEST_CASE("an option value outside what the engine accepts is rejected")
{
	Launch::Message::Game launch = Skirmish();
	launch.Options = { Number("GameSpeed", 7) };
	Rejection(launch);
	launch.Options = { Number("AIDifficulty", 3) };
	Rejection(launch);
	launch.Options = { Number("Credits", std::int64_t(1) << 31) };
	Rejection(launch);

	launch = Campaign();
	launch.Options = { Number("Campaign", 4) };
	Rejection(launch);
	launch.Options = { Number("Campaign", -1) };
	Accepted(launch);
	launch.Options.clear();
	launch.GlobalFlags = { 50 };
	Rejection(launch);
	launch.GlobalFlags = { 3, 3 };
	Rejection(launch);
	launch.GlobalFlags = { 4, 3 };
	Rejection(launch);
	launch.GlobalFlags.clear();
	launch.Options = { Number("CampaignPlayerDifficulty", 3) };
	Rejection(launch);
}


TEST_CASE("an accepted launch encodes to the same bytes whatever order its options came in")
{
	Launch::Message::Game forward = Match();
	forward.Options = { Flag("Crates", true), Number("Credits", 7000), Flag("ShortGame", true), Number("GameSpeed", 2) };
	Launch::Message::Game backward = forward;
	std::reverse(backward.Options.begin(), backward.Options.end());

	Launch::Bytes const first = Launch::Encoded(Accepted(forward).To_Message());
	Launch::Bytes const second = Launch::Encoded(Accepted(backward).To_Message());
	CHECK(first == second);

	// Every option that applies is written, defaults included, in ascending key order.
	Launch::Message::Game const written = Accepted(forward).To_Message();
	CHECK(written.Options.size() == 23);
	for (std::size_t index = 1; index < written.Options.size(); index++) {
		CHECK(written.Options[index - 1].Key < written.Options[index].Key);
	}

	// What To_Message writes is accepted again and encodes to the same bytes.
	std::string fault;
	Launch::Game again;
	REQUIRE_MESSAGE(again.From_Message(written, LIMITS, fault), fault);
	CHECK(Launch::Encoded(again.To_Message()) == first);
}


// Values that the game could choose for the players of Match. The houses have a different order
// than the list.
std::vector<Launch::SeatType> Seats(void)
{
	return(std::vector<Launch::SeatType>{
		Launch::SeatType{ 6, "Nod", 1, 4, 2 },
		Launch::SeatType{ 4, "GDI", 0, 1, 0 },
		Launch::SeatType{ 9, "GDI", 0, 7, std::nullopt },
	});
}


TEST_CASE("a recorded launch lists its players and their allies by house")
{
	Launch::Message::Game launch = Accepted(Match()).To_Message();
	launch.Players[0].Allies = { 1, 2 };
	launch.Players[1].Allies = { 0 };

	std::uint32_t recorder = 99;
	Launch::Message::Game const recorded = Launch::To_Recording(launch, Seats(), 0, recorder);
	CHECK(recorder == 1);
	REQUIRE(recorded.Players.size() == 3);

	CHECK(recorded.Players[0].Name == "Bravo");
	CHECK(recorded.Players[0].House == 4);
	CHECK(recorded.Players[0].CountryName == "GDI");
	CHECK(recorded.Players[0].Allies == std::vector<std::uint32_t>{ 6 });

	CHECK(recorded.Players[1].Name == "Alpha");
	CHECK(recorded.Players[1].House == 6);
	CHECK(recorded.Players[1].ResolvedCountry == 1);
	CHECK(recorded.Players[1].ResolvedColor == 4);
	CHECK(recorded.Players[1].ResolvedStart == 2);
	CHECK(recorded.Players[1].Allies == std::vector<std::uint32_t>{ 4, 9 });

	CHECK(recorded.Players[2].House == 9);
	CHECK(!recorded.Players[2].ResolvedStart);
	CHECK(recorded.Players[2].Allies.empty());
}


TEST_CASE("a campaign launch writes the options of a campaign")
{
	Launch::Message::Game const written = Accepted(Campaign()).To_Message();
	std::vector<std::string> keys;
	for (Launch::Message::Option const & option : written.Options) {
		keys.push_back(option.Key);
	}
	CHECK(keys == std::vector<std::string>{ "Campaign", "CampaignComputerDifficulty", "CampaignPlayerDifficulty", "Firestorm", "GameSpeed" });
}


TEST_CASE("this machine's part of a play request is checked against the shared part")
{
	Launch::Game const game = Accepted(Match());
	Launch::Message::Play request = Play_Request(Match());
	request.Session.LocalPlayer = 1;
	request.Network->Peers[0].Player = 0;
	request.Network->ConnectTimeout = 30000;
	request.Session.LoadScreen.X = 12;
	Launch::Machine machine;
	std::string fault;
	REQUIRE_MESSAGE(machine.From_Request(request, game, fault), fault);
	CHECK(machine.LocalPlayer == 1);
	REQUIRE(machine.Network.has_value());
	CHECK(machine.Network->ConnectTimeout == 1875);
	CHECK(machine.Network->ReconnectTimeout == Launch::Machine::RECONNECT_TIMEOUT_DEFAULT);
	CHECK(machine.LoadScreenX == std::optional<int>(12));
	CHECK(!machine.LoadScreenY.has_value());

	request = Play_Request(Match());
	request.Fixture = Launch::Message::Fixture();
	Machine_Rejection(request);

	request = Play_Request(Match());
	request.MapPath.clear();
	Machine_Rejection(request);

	request = Play_Request(Match());
	request.Session.LocalPlayer.reset();
	Machine_Rejection(request);
	request.Session.LocalPlayer = 2;
	Machine_Rejection(request);

	request = Play_Request(Match());
	request.Network.reset();
	Machine_Rejection(request);

	request = Play_Request(Skirmish());
	request.Network = Launch::Message::Network();
	Machine_Rejection(request);

	request = Play_Request(Campaign());
	request.Session.LocalPlayer = 1;
	Machine_Rejection(request);
}


TEST_CASE("a multiplayer game is played over a network or with every player on this machine")
{
	Launch::Game const match = Accepted(Match());
	Launch::Machine machine;
	std::string fault;
	REQUIRE_MESSAGE(machine.From_Request(Play_Request(Match()), match, fault), fault);
	CHECK(!machine.Standalone);
	CHECK_MESSAGE(Launch::Can_Play_Setup(match, machine, fault), fault);

	machine.Standalone = true;
	CHECK(!Launch::Can_Play_Setup(match, machine, fault));
	CHECK(!fault.empty());

	machine.Network.reset();
	CHECK_MESSAGE(Launch::Can_Play_Setup(match, machine, fault), fault);

	machine.Standalone = false;
	CHECK(!Launch::Can_Play_Setup(match, machine, fault));

	// A skirmish or a campaign has no network.
	Launch::Game const skirmish = Accepted(Skirmish());
	CHECK_MESSAGE(Launch::Can_Play_Setup(skirmish, machine, fault), fault);
	machine.Standalone = true;
	CHECK_MESSAGE(Launch::Can_Play_Setup(skirmish, machine, fault), fault);
	CHECK_MESSAGE(Launch::Can_Play_Setup(Accepted(Campaign()), machine, fault), fault);
	machine.Network = Launch::Machine::NetworkType();
	machine.Standalone = false;
	CHECK(!Launch::Can_Play_Setup(skirmish, machine, fault));

	// The replay of a multiplayer game has no network either.
	Launch::Machine playback;
	playback.Playback = true;
	CHECK_MESSAGE(Launch::Can_Play_Setup(match, playback, fault), fault);
	playback.Network = Launch::Machine::NetworkType();
	CHECK(!Launch::Can_Play_Setup(match, playback, fault));

	// LocalPlayer has to be a human player.
	machine.Network.reset();
	machine.LocalPlayer = 1;
	CHECK(!Launch::Can_Play_Setup(skirmish, machine, fault));
}


TEST_CASE("a picture shows a campaign mission, the listed players, or one observer, all on this machine")
{
	std::optional<Launch::Message::Game> const none;
	Launch::Game game;
	Launch::Machine machine;
	std::string fault;

	// The players in the request are ignored for a campaign map.
	REQUIRE_MESSAGE(Launch::Set_Up_Picture(Picture_Of(Match(), 1, true, "GDI1A.MAP"), true, LIMITS, game, machine, fault), fault);
	CHECK(game.Kind == GameKind::CAMPAIGN);
	CHECK(game.Players.size() == 1);
	CHECK(game.Seed == std::optional<std::uint32_t>(1));
	CHECK(game.Options.Campaign == -1);
	CHECK(machine.Standalone);
	CHECK(!machine.Network.has_value());
	CHECK(machine.LocalPlayer == 0);
	CHECK(machine.MapPath == "GDI1A.MAP");

	// Without players, an observer watches an empty match.
	REQUIRE_MESSAGE(Launch::Set_Up_Picture(Picture_Of(none, 0, false, "TERRACE.MAP"), false, LIMITS, game, machine, fault), fault);
	CHECK(game.Kind == GameKind::SKIRMISH);
	REQUIRE(game.Players.size() == 1);
	CHECK(game.Players[0].Human);
	CHECK(game.Players[0].Observer);
	CHECK(game.Players[0].Country == 0);
	CHECK(game.Players[0].Color == 0);
	CHECK(!game.Options.Bases);
	CHECK(!game.Options.Crates);
	CHECK(!game.Options.FogOfWar);
	CHECK(game.Options.UnitCount == 0);
	CHECK(game.Seed == std::optional<std::uint32_t>(1));
	CHECK(machine.Standalone);
	CHECK(Launch::Can_Play_Setup(game, machine, fault));

	// The observer is the only player.
	CHECK(!Launch::Set_Up_Picture(Picture_Of(none, 1, false, "TERRACE.MAP"), false, LIMITS, game, machine, fault));
	CHECK(!fault.empty());

	// An observer has no shroud.
	CHECK(!Launch::Set_Up_Picture(Picture_Of(none, 0, true, "TERRACE.MAP"), false, LIMITS, game, machine, fault));
	CHECK(!fault.empty());

	// All listed players are on this computer, and the seed of the request is used.
	Launch::Message::Game listed = Match();
	listed.Seed = 777;
	REQUIRE_MESSAGE(Launch::Set_Up_Picture(Picture_Of(listed, 1, true, "TERRACE.MAP"), false, LIMITS, game, machine, fault), fault);
	CHECK(game.Kind == GameKind::MULTIPLAYER);
	CHECK(game.Players.size() == 3);
	CHECK(game.Seed == std::optional<std::uint32_t>(777));
	CHECK(machine.LocalPlayer == 1);
	CHECK(machine.Standalone);
	CHECK(!machine.Network.has_value());
	CHECK(Launch::Can_Play_Setup(game, machine, fault));

	Launch::Message::Game unseeded = Skirmish();
	REQUIRE_MESSAGE(Launch::Set_Up_Picture(Picture_Of(unseeded, 0, false, "TERRACE.MAP"), false, LIMITS, game, machine, fault), fault);
	CHECK(game.Seed == std::optional<std::uint32_t>(1));

	// The view player has to be a human player, and not an observer if the shroud is drawn.
	Launch::Game const kept = game;
	CHECK(!Launch::Set_Up_Picture(Picture_Of(listed, 2, false, "TERRACE.MAP"), false, LIMITS, game, machine, fault));
	CHECK(game.Players.size() == kept.Players.size());
	CHECK(!Launch::Set_Up_Picture(Picture_Of(listed, 3, false, "TERRACE.MAP"), false, LIMITS, game, machine, fault));
	listed.Players[1].Observer = true;
	CHECK_MESSAGE(Launch::Set_Up_Picture(Picture_Of(listed, 1, false, "TERRACE.MAP"), false, LIMITS, game, machine, fault), fault);
	CHECK(!Launch::Set_Up_Picture(Picture_Of(listed, 1, true, "TERRACE.MAP"), false, LIMITS, game, machine, fault));

	// The rules of launch.proto count for listed players too.
	Launch::FaultSite site;
	listed = Match();
	listed.Players[1].Color = 99;
	CHECK(!Launch::Set_Up_Picture(Picture_Of(listed, 0, false, "TERRACE.MAP"), false, LIMITS, game, machine, fault, &site));
	CHECK(site.Player == 1);
	CHECK(site.Field == "color");
	CHECK(!Launch::Set_Up_Picture(Picture_Of(Campaign(), 0, false, "TERRACE.MAP"), false, LIMITS, game, machine, fault));
}


TEST_CASE("the network part names every other human player once and a usable address")
{
	Launch::Message::Play request = Play_Request(Match());
	request.Network->Peers.clear();
	Machine_Rejection(request);

	request = Play_Request(Match());
	request.Network->Peers.push_back(request.Network->Peers[0]);
	Machine_Rejection(request);

	request = Play_Request(Match());
	request.Network->Peers[0].Player = 2;
	Machine_Rejection(request);

	request = Play_Request(Match());
	request.Network->Peers[0].Address = "0.0.0.0";
	Machine_Rejection(request);

	request = Play_Request(Match());
	request.Network->Port = 0;
	Machine_Rejection(request);

	// Through a tunnel a port is a tunnel number, which may be negative, and addresses are ignored.
	request = Play_Request(Match());
	request.Network->Tunnel = Launch::Message::Tunnel{ "203.0.113.5", 50000, {} };
	request.Network->Port = -7;
	request.Network->Peers[0].Port = -9;
	request.Network->Peers[0].Address.clear();
	Launch::Game const game = Accepted(Match());
	Launch::Machine machine;
	std::string fault;
	CHECK_MESSAGE(machine.From_Request(request, game, fault), fault);

	request.Network->Tunnel->Port = 0;
	Machine_Rejection(request);
	request.Network->Tunnel = Launch::Message::Tunnel{ "", 50000, {} };
	Machine_Rejection(request);
}


TEST_CASE("a wait is converted to 16 ms ticks and kept within the game's bounds")
{
	CHECK(Launch::Machine::Timeout_Ticks(0, 3600) == 3600);
	CHECK(Launch::Machine::Timeout_Ticks(57600, 3600) == 3600);
	CHECK(Launch::Machine::Timeout_Ticks(57615, 3600) == 3600);
	CHECK(Launch::Machine::Timeout_Ticks(1, 3600) == 60);
	CHECK(Launch::Machine::Timeout_Ticks(4000000000u, 3600) == 36000);
}


namespace {

Launch::Message::Request Request_Of(Launch::Verb verb)
{
	Launch::Message::Request request;
	request.Version = Launch::REQUEST_VERSION;
	request.Verb = std::move(verb);
	request.ResultPath = "result.bin";
	request.RequestId = "match-17";
	return(request);
}


std::string Request_Rejection(Launch::RequestFault fault, Launch::Message::Request const & request)
{
	std::string rejection;
	CHECK_MESSAGE(!Launch::Can_Run_Request(fault, request, rejection), "the request was accepted");
	return(rejection);
}

}


TEST_CASE("a play request, a load request and a picture request are run")
{
	std::string rejection = "untouched";
	CHECK_MESSAGE(Launch::Can_Run_Request(Launch::RequestFault::NONE, Request_Of(Play_Request(Skirmish())), rejection), rejection);
	CHECK(rejection.empty());

	Launch::Message::Load load;
	load.Save = "SAVEGAME.001";
	CHECK_MESSAGE(Launch::Can_Run_Request(Launch::RequestFault::NONE, Request_Of(load), rejection), rejection);

	Launch::Message::Picture picture;
	picture.MapPath = "maps/two.map";
	picture.OutPath = "two.png";
	CHECK_MESSAGE(Launch::Can_Run_Request(Launch::RequestFault::NONE, Request_Of(picture), rejection), rejection);

	picture.Game = Match();
	picture.ViewPlayer = 1;
	picture.Shroud = Launch::PictureShroud::PLAYER;
	picture.Area = Launch::PictureArea::FULL;
	picture.Frames = 30;
	CHECK_MESSAGE(Launch::Can_Run_Request(Launch::RequestFault::NONE, Request_Of(picture), rejection), rejection);
}


TEST_CASE("a request that did not decode is rejected for its fault")
{
	Launch::Message::Request request = Request_Of(Play_Request(Skirmish()));
	CHECK(Request_Rejection(Launch::RequestFault::MALFORMED, request) == "The file isn't a valid launch request.");
	CHECK(Request_Rejection(Launch::RequestFault::TEXT, request) == "The launch request contains text that isn't valid UTF-8.");
	CHECK(Request_Rejection(Launch::RequestFault::NO_VERB, request) == "The launch request doesn't contain anything that this version can start.");

	request.Version = 2;
	CHECK(Request_Rejection(Launch::RequestFault::VERSION, request) == "The launch request has version 2, but this version of the game needs version 1.");
}


TEST_CASE("a launch switch cannot be combined with another switch that starts or changes a game")
{
	for (char const * name : { "-SPAWN", "-PICTUREMAP=", "-PICTUREOUT=", "-PICTURE=", "-REPLAY=", "-VERIFYREPLAY=", "-TIME=", "-SEED" }) {
		std::string rejection;
		CHECK(!Launch::Can_Combine_Switches("-LAUNCH=", name, rejection));
		CHECK(rejection == std::string("-LAUNCH= can't be used together with ") + name + ".");
	}

	std::string rejection = "untouched";
	CHECK(!Launch::Can_Combine_Switches("-SPAWN", "-PICTUREMAP=", rejection));
	CHECK(rejection == "-SPAWN can't be used together with -PICTUREMAP=.");

	CHECK(Launch::Can_Combine_Switches("-PICTUREMAP=", nullptr, rejection));
	CHECK(rejection.empty());
}


TEST_CASE("a long fault is cut between UTF-8 characters")
{
	std::string name;
	for (int index = 0; index < 200; index++) {
		name += "\xD0\x96";
	}
	std::string fault;
	CHECK(!Launch::Fault(fault, "%s", name.c_str()));
	CHECK(fault == name.substr(0, 254));
	CHECK(!Launch::Fault(fault, "%s", name.substr(0, 200).c_str()));
	CHECK(fault == name.substr(0, 200));
}


TEST_CASE("only a picture or verify request runs headless")
{
	Launch::Message::Picture picture;
	picture.MapPath = "maps/two.map";
	picture.OutPath = "two.png";
	CHECK(Launch::Is_Headless(Request_Of(picture)));

	CHECK(!Launch::Is_Headless(Request_Of(Play_Request(Skirmish()))));
	CHECK(!Launch::Is_Headless(Request_Of(Launch::Message::Load())));
	CHECK(!Launch::Is_Headless(Request_Of(Launch::Message::Replay())));
	CHECK(Launch::Is_Headless(Request_Of(Launch::Message::Verify())));
}


TEST_CASE("a launch exits with 0 only when its result is OK")
{
	using Launch::ResultCode;

	CHECK(Launch::Exit_Code_Of(ResultCode::OK) == 0);
	for (ResultCode const code : { ResultCode::UNKNOWN, ResultCode::REJECTED, ResultCode::FAILED, ResultCode::CRASHED, ResultCode::START_MISMATCH }) {
		CHECK(Launch::Exit_Code_Of(code) == 1);
	}
}


TEST_CASE("a replay request needs a file and can set only what this version supports")
{
	CHECK(Request_Rejection(Launch::RequestFault::NONE, Request_Of(Launch::Message::Replay())) == "No replay file was given.");

	Launch::Message::Replay replay;
	replay.File = "Replays/game.cncr";
	replay.MapPath = "maps/two.map";
	std::string rejection;
	CHECK_MESSAGE(Launch::Can_Run_Request(Launch::RequestFault::NONE, Request_Of(replay), rejection), rejection);

	Launch::Message::Replay seat = replay;
	seat.WatchPlayer = 0u;
	CHECK(Request_Rejection(Launch::RequestFault::NONE, Request_Of(seat)) == "This version doesn't support watch_player.");

	Launch::Message::Replay free = replay;
	free.FreeView = true;
	CHECK(Request_Rejection(Launch::RequestFault::NONE, Request_Of(free)) == "This version doesn't support free_view.");

	Launch::Message::Replay later = replay;
	later.StartFrame = 60;
	CHECK(Request_Rejection(Launch::RequestFault::NONE, Request_Of(later)) == "This version doesn't support start_frame.");
}


TEST_CASE("a verify request needs a file")
{
	CHECK(Request_Rejection(Launch::RequestFault::NONE, Request_Of(Launch::Message::Verify())) == "No replay file was given.");

	Launch::Message::Verify verify;
	verify.File = "Replays/game.cncr";
	std::string rejection;
	CHECK_MESSAGE(Launch::Can_Run_Request(Launch::RequestFault::NONE, Request_Of(verify), rejection), rejection);
}


// LNCH as the recorder writes it, with the players sorted by house.
Launch::Message::Game Recorded_Match(void)
{
	Launch::Message::Game launch = Accepted(Match()).To_Message();
	launch.Players[0].Allies = { 1 };
	launch.Players[1].Allies = { 0 };
	for (std::size_t index = 0; index < launch.Players.size(); index++) {
		Launch::Message::Player & player = launch.Players[index];
		player.House = std::uint32_t(index);
		player.CountryName = "GDI";
		player.ResolvedCountry = 0;
		player.ResolvedColor = int(index);
		player.ResolvedStart = int(index);
	}
	return(launch);
}


TEST_CASE("a recording's launch turns back into the original request, with the recorder as the local player")
{
	Launch::Message::Game const recorded = Recorded_Match();

	Launch::Message::Game request;
	int local = -1;
	std::string fault;
	REQUIRE_MESSAGE(Launch::From_Recording(recorded, 1u, request, local, fault), fault);
	CHECK(local == 1);
	REQUIRE(request.Players.size() == recorded.Players.size());
	for (Launch::Message::Player const & player : request.Players) {
		CHECK(player.House == 0);
		CHECK(player.CountryName.empty());
		CHECK(!player.ResolvedCountry);
		CHECK(!player.ResolvedColor);
		CHECK(!player.ResolvedStart);
	}
	CHECK(request.Players[0].Allies == std::vector<std::uint32_t>{ 1 });

	// Without the values that the game chose, this is the original launch again.
	Launch::Message::Game expected = Accepted(Match()).To_Message();
	expected.Players[0].Allies = { 1 };
	expected.Players[1].Allies = { 0 };
	CHECK(Launch::Encoded(request) == Launch::Encoded(expected));
	CHECK(Launch::Encoded(Accepted(request).To_Message()) == Launch::Encoded(request));
}


TEST_CASE("allies recorded by house become positions in the player list")
{
	Launch::Message::Game recorded = Recorded_Match();
	recorded.Players[0].House = 4;
	recorded.Players[1].House = 6;
	recorded.Players[2].House = 9;
	recorded.Players[0].Allies = { 6 };
	recorded.Players[1].Allies = { 4 };

	Launch::Message::Game request;
	int local = -1;
	std::string fault;
	REQUIRE_MESSAGE(Launch::From_Recording(recorded, 0u, request, local, fault), fault);
	CHECK(request.Players[0].Allies == std::vector<std::uint32_t>{ 1 });
	CHECK(request.Players[1].Allies == std::vector<std::uint32_t>{ 0 });
}


TEST_CASE("a recording without its recorder or seed, or with an ally no player has, cannot be launched")
{
	Launch::Message::Game const recorded = Recorded_Match();
	Launch::Message::Game request;
	int local = -1;
	std::string fault;

	CHECK(!Launch::From_Recording(recorded, std::nullopt, request, local, fault));
	CHECK(fault == "The replay doesn't say which player recorded it.");
	CHECK(!Launch::From_Recording(recorded, 3u, request, local, fault));
	CHECK(fault == "The replay doesn't say which player recorded it.");

	Launch::Message::Game unseeded = recorded;
	unseeded.Seed.reset();
	CHECK(!Launch::From_Recording(unseeded, 0u, request, local, fault));
	CHECK(fault == "The replay has no seed.");

	Launch::Message::Game stray = recorded;
	stray.Players[1].Allies = { 7 };
	CHECK(!Launch::From_Recording(stray, 0u, request, local, fault));
	CHECK(fault == "Player 1 in the replay is allied with house 7, but no player has that house.");
	CHECK(request.Players.empty());
	CHECK(local == -1);
}


TEST_CASE("a play request with a fixture is rejected")
{
	Launch::Message::Play fixture = Play_Request(Skirmish());
	fixture.Fixture.emplace();
	CHECK(Request_Rejection(Launch::RequestFault::NONE, Request_Of(fixture)) == "This version doesn't support fixture.");
}


TEST_CASE("a picture request names a map and a PNG file, and a shroud and an area this version draws")
{
	Launch::Message::Picture half;
	half.MapPath = "maps/two.map";
	CHECK(Request_Rejection(Launch::RequestFault::NONE, Request_Of(half)) == "A map picture needs a map and an output file.");
	CHECK(Request_Rejection(Launch::RequestFault::NONE, Request_Of(Launch::Message::Picture())) == "A map picture needs a map and an output file.");

	Launch::Message::Picture picture = half;
	picture.OutPath = "two.png";
	picture.Shroud = Launch::PictureShroud(2);
	CHECK(Request_Rejection(Launch::RequestFault::NONE, Request_Of(picture)) == "Unknown value for shroud: 2.");

	picture.Shroud = Launch::PictureShroud::NONE;
	picture.Area = Launch::PictureArea(5);
	CHECK(Request_Rejection(Launch::RequestFault::NONE, Request_Of(picture)) == "Unknown value for area: 5.");
}


namespace {

Launch::Message::ScenarioResult Closed(Launch::ScenarioEnd end, bool joined, bool observer)
{
	Launch::Message::ScenarioResult entry = Launch::Scenario_Result("TSGM01EA.MAP");
	Launch::Close_Scenario(entry, end, joined, observer, 420);
	return(entry);
}

}


TEST_CASE("a scenario's outcome is the local player's")
{
	using Launch::GameOutcome;
	using Launch::ScenarioEnd;

	CHECK(Closed(ScenarioEnd::WON, true, false).Outcome == GameOutcome::WON);
	CHECK(Closed(ScenarioEnd::LOST, true, false).Outcome == GameOutcome::LOST);
	CHECK(Closed(ScenarioEnd::LEFT, true, false).Outcome == GameOutcome::ABORTED);
	CHECK(Closed(ScenarioEnd::WON, false, false).Completed);
	CHECK(Closed(ScenarioEnd::LOST, false, false).Completed);
	CHECK(!Closed(ScenarioEnd::LEFT, false, false).Completed);
	CHECK(Closed(ScenarioEnd::LEFT, false, false).LastFrame == std::optional<std::uint32_t>(420));

	CHECK(Closed(ScenarioEnd::WON, true, true).Outcome == GameOutcome::UNKNOWN);
	CHECK(Closed(ScenarioEnd::LOST, true, true).Outcome == GameOutcome::UNKNOWN);
	CHECK(Closed(ScenarioEnd::LEFT, true, true).Outcome == GameOutcome::UNKNOWN);
	CHECK(Closed(ScenarioEnd::WON, true, true).Completed);
}


// The machines' start wait decides whether a failure ends a running game or one that never
// started; a desync, a lost connection, and a game that never started apply to an observer too.
TEST_CASE("a network failure ends a scenario uncompleted, before or after its start")
{
	using Launch::GameOutcome;
	using Launch::ScenarioEnd;

	for (bool const observer : { false, true }) {
		CAPTURE(observer);
		CHECK(Closed(ScenarioEnd::DESYNC, true, observer).Outcome == GameOutcome::DESYNC);
		CHECK(Closed(ScenarioEnd::CONNECTION_LOST, true, observer).Outcome == GameOutcome::CONNECTION_LOST);
		CHECK(Closed(ScenarioEnd::START_MISMATCH, true, observer).Outcome == GameOutcome::DESYNC);

		for (ScenarioEnd const end : { ScenarioEnd::CONNECTION_LOST, ScenarioEnd::WAIT_CANCELLED, ScenarioEnd::START_MISMATCH }) {
			Launch::Message::ScenarioResult const entry = Closed(end, false, observer);
			CHECK(entry.Outcome == GameOutcome::NOT_STARTED);
			CHECK_MESSAGE(!entry.LastFrame.has_value(), "a game that never started has no last frame");
		}

		for (ScenarioEnd const end : { ScenarioEnd::DESYNC, ScenarioEnd::CONNECTION_LOST, ScenarioEnd::WAIT_CANCELLED, ScenarioEnd::START_MISMATCH }) {
			for (bool const joined : { false, true }) {
				CHECK(!Closed(end, joined, observer).Completed);
			}
		}
		CHECK(Closed(ScenarioEnd::DESYNC, true, observer).LastFrame == std::optional<std::uint32_t>(420));
	}

	CHECK(Closed(ScenarioEnd::WAIT_CANCELLED, true, false).Outcome == GameOutcome::ABORTED);
	CHECK(Closed(ScenarioEnd::WAIT_CANCELLED, true, true).Outcome == GameOutcome::UNKNOWN);
}


TEST_CASE("only a start mismatch before every machine joined gives the launch a code")
{
	using Launch::ResultCode;
	using Launch::ScenarioEnd;

	CHECK(Launch::Scenario_End_Code(ScenarioEnd::START_MISMATCH, false) == ResultCode::START_MISMATCH);
	CHECK(Launch::Scenario_End_Code(ScenarioEnd::START_MISMATCH, true) == ResultCode::UNKNOWN);
	for (ScenarioEnd const end : { ScenarioEnd::LEFT, ScenarioEnd::WON, ScenarioEnd::LOST, ScenarioEnd::DESYNC, ScenarioEnd::CONNECTION_LOST, ScenarioEnd::WAIT_CANCELLED }) {
		CHECK(Launch::Scenario_End_Code(end, false) == ResultCode::UNKNOWN);
	}
}


// The result repeats the request id and lists each scenario as not recorded, because recording
// is off, with no replay path.
TEST_CASE("a launch result encodes the scenarios a launch started")
{
	Launch::Message::Result result;
	result.RequestId = "match-17";
	result.Code = Launch::ResultCode::OK;

	Launch::Message::ScenarioResult first = Launch::Scenario_Result("TSGM01EA.MAP");
	Launch::Close_Scenario(first, Launch::ScenarioEnd::WON, true, false, 9000);
	result.Scenarios.push_back(first);
	result.Scenarios.push_back(Launch::Scenario_Result("TSGM02EA.MAP"));

	CHECK(first.NotRecorded == Launch::NotRecorded::DISABLED);
	CHECK(first.ReplayPath.empty());

	Launch::Bytes bytes;
	Launch::Encode(result, bytes);
	Launch::Message::Result back;
	REQUIRE(Launch::Decode(bytes, back));

	CHECK(back.RequestId == "match-17");
	CHECK(back.Code == Launch::ResultCode::OK);
	REQUIRE(back.Scenarios.size() == 2);
	CHECK(back.Scenarios[0].MapPath == "TSGM01EA.MAP");
	CHECK(back.Scenarios[0].Outcome == Launch::GameOutcome::WON);
	CHECK(back.Scenarios[0].Completed);
	CHECK(back.Scenarios[0].LastFrame == std::optional<std::uint32_t>(9000));
	CHECK(back.Scenarios[0].NotRecorded == Launch::NotRecorded::DISABLED);
	CHECK(back.Scenarios[0].ReplayPath.empty());
	CHECK(back.Scenarios[1].Outcome == Launch::GameOutcome::UNKNOWN);
	CHECK(!back.Scenarios[1].Completed);
	CHECK(!back.Scenarios[1].LastFrame.has_value());

	Launch::Bytes again;
	Launch::Encode(back, again);
	CHECK_MESSAGE(again == bytes, "the result encodes to the same bytes twice");
}


// A load request is checked without its save: the save name, the speed, and, for a save played
// against other machines, the players and how to reach them.
TEST_CASE("a load request keeps the rules of launch.proto")
{
	Launch::Message::Load load;
	load.Save = "SVGM_000.NET";
	load.Session.LocalPlayer = 1;
	load.Session.Host = true;
	load.Session.AutosaveInterval = 900;
	load.GameSpeed = 3;
	load.Players.resize(2);
	load.Players[0].Name = "First";
	load.Players[1].Name = "Second";
	load.Network.emplace();
	load.Network->Port = 50000;
	load.Network->Peers.push_back(Launch::Message::Peer{ 0, "10.0.0.7", 50001 });

	Launch::Machine machine;
	std::string fault;
	REQUIRE_MESSAGE(machine.From_Load(load, true, fault), fault);
	CHECK(machine.MapPath == "SVGM_000.NET");
	CHECK(machine.LocalPlayer == 1);
	CHECK(machine.Host);
	CHECK(machine.AutosaveInterval == 900);
	REQUIRE(machine.Network.has_value());
	CHECK(machine.Network->ConnectTimeout == Launch::Machine::CONNECT_TIMEOUT_DEFAULT);

	Launch::Machine alone;
	REQUIRE_MESSAGE(alone.From_Load(load, false, fault), fault);
	CHECK_MESSAGE(!alone.Network.has_value(), "a single-player save reads no network");
	CHECK_MESSAGE(alone.LocalPlayer == 0, "a single-player save reads no local player");

	Launch::Message::Load fast = load;
	fast.GameSpeed = 7;
	CHECK(!machine.From_Load(fast, false, fault));
	CHECK(fault == "The game speed is 7, but it must be from 0 to 6.");

	Launch::Message::Load unnamed = load;
	unnamed.Save.clear();
	CHECK(!machine.From_Load(unnamed, false, fault));
	CHECK(fault == "No saved game was given.");

	Launch::Message::Load stranger = load;
	stranger.Session.LocalPlayer = 2;
	CHECK(!machine.From_Load(stranger, true, fault));
	CHECK(fault == "local_player is missing or isn't one of the players.");

	Launch::Message::Load unreached = load;
	unreached.Network->Peers.clear();
	CHECK(!machine.From_Load(unreached, true, fault));
	CHECK(fault == "Player 0 is missing from the peers.");

	Launch::Message::Load offline = load;
	offline.Network.reset();
	CHECK(!machine.From_Load(offline, true, fault));
	CHECK(machine.MapPath == "SVGM_000.NET");
}


// A crash handler adds the report folder to bytes encoded before the crash, and the launcher
// reads them as one result.
TEST_CASE("a crash result is the result so far with the report folder added")
{
	Launch::Message::Result result;
	result.RequestId = "match-18";
	Launch::Message::ScenarioResult first = Launch::Scenario_Result("TSGM01EA.MAP");
	Launch::Close_Scenario(first, Launch::ScenarioEnd::WON, true, false, 9000);
	result.Scenarios.push_back(first);
	result.Scenarios.push_back(Launch::Scenario_Result("TSGM02EA.MAP"));

	Launch::Bytes bytes;
	Launch::Encode(Launch::Crash_Result(result), bytes);

	std::string const folder = "C:\\Games\\OpenTS\\Exceptions\\exception-20261121-101500-42";
	std::size_t length = bytes.size();
	bytes.resize(length + 256);
	REQUIRE(ProtoWire::Put_Text_Field(bytes, length, Launch::RESULT_CRASH_PATH_FIELD, folder));
	bytes.resize(length);

	Launch::Message::Result back;
	REQUIRE(Launch::Decode(bytes, back));
	CHECK(back.RequestId == "match-18");
	CHECK(back.Code == Launch::ResultCode::CRASHED);
	CHECK(back.Message == "The game crashed.");
	CHECK(back.CrashPath == folder);
	REQUIRE(back.Scenarios.size() == 2);
	CHECK(back.Scenarios[0].Outcome == Launch::GameOutcome::WON);
	CHECK_MESSAGE(back.Scenarios[1].Outcome == Launch::GameOutcome::UNKNOWN, "the scenario that crashed has no outcome");
	CHECK_MESSAGE(!back.Scenarios[1].LastFrame.has_value(), "the scenario that crashed gives no last frame");
}


namespace {

Launch::HouseEndType House_At_End(bool can_win, bool has_enemy)
{
	Launch::HouseEndType house;
	house.IsPlaying = true;
	house.CanWin = can_win;
	house.HasEnemy = has_enemy;
	return(house);
}

}


TEST_CASE("a decided game gives every house that played an outcome")
{
	using Launch::GameOutcome;
	using Launch::ScenarioEnd;

	for (ScenarioEnd const end : { ScenarioEnd::WON, ScenarioEnd::LOST }) {
		CAPTURE(int(end));
		CHECK(Launch::House_Outcome(House_At_End(true, false), end) == GameOutcome::WON);
		CHECK(Launch::House_Outcome(House_At_End(true, true), end) == GameOutcome::DRAW);
		CHECK(Launch::House_Outcome(House_At_End(false, false), end) == GameOutcome::LOST);

		Launch::HouseEndType left = House_At_End(true, false);
		left.HasLeft = true;
		CHECK_MESSAGE(Launch::House_Outcome(left, end) == GameOutcome::LOST, "a player who left doesn't win with the team");

		Launch::HouseEndType neutral = House_At_End(true, false);
		neutral.IsPlaying = false;
		CHECK(Launch::House_Outcome(neutral, end) == GameOutcome::UNKNOWN);
	}
}


TEST_CASE("the local house has the outcome of the scenario")
{
	using Launch::GameOutcome;
	using Launch::ScenarioEnd;

	Launch::HouseEndType local = House_At_End(true, true);
	local.IsLocal = true;
	CHECK(Launch::House_Outcome(local, ScenarioEnd::WON) == GameOutcome::WON);
	CHECK(Launch::House_Outcome(local, ScenarioEnd::LOST) == GameOutcome::LOST);

	Launch::HouseEndType observer = local;
	observer.IsPlaying = false;
	CHECK(Launch::House_Outcome(observer, ScenarioEnd::WON) == GameOutcome::UNKNOWN);
}


TEST_CASE("if a game isn't decided, only houses that can't win anymore have an outcome")
{
	using Launch::GameOutcome;
	using Launch::ScenarioEnd;

	for (ScenarioEnd const end : { ScenarioEnd::LEFT, ScenarioEnd::DESYNC, ScenarioEnd::CONNECTION_LOST }) {
		CAPTURE(int(end));
		CHECK(Launch::House_Outcome(House_At_End(true, true), end) == GameOutcome::UNKNOWN);
		CHECK(Launch::House_Outcome(House_At_End(true, false), end) == GameOutcome::UNKNOWN);
		CHECK(Launch::House_Outcome(House_At_End(false, true), end) == GameOutcome::LOST);

		Launch::HouseEndType left = House_At_End(true, true);
		left.IsLocal = true;
		left.HasLeft = true;
		CHECK(Launch::House_Outcome(left, end) == GameOutcome::LOST);
	}
}


TEST_CASE("in a mission, only the player's house has an outcome")
{
	using Launch::GameOutcome;
	using Launch::ScenarioEnd;

	Launch::HouseEndType house = House_At_End(true, false);
	house.IsCampaign = true;
	CHECK(Launch::House_Outcome(house, ScenarioEnd::WON) == GameOutcome::UNKNOWN);
	CHECK(Launch::House_Outcome(house, ScenarioEnd::LOST) == GameOutcome::UNKNOWN);

	house.IsLocal = true;
	CHECK(Launch::House_Outcome(house, ScenarioEnd::WON) == GameOutcome::WON);
	CHECK(Launch::House_Outcome(house, ScenarioEnd::LOST) == GameOutcome::LOST);
	house.HasLeft = true;
	CHECK(Launch::House_Outcome(house, ScenarioEnd::LEFT) == GameOutcome::UNKNOWN);
}
