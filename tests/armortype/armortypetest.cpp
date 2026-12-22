/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

// Tests the armors [ArmorTypes] adds, the values an armor takes from its base, and the damage
// multipliers a warhead reads from Verses= and Modifier.<armor>=.
//
// Needs no game data.

#include "_rtti.h"
#include "abstype.h"
#include "armortype.h"
#include "ccini.h"
#include "coord.h"
#include "crc.h"
#include "globals.h"
#include "saveload.h"
#include "savestream.h"
#include "scenario.h"
#include "tracker.h"
#include "vector.h"
#include "xstraw.h"

#include "doctest/doctest.h"

#include <cstring>
#include <string>
#include <vector>

// The parts of the engine the armor types touch and the tests do without.
DynamicVectorClass<AbstractTypeClass *> AbstractTypes;
DynamicVectorClass<ArmorTypeClass *> ArmorTypes;
ScenarioClass * Scen = NULL;
unsigned int ExpectedGameVersion = 0;
extern Coord const COORD_NONE(0, 0, 0);

int ScenarioClass::Get_Unique_ID(void)
{
	return(0);
}

template<>
TechnoClass const * Dynamic_Cast<TechnoClass const *>(AbstractClass const *)
{
	return(NULL);
}

void Detach_This_From_All(AbstractClass const *, bool)
{
}

namespace {

// Starts each test with the built-in armors and leaves no armor behind.
struct ArmorFixture
{
	ArmorFixture(void) {ArmorTypeClass::Create_Builtin();}
	~ArmorFixture(void) {Clear();}

	static void Clear(void)
	{
		while (ArmorTypes.Count()) {
			delete ArmorTypes[0];
		}
	}

	// Adds the named armors, then reads every armor's section as RulesClass::Objects does.
	void Read_Armors(std::vector<char const *> const & names, char const * text = "\n")
	{
		for (char const * name : names) {
			ArmorTypeClass::Find_Or_Make(name);
		}
		CCINIClass ini;
		Read(ini, text);
		for (int index = 0; index < ArmorTypes.Count(); index++) {
			ArmorTypes[index]->Read_INI(ini);
		}
	}

	// Reads [WH] in the order WarheadTypeClass::Read_INI does.
	void Read_Warhead(char const * text)
	{
		CCINIClass ini;
		Read(ini, text);
		Modifiers.Read_List(ini.Get_String("WH", "Verses"));
		Modifiers.Read_Keys(ini, "WH", "Modifier");
	}

	double Against(char const * name) const
	{
		ArmorType const armor = ArmorTypeClass::From_Name(name);
		REQUIRE(armor != ARMOR_INVALID);
		return(Modifiers.Against(armor));
	}

	static void Read(CCINIClass & ini, char const * text)
	{
		BufferStraw straw(text, (int)std::strlen(text));
		ini.INIClass::Load(straw, false);
	}

	ArmorModifiers Modifiers;
};


ArmorType Base_Of(char const * name)
{
	return(ArmorTypes[ArmorTypeClass::From_Name(name)]->BaseArmor);
}


int CRC_Of(char const * name)
{
	CRCEngine crc;
	ArmorTypes[ArmorTypeClass::From_Name(name)]->Compute_CRC(crc);
	return(crc());
}

}


TEST_CASE_FIXTURE(ArmorFixture, "the built-in armors come first")
{
	REQUIRE(ArmorTypes.Count() == ARMOR_COUNT);
	CHECK(std::string(ArmorTypes[ARMOR_NONE]->Name()) == "none");
	CHECK(std::string(ArmorTypes[ARMOR_WOOD]->Name()) == "wood");
	CHECK(std::string(ArmorTypes[ARMOR_ALUMINUM]->Name()) == "light");
	CHECK(std::string(ArmorTypes[ARMOR_STEEL]->Name()) == "heavy");
	CHECK(std::string(ArmorTypes[ARMOR_CONCRETE]->Name()) == "concrete");
}


TEST_CASE_FIXTURE(ArmorFixture, "added armors follow the built-in ones and names ignore case")
{
	Read_Armors({"plate", "foam", "HEAVY", "Plate", "none"});
	REQUIRE(ArmorTypes.Count() == ARMOR_COUNT + 2);
	CHECK(std::string(ArmorTypes[5]->Name()) == "plate");
	CHECK(std::string(ArmorTypes[6]->Name()) == "foam");
	CHECK(ArmorTypeClass::From_Name("PLATE") == 5);
	CHECK(ArmorTypeClass::From_Name("heavy") == ARMOR_STEEL);
	CHECK(ArmorTypeClass::From_Name("none") == ARMOR_NONE);
	CHECK(ArmorTypeClass::From_Name("missing") == ARMOR_INVALID);
}


