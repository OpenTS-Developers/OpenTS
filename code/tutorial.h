/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include <string>
#include <utility>
#include <vector>

class INIClass;

class TutorialTextClass
{
	public:
		void Read_Base(INIClass const & ini);
		void Read_Overrides(INIClass const & ini);
		void Clear_Overrides(void);
		char const * Fetch(int id) const;

		template<typename StreamType>
		// Base isn't saved, because TUTORIAL.INI is read at every start.
		void Serialize(StreamType & stream) {stream.Serialize(Overrides);}

	private:
		using LineList = std::vector<std::pair<int, std::string>>;

		static void Read_Section(INIClass const & ini, LineList & into);
		static char const * Find(LineList const & lines, int id);

		LineList Base;		// From TUTORIAL.INI.
		LineList Overrides;	// From the map.
};

extern TutorialTextClass TutorialText;
