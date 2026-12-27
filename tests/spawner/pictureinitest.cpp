/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

// Tests map picture files: the [Picture] keys, the output path, and the players, which are listed
// as in SPAWN.INI.

#include "doctest/doctest.h"
#include "ini.h"
#include "launch/gamelaunch.h"
#include "launch/launchini.h"
#include "xstraw.h"

#include <cstring>
#include <optional>
#include <string>

namespace {

char const * const PATH = "C:\\pictures\\listed.ini";


struct ReadType {
	bool Read = false;
	Launch::Message::Picture Picture;
	std::optional<Launch::INIConfig> Players;
	std::string Fault;
};


ReadType Read(char const * text)
{
	INIClass ini;
	BufferStraw straw(text, int(std::strlen(text)));
	ini.Load(straw);

	ReadType read;
	read.Read = Launch::Read_Picture_INI(ini, PATH, read.Picture, read.Players, read.Fault);
	return(read);
}

}


TEST_CASE("a settings file names a map and a PNG file, and leaves the rest to its defaults")
{
	ReadType const read = Read("[Picture]\n"
		"Map=TERRACE.MAP\n"
		"Output=OUT\\terrace.png\n");
	REQUIRE_MESSAGE(read.Read, read.Fault);
	CHECK(read.Picture.MapPath == "TERRACE.MAP");
	CHECK(read.Picture.OutPath == "C:\\pictures\\OUT\\terrace.png");
	CHECK(!read.Picture.Game.has_value());
	CHECK(!read.Picture.ViewPlayer.has_value());
	CHECK(read.Picture.Shroud == Launch::PictureShroud::NONE);
	CHECK(read.Picture.Area == Launch::PictureArea::LOCAL);
	CHECK(read.Picture.Frames == 0);
	CHECK(!read.Players.has_value());
}


TEST_CASE("settings are read by name, whatever their case")
{
	ReadType const read = Read("[Picture]\n"
		"Map=TERRACE.MAP\n"
		"Output=D:\\previews\\terrace.png\n"
		"Shroud=player\n"
		"Seats=OBSERVER\n"
		"Area=Full\n"
		"Frames=30\n");
	REQUIRE_MESSAGE(read.Read, read.Fault);
	CHECK(read.Picture.OutPath == "D:\\previews\\terrace.png");
	CHECK(read.Picture.Shroud == Launch::PictureShroud::PLAYER);
	CHECK(read.Picture.Area == Launch::PictureArea::FULL);
	CHECK(read.Picture.Frames == 30);
	CHECK(!read.Picture.Game.has_value());
}


TEST_CASE("a settings file without a map or a PNG file, or with a value it does not take, is rejected")
{
	CHECK(Read("[Picture]\nMap=TERRACE.MAP\n").Fault == "[Picture] needs both Map= and Output=.");
	CHECK(Read("[Picture]\nOutput=a.png\n").Fault == "[Picture] needs both Map= and Output=.");
	CHECK(Read("[Picture]\nMap=A.MAP\nOutput=a.png\nShroud=Some\n").Fault == "[Picture] Shroud=Some is not one of the values it accepts.");
	CHECK(Read("[Picture]\nMap=A.MAP\nOutput=a.png\nSeats=All\n").Fault == "[Picture] Seats=All is not one of the values it accepts.");
	CHECK(Read("[Picture]\nMap=A.MAP\nOutput=a.png\nArea=Half\n").Fault == "[Picture] Area=Half is not one of the values it accepts.");
	CHECK(Read("[Picture]\nMap=A.MAP\nOutput=a.png\nFrames=-1\n").Fault == "[Picture] Frames=-1 is negative.");
}


TEST_CASE("listed players use SPAWN.INI's format, and the local player is the view player")
{
	ReadType const read = Read("[Picture]\n"
		"Map=TERRACE.MAP\n"
		"Output=a.png\n"
		"Seats=Listed\n"
		"\n"
		"[Settings]\n"
		"Name=Alpha\n"
		"Side=0\n"
		"Color=5\n"
		"Seed=777\n"
		"AIPlayers=1\n"
		"MCVRedeploy=No\n"
		"\n"
		"[Other1]\n"
		"Name=Bravo\n"
		"Side=1\n"
		"Color=2\n");
	REQUIRE_MESSAGE(read.Read, read.Fault);
	REQUIRE(read.Picture.Game.has_value());

	Launch::Message::Game const & game = *read.Picture.Game;
	CHECK(game.Kind == Launch::GameKind::MULTIPLAYER);
	CHECK(game.Seed == std::optional<std::uint32_t>(777));
	REQUIRE(game.Players.size() == 3);
	CHECK(game.Players[0].Human);
	CHECK(game.Players[1].Human);
	CHECK(!game.Players[2].Human);
	CHECK(game.Players[0].Name == "Bravo");
	CHECK(game.Players[1].Name == "Alpha");
	CHECK(read.Picture.ViewPlayer == std::optional<std::uint32_t>(1));

	// The match options have the same defaults and limits as in SPAWN.INI.
	Launch::Game taken;
	std::string fault;
	REQUIRE_MESSAGE(taken.From_Message(game, Launch::Game::LimitsType{ 2, 8, 1, 50 }, fault), fault);
	CHECK(!taken.Options.MCVRedeploy);
	CHECK(taken.Options.BridgeDestruction);
	CHECK(taken.Options.SurrenderOnDisconnect);

	REQUIRE(read.Players.has_value());
	CHECK(read.Players->File == "listed.ini");
	CHECK_MESSAGE(Launch::Check_Listed_Players(*read.Players, fault), fault);
}


TEST_CASE("Seed=0 means that the file gives no seed")
{
	ReadType const read = Read("[Picture]\nMap=A.MAP\nOutput=a.png\nSeats=Listed\n"
		"[Settings]\nName=Alpha\nSide=0\nColor=0\n"
		"[Other1]\nName=Bravo\nSide=1\nColor=1\n");
	REQUIRE_MESSAGE(read.Read, read.Fault);
	REQUIRE(read.Picture.Game.has_value());
	CHECK(read.Picture.Game->Kind == Launch::GameKind::MULTIPLAYER);
	CHECK(!read.Picture.Game->Seed.has_value());
}


// Reading the file succeeds, because the players don't matter if the map is a mission.
std::string Players_Fault(char const * text)
{
	ReadType const read = Read(text);
	REQUIRE_MESSAGE(read.Read, read.Fault);
	REQUIRE(read.Players.has_value());

	std::string fault;
	CHECK(!Launch::Check_Listed_Players(*read.Players, fault));
	return(fault);
}


TEST_CASE("invalid listed players are rejected with the section and key at fault")
{
	CHECK(Players_Fault("[Picture]\nMap=A.MAP\nOutput=a.png\nSeats=Listed\n"
		"[Settings]\nName=Alpha\nAIPlayers=9\n") == "listed.ini [Settings] AIPlayers: 9 is outside 0 to 7, the free seats.");

	CHECK(Players_Fault("[Picture]\nMap=A.MAP\nOutput=a.png\nSeats=Listed\n"
		"[Settings]\nLoadSaveGame=Yes\nSaveGameName=SAVEGAME.001\n") == "listed.ini loads a saved game.");

	CHECK(Players_Fault("[Picture]\nMap=A.MAP\nOutput=a.png\nSeats=Listed\n"
		"[Settings]\nReplayFile=a.cncr\n") == "listed.ini plays a replay.");
}
