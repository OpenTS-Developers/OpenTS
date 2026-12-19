/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "powerup.h"

#include <cstdlib>
#include <cstring>
#include <optional>
#include <string>
#include <vector>


namespace {

// Trims what strtrim trims: every character up to and including the space.
std::string Trimmed(std::string_view field)
{
	while (!field.empty() && (unsigned char)field.front() <= ' ') {
		field.remove_prefix(1);
	}
	while (!field.empty() && (unsigned char)field.back() <= ' ') {
		field.remove_suffix(1);
	}
	return(std::string(field));
}


// Splits as strtok does, so an empty field is skipped and the fields after it move one place left.
std::vector<std::string_view> Split_Fields(std::string_view value)
{
	std::vector<std::string_view> fields;
	while (!value.empty()) {
		std::size_t const comma = value.find(',');
		std::string_view const field = value.substr(0, comma);
		if (!field.empty()) {
			fields.push_back(field);
		}
		if (comma == std::string_view::npos) {
			break;
		}
		value.remove_prefix(comma + 1);
	}
	return(fields);
}


std::optional<bool> Water_Column(std::string const & field)
{
	if (stricmp(field.c_str(), "yes") == 0 || stricmp(field.c_str(), "true") == 0) {
		return(true);
	}
	if (stricmp(field.c_str(), "no") == 0 || stricmp(field.c_str(), "false") == 0) {
		return(false);
	}
	return(std::nullopt);
}

}


/// <summary>
/// Reads one [Powerups] value in either layout: Tiberian Sun's shares,animation,data or Red Alert
/// 2's shares,animation,water,data. A field the value leaves out keeps its current setting,
/// except that a value without the water column makes the result unavailable on water.
/// </summary>
/// <remarks>
/// A third field that is yes, no, true or false in any case is the water column. Any other third
/// field is the data, and later fields are ignored. Data written with a percent sign is divided
/// by 100.
/// </remarks>
void PowerupStruct::Read(std::string_view value)
{
	std::vector<std::string_view> const fields = Split_Fields(value);
	std::size_t next = 0;

	if (next < fields.size()) {
		Shares = atoi(Trimmed(fields[next++]).c_str());
	}

	if (next < fields.size()) {
		Anim = Anim_From_Name(Trimmed(fields[next++]).c_str());
	}

	IsWaterAllowed = false;
	if (next < fields.size()) {
		std::optional<bool> const water = Water_Column(Trimmed(fields[next]));
		if (water.has_value()) {
			IsWaterAllowed = *water;
			next++;
		}
	}

	if (next < fields.size()) {
		std::string const data = Trimmed(fields[next]);
		Data = atof(data.c_str());
		if (strchr(data.c_str(), '%') != nullptr) {
			Data /= 100;
		}
	}
}
