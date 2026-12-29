/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

// Tests how the chance of a scorch mark, crater or cell animation falls toward the edge of a blast,
// how one choice affects another, and how close to the ground the blast must be.
//
// Needs no game data.

#include "celleffect.h"

#include "doctest/doctest.h"

#include <vector>

namespace {

constexpr int RANGE = 512;
constexpr int LEVEL = 104;

// Answers each roll from a list and records the chance it was asked about.
struct ScriptedRolls
{
	std::vector<bool> Answers;
	std::vector<double> Asked;

	CellEffects Pick(double scorch, double crater, double anim)
	{
		return(Pick_Cell_Effects(scorch, crater, anim, [this](double chance) {
			REQUIRE(Asked.size() < Answers.size());
			Asked.push_back(chance);
			return(bool(Answers[Asked.size() - 1]));
		}));
	}
};

}


TEST_CASE("an omitted chance is zero everywhere in the blast")
{
	CellEffectChance const chance;
	CHECK(chance.At(0, 0) == 0.0);
	CHECK(chance.At(0, RANGE) == 0.0);
	CHECK(chance.At(RANGE, RANGE) == 0.0);
}


TEST_CASE("a chance falls evenly to its fraction at the edge")
{
	CellEffectChance const chance{0.8, 0.25};
	CHECK(chance.At(0, RANGE) == doctest::Approx(0.8));
	CHECK(chance.At(RANGE / 2, RANGE) == doctest::Approx(0.5));
	CHECK(chance.At(RANGE, RANGE) == doctest::Approx(0.2));

	double last = chance.At(0, RANGE);
	for (int distance = 1; distance <= RANGE; distance++) {
		double const next = chance.At(distance, RANGE);
		REQUIRE(next < last);
		last = next;
	}
}


TEST_CASE("a chance does not fall without a fraction for the edge")
{
	CellEffectChance const chance{0.8};
	CHECK(chance.At(0, RANGE) == 0.8);
	CHECK(chance.At(RANGE, RANGE) == 0.8);
}


TEST_CASE("a blast with no radius has the full chance")
{
	CellEffectChance const chance{0.8, 0.0};
	CHECK(chance.At(0, 0) == 0.8);
	CHECK(chance.At(100, 0) == 0.8);
}


TEST_CASE("a chance stays between zero and one")
{
	CHECK(CellEffectChance{1.5, 1.0}.At(0, RANGE) == 1.0);
	CHECK(CellEffectChance{-0.5, 1.0}.At(0, RANGE) == 0.0);
	CHECK(CellEffectChance{0.5, -1.0}.At(RANGE, RANGE) == 0.0);
	CHECK(CellEffectChance{0.5, 4.0}.At(RANGE, RANGE) == 1.0);
}


TEST_CASE("effects with no chance are not rolled")
{
	ScriptedRolls rolls;
	CellEffects const effects = rolls.Pick(0.0, 0.0, 0.0);
	CHECK(rolls.Asked.empty());
	CHECK_FALSE(effects.IsScorch);
	CHECK_FALSE(effects.IsCrater);
	CHECK_FALSE(effects.IsAnim);
}


TEST_CASE("a scorch mark rules out a crater, which is then not rolled")
{
	ScriptedRolls rolls{{true, false}};
	CellEffects const effects = rolls.Pick(0.1, 0.2, 0.3);
	CHECK(effects.IsScorch);
	CHECK_FALSE(effects.IsCrater);
	CHECK(rolls.Asked == std::vector<double>{0.1, 0.3});
}


TEST_CASE("a crater is rolled when the scorch mark fails or has no chance")
{
	ScriptedRolls failed{{false, true, false}};
	CellEffects effects = failed.Pick(0.1, 0.2, 0.3);
	CHECK_FALSE(effects.IsScorch);
	CHECK(effects.IsCrater);
	CHECK(failed.Asked == std::vector<double>{0.1, 0.2, 0.3});

	ScriptedRolls none{{true}};
	effects = none.Pick(0.0, 0.2, 0.0);
	CHECK(effects.IsCrater);
	CHECK(none.Asked == std::vector<double>{0.2});
}


TEST_CASE("the animation is rolled whatever the ground effects were")
{
	for (bool anim : {false, true}) {
		CHECK(ScriptedRolls{{true, anim}}.Pick(0.1, 0.2, 0.3).IsAnim == anim);
		CHECK(ScriptedRolls{{false, true, anim}}.Pick(0.1, 0.2, 0.3).IsAnim == anim);
		CHECK(ScriptedRolls{{false, false, anim}}.Pick(0.1, 0.2, 0.3).IsAnim == anim);
	}
}


TEST_CASE("only a blast less than one terrain level from the ground is near it")
{
	for (int ground : {0, 4 * LEVEL}) {
		CHECK(Is_Near_Ground(ground, ground, LEVEL));
		CHECK(Is_Near_Ground(ground + LEVEL - 1, ground, LEVEL));
		CHECK(Is_Near_Ground(ground - LEVEL + 1, ground, LEVEL));
		CHECK_FALSE(Is_Near_Ground(ground + LEVEL, ground, LEVEL));
		CHECK_FALSE(Is_Near_Ground(ground - LEVEL, ground, LEVEL));
	}
}
