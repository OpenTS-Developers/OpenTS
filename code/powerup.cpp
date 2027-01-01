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
/// A missing field keeps its value, except for IsWaterAllowed, which becomes false.
/// </summary>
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

	// This column can be missing. In that case, the third one is the data.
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
