/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

// Tests the [Powerups] value reader on both layouts: Tiberian Sun's shares,animation,data and
// Red Alert 2's shares,animation,water,data.
//
// Needs no game data.

#include "powerup.h"

#include "doctest/doctest.h"

#include <optional>
#include <string>


namespace {

std::optional<std::string> RequestedAnim;

// Every name maps to one animation, so a read animation shows as the name asked for here.
AnimType const READ_ANIM = ANIM_FIRST;

// Marker values that no line in these tests sets, so a field a line leaves out keeps its marker.
int const KEPT_SHARES = -1;
AnimType const KEPT_ANIM = ANIM_NONE;
double const KEPT_DATA = -1.0;


PowerupStruct Read(char const * value)
{
	PowerupStruct entry;
	entry.Shares = KEPT_SHARES;
	entry.Anim = KEPT_ANIM;
	entry.Data = KEPT_DATA;
	entry.IsWaterAllowed = true;

	RequestedAnim.reset();
	entry.Read(value);
	return(entry);
}


struct ExpectedLine {
	char const * Value;
	int Shares;
	char const * Anim;
	double Data;
};


void Check_Tiberian_Sun_Line(ExpectedLine const & expected)
{
	CAPTURE(expected.Value);
	PowerupStruct const entry = Read(expected.Value);
	CHECK(entry.Shares == expected.Shares);
	CHECK(entry.Anim == READ_ANIM);
	CHECK(RequestedAnim == std::string(expected.Anim));
	CHECK_FALSE(entry.IsWaterAllowed);
	CHECK(entry.Data == expected.Data);
}

}


AnimType Anim_From_Name(char const * name)
{
	RequestedAnim = name;
	return(READ_ANIM);
}


TEST_CASE("Every stock Tiberian Sun line reads as shares, animation and value")
{
	// The values of the shipped rules.ini [Powerups] section, as the INI reader returns them.
	ExpectedLine const lines[] = {
		{"33,ARMOR,0.5", 33, "ARMOR", 0.5},
		{"20,CLOAK", 20, "CLOAK", KEPT_DATA},
		{"5,SHROUDX", 5, "SHROUDX", KEPT_DATA},
		{"38,<none>,500", 38, "<none>", 500.0},
		{"28,FIREPOWR,2.0", 28, "FIREPOWR", 2.0},
		{"23,HEALALL", 23, "HEALALL", KEPT_DATA},
		{"13,MLTIMISL", 13, "MLTIMISL", KEPT_DATA},
		{"55,MONEY,2000", 55, "MONEY", 2000.0},
		{"25,<none>,600", 25, "<none>", 600.0},
		{"8,REVEAL", 8, "REVEAL", KEPT_DATA},
		{"30,ARMOR,1.7", 30, "ARMOR", 1.7},
		{"45,<none>", 45, "<none>", KEPT_DATA},
		{"40,<none>", 40, "<none>", KEPT_DATA},
		{"10,ARMOR,1.0", 10, "ARMOR", 1.0},
		{"15,VETERAN,1", 15, "VETERAN", 1.0},
		{"0,<none>", 0, "<none>", KEPT_DATA},
		{"18,<none>,100", 18, "<none>", 100.0},
		{"35,<none>", 35, "<none>", KEPT_DATA},
		{"0,<none>", 0, "<none>", KEPT_DATA},
	};
	for (ExpectedLine const & expected : lines) {
		Check_Tiberian_Sun_Line(expected);
	}
}


TEST_CASE("A missing entry reads as no shares and no animation")
{
	Check_Tiberian_Sun_Line({"0,NONE", 0, "NONE", KEPT_DATA});
}