TEST_CASE_FIXTURE(ArmorFixture, "an armor's section gives it a full name")
{
	Read_Armors({"plate"}, "[plate]\nName=Composite Plate\n");
	CHECK(std::string(ArmorTypes[5]->Full_Name()) == "Composite Plate");
	CHECK(std::string(ArmorTypes[5]->Name()) == "plate");
}


TEST_CASE_FIXTURE(ArmorFixture, "Verses sets the armors as a list")
{
	for (int armor = ARMOR_FIRST; armor < ARMOR_COUNT; armor++) {
		CHECK(Modifiers.Against(ArmorType(armor)) == 1.0);
	}

	Read_Warhead("[WH]\nVerses=100%,80%,0.6,40%,20%,10%,5%\n");
	CHECK(Modifiers.Against(ARMOR_NONE) == 100 * 0.01);
	CHECK(Modifiers.Against(ARMOR_WOOD) == 80 * 0.01);
	CHECK(Modifiers.Against(ARMOR_ALUMINUM) == 0.6);
	CHECK(Modifiers.Against(ARMOR_STEEL) == 40 * 0.01);
	CHECK(Modifiers.Against(ARMOR_CONCRETE) == 20 * 0.01);
}


TEST_CASE_FIXTURE(ArmorFixture, "a short Verses list leaves the later armors alone")
{
	Read_Warhead("[WH]\nVerses=10%,20%,30%,40%,50%\n");
	Read_Warhead("[WH]\nVerses=90%,80%\n");
	CHECK(Against("none") == 90 * 0.01);
	CHECK(Against("wood") == 80 * 0.01);
	CHECK(Against("light") == 30 * 0.01);
	CHECK(Against("concrete") == 50 * 0.01);
}


TEST_CASE_FIXTURE(ArmorFixture, "a section without Verses keeps the earlier values")
{
	Read_Warhead("[WH]\nVerses=10%,20%,30%,40%,50%\n");
	Read_Warhead("[WH]\nSpread=30000\n");
	CHECK(Against("none") == 10 * 0.01);
	CHECK(Against("concrete") == 50 * 0.01);
}


TEST_CASE_FIXTURE(ArmorFixture, "a Verses list longer than 128 characters is read in full")
{
	std::string warhead = "[WH]\nVerses=1%,1%,1%,1%,1%";
	for (int index = 0; index < 40; index++) {
		Read_Armors({("extra" + std::to_string(index)).c_str()});
		warhead += ",  " + std::to_string(index + 2) + "%";
	}
	Read_Warhead((warhead + "\n").c_str());
	CHECK(Against("extra0") == 2 * 0.01);
	CHECK(Against("extra39") == 41 * 0.01);
}


TEST_CASE_FIXTURE(ArmorFixture, "a named key beats the list in its file and a later list beats the key")
{
	Read_Armors({"plate"});
	Read_Warhead("[WH]\nModifier.plate=25%\nModifier.heavy=0.5\nVerses=100%,80%,60%,40%,20%,30%\n");
	CHECK(Against("plate") == 25 * 0.01);
	CHECK(Against("heavy") == 0.5);

	Read_Warhead("[WH]\nVerses=100%,80%,60%,45%,20%\n");
	CHECK(Against("plate") == 25 * 0.01);
	CHECK(Against("heavy") == 45 * 0.01);
}


TEST_CASE_FIXTURE(ArmorFixture, "sections and named keys must match the registered spelling")
{
	Read_Armors({"plate"}, "[PLATE]\nModifier=10%\n");
	Read_Warhead("[WH]\nModifier.PLATE=25%\n");
	CHECK(Against("plate") == 1.0);
}


TEST_CASE_FIXTURE(ArmorFixture, "an armor takes a missing value from its base")
{
	Read_Armors({"plate", "tile"}, "[plate]\nBaseArmor=Heavy\nModifier=5%\n[tile]\nBaseArmor=plate\n");
	CHECK(Against("tile") == 1.0);

	Read_Warhead("[WH]\nVerses=100%,80%,60%,40%,20%\n");
	CHECK(Against("plate") == 40 * 0.01);
	CHECK(Against("tile") == 40 * 0.01);

	Read_Warhead("[WH]\nModifier.plate=0%\n");
	CHECK(Against("plate") == 0.0);
	CHECK(Against("tile") == 0.0);
	CHECK(Against("heavy") == 40 * 0.01);
}


TEST_CASE_FIXTURE(ArmorFixture, "an armor's default applies until the warhead gives a value")
{
	Read_Armors({"plate"}, "[plate]\nModifier=35%\n[heavy]\nModifier=70%\n");
	CHECK(Against("plate") == 35 * 0.01);
	CHECK(Against("heavy") == 70 * 0.01);
	CHECK(Against("light") == 1.0);

	Read_Warhead("[WH]\nVerses=100%,80%,60%,40%,20%\n");
	CHECK(Against("plate") == 35 * 0.01);
	CHECK(Against("heavy") == 40 * 0.01);
}


