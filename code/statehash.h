/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "crc.h"

#include <cstdio>
#include <optional>
#include <string>
#include <vector>

namespace StateHash
{
	struct Part
	{
		std::string Name;
		int Count;
		unsigned int CRC;
	};

	struct Checkpoint
	{
		std::string Label;
		unsigned int CRC;
	};


	inline unsigned int Combine(std::vector<Part> const & parts)
	{
		CRCEngine crc;
		for (Part const & part : parts) {
			crc(part.Count);
			crc((int)part.CRC);
		}
		return((unsigned int)crc());
	}


	inline std::string Format_Part(Part const & part)
	{
		char line[96];
		std::snprintf(line, sizeof(line), "%-28s count=%-6d crc=%08x", part.Name.c_str(), part.Count, part.CRC);
		return(line);
	}


	inline std::string Format_Row(int position, char const * label, unsigned int crc)
	{
		char line[96];
		std::snprintf(line, sizeof(line), "%05d  %-24s  %08x", position, label, crc);
		return(line);
	}


	void Compute_Parts(std::vector<Part> & parts);
	void Compute_Rows(std::vector<std::string> & lines);
	void Log_Rows(void);

	void Arm_Start(void);
	void Clear_Start(void);
	bool Take_Start(void);
	std::optional<unsigned int> Start_Hash(void);
	void Print_Start(FILE * fp);
	void Log_Start(void);
}
