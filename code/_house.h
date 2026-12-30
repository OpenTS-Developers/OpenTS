/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

class HouseClass;


struct AngerStruct
{
	AngerStruct(void) : House(NULL), Level(0) {}
	AngerStruct(HouseClass * house) : House(house), Level(0) {}
	AngerStruct(AngerStruct const &that) : House(that.House) { Level = that.Level; }

	bool operator==(const AngerStruct &that) const { return(House == that.House && Level == that.Level); }
	bool operator!=(const AngerStruct &that) const { return(House != that.House || Level != that.Level); }

	HouseClass * House;

	int Level;

	template<typename S>
	void Serialize(S & stream)
	{
		stream.Serialize(House);
		stream.Serialize(Level);
	}
};


struct ScoutStruct
{
	ScoutStruct(void) : House(NULL), IsScouted(false) {}
	ScoutStruct(HouseClass * house) : House(house), IsScouted(false) {}

	bool operator==(const ScoutStruct &that) const { return(House == that.House && IsScouted == that.IsScouted); }
	bool operator!=(const ScoutStruct &that) const { return(House != that.House || IsScouted != that.IsScouted); }

	HouseClass * House;

	bool IsScouted;

	template<typename S>
	void Serialize(S & stream)
	{
		stream.Serialize(House);
		stream.Serialize(IsScouted);
	}
};