TEST_CASE("A Red Alert 2 line reads the water column and the value after it")
{
	PowerupStruct entry = Read("10,ARMOR,yes,1.5");
	CHECK(entry.Shares == 10);
	CHECK(RequestedAnim == std::string("ARMOR"));
	CHECK(entry.IsWaterAllowed);
	CHECK(entry.Data == 1.5);

	entry = Read("10,HEALALL,yes");
	CHECK(entry.IsWaterAllowed);
	CHECK(entry.Data == KEPT_DATA);

	entry = Read("20,<none>,no");
	CHECK_FALSE(entry.IsWaterAllowed);
	CHECK(entry.Data == KEPT_DATA);

	entry = Read("0,<none>,no,600");
	CHECK_FALSE(entry.IsWaterAllowed);
	CHECK(entry.Data == 600.0);
}


TEST_CASE("The water column is yes, no, true or false in any case")
{
	CHECK(Read("1,A,YES,2").IsWaterAllowed);
	CHECK(Read("1,A,True,2").IsWaterAllowed);
	CHECK_FALSE(Read("1,A,nO,2").IsWaterAllowed);
	CHECK_FALSE(Read("1,A,FALSE,2").IsWaterAllowed);
	CHECK(Read("1,A,FALSE,2").Data == 2.0);
}


TEST_CASE("A number or any other word in the third field is the Tiberian Sun value")
{
	PowerupStruct entry = Read("1,A,1,2");
	CHECK_FALSE(entry.IsWaterAllowed);
	CHECK(entry.Data == 1.0);

	entry = Read("1,A,0,2");
	CHECK_FALSE(entry.IsWaterAllowed);
	CHECK(entry.Data == 0.0);

	entry = Read("1,A,0.5");
	CHECK_FALSE(entry.IsWaterAllowed);
	CHECK(entry.Data == 0.5);

	entry = Read("1,A,y,2");
	CHECK_FALSE(entry.IsWaterAllowed);
	CHECK(entry.Data == 0.0);

	entry = Read("1,A,yess");
	CHECK_FALSE(entry.IsWaterAllowed);
	CHECK(entry.Data == 0.0);
}


TEST_CASE("Spaces around a field are ignored")
{
	PowerupStruct const entry = Read(" 10 , ARMOR ,  yes ,\t1.5 ");
	CHECK(entry.Shares == 10);
	CHECK(RequestedAnim == std::string("ARMOR"));
	CHECK(entry.IsWaterAllowed);
	CHECK(entry.Data == 1.5);

	Read("10,  ARMOR ");
	CHECK(RequestedAnim == std::string("ARMOR"));
}


TEST_CASE("A percent value is divided by 100 in either layout")
{
	CHECK(Read("33,ARMOR,50%").Data == 0.5);
	CHECK(Read("33,ARMOR,yes,50%").Data == 0.5);
}


TEST_CASE("Fields left off keep their settings, except that water becomes no")
{
	PowerupStruct entry = Read("");
	CHECK(entry.Shares == KEPT_SHARES);
	CHECK(entry.Anim == KEPT_ANIM);
	CHECK_FALSE(RequestedAnim.has_value());
	CHECK_FALSE(entry.IsWaterAllowed);
	CHECK(entry.Data == KEPT_DATA);

	entry = Read("7");
	CHECK(entry.Shares == 7);
	CHECK(entry.Anim == KEPT_ANIM);
	CHECK_FALSE(RequestedAnim.has_value());

	entry = Read("7,ARMOR,yes,");
	CHECK(entry.IsWaterAllowed);
	CHECK(entry.Data == KEPT_DATA);
}


TEST_CASE("An empty field is skipped and the later fields move left")
{
	PowerupStruct entry = Read("40,,500");
	CHECK(entry.Shares == 40);
	CHECK(RequestedAnim == std::string("500"));
	CHECK(entry.Data == KEPT_DATA);

	entry = Read(",,40,MONEY,,yes,,2");
	CHECK(entry.Shares == 40);
	CHECK(RequestedAnim == std::string("MONEY"));
	CHECK(entry.IsWaterAllowed);
	CHECK(entry.Data == 2.0);
}


TEST_CASE("Fields after the value are ignored")
{
	PowerupStruct const entry = Read("1,A,3,4,5");
	CHECK_FALSE(entry.IsWaterAllowed);
	CHECK(entry.Data == 3.0);
}