TEST_CASE_FIXTURE(ArmorFixture, "BaseArmor=none takes the values of the armor none")
{
	Read_Armors({"plate"}, "[plate]\nBaseArmor=none\n");
	Read_Warhead("[WH]\nVerses=15%\n");
	CHECK(Against("plate") == 15 * 0.01);
}


TEST_CASE_FIXTURE(ArmorFixture, "a base that would form a loop is refused and the first link stays")
{
	Read_Armors({"a", "b", "c", "self"},
		"[a]\nBaseArmor=b\n[b]\nBaseArmor=c\n[c]\nBaseArmor=a\n[self]\nBaseArmor=self\n");
	CHECK(Base_Of("a") == ArmorTypeClass::From_Name("b"));
	CHECK(Base_Of("b") == ArmorTypeClass::From_Name("c"));
	CHECK(Base_Of("c") == ARMOR_INVALID);
	CHECK(Base_Of("self") == ARMOR_INVALID);

	Read_Armors({}, "[b]\nBaseArmor=a\n");
	CHECK(Base_Of("b") == ArmorTypeClass::From_Name("c"));
	CHECK(Against("a") == 1.0);
}


TEST_CASE_FIXTURE(ArmorFixture, "an unknown base keeps the earlier one")
{
	Read_Armors({"plate"}, "[plate]\nBaseArmor=heavy\n");
	Read_Armors({}, "[plate]\nBaseArmor=missing\n");
	CHECK(Base_Of("plate") == ARMOR_STEEL);
}


TEST_CASE_FIXTURE(ArmorFixture, "a later file adds armors and keeps what it does not set")
{
	Read_Armors({"plate"}, "[plate]\nModifier=35%\n");
	Read_Warhead("[WH]\nVerses=100%,80%,60%,40%,20%,30%,10%\n");

	Read_Armors({"tile"}, "[tile]\nBaseArmor=light\n[plate]\nBaseArmor=wood\n");
	CHECK(ArmorTypes[ArmorTypeClass::From_Name("plate")]->Modifier == 35 * 0.01);
	CHECK(Against("plate") == 30 * 0.01);
	CHECK(Against("tile") == 60 * 0.01);
}


TEST_CASE_FIXTURE(ArmorFixture, "percentages keep double precision in every key")
{
	Read_Armors({"plate"}, "[plate]\nModifier=35%\n");
	CHECK(int(180 * Against("plate")) == 63);
	Read_Warhead("[WH]\nVerses=35%\nModifier.heavy=35%\n");
	CHECK(int(180 * Against("none")) == 63);
	CHECK(int(180 * Against("heavy")) == 63);
}


TEST_CASE_FIXTURE(ArmorFixture, "the checksum covers the default and the base")
{
	Read_Armors({"plate"});
	int const plain = CRC_Of("plate");
	Read_Armors({}, "[plate]\nModifier=50%\n");
	int const halved = CRC_Of("plate");
	Read_Armors({}, "[plate]\nBaseArmor=none\n");
	CHECK(plain != halved);
	CHECK(halved != CRC_Of("plate"));
}


TEST_CASE_FIXTURE(ArmorFixture, "the armors and the warhead values survive a save")
{
	Read_Armors({"plate", "tile"}, "[plate]\nModifier=35%\n[tile]\nBaseArmor=heavy\n");
	Read_Warhead("[WH]\nVerses=100%,80%,60%,40%\n");
	int const count = ArmorTypes.Count();
	std::vector<double> before;
	std::vector<unsigned char> buffer;

	SaveStreamClass save(buffer, SaveStreamClass::MODE_SAVE);
	for (int index = 0; index < count; index++) {
		before.push_back(Modifiers.Against(ArmorType(index)));
		REQUIRE(ArmorTypes[index]->Save(save, false));
	}
	save.Serialize(Modifiers);
	REQUIRE_FALSE(save.Was_Error());

	Clear();
	Modifiers = ArmorModifiers();
	SaveStreamClass load(buffer, SaveStreamClass::MODE_LOAD);
	for (int index = 0; index < count; index++) {
		REQUIRE((new ArmorTypeClass)->Load(load));
	}
	load.Serialize(Modifiers);
	REQUIRE_FALSE(load.Was_Error());

	CHECK(std::string(ArmorTypes[5]->Name()) == "plate");
	CHECK(Base_Of("tile") == ARMOR_STEEL);
	for (int index = 0; index < count; index++) {
		CHECK(Modifiers.Against(ArmorType(index)) == before[index]);
	}
}
