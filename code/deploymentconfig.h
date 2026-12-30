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

class INIClass;

class DeploymentConfigClass
{
	public:
		std::string SearchPaths = "INI,MIX,Maps";

		// Saved games then include the scenario file.
		bool CarryScenarioFile = false;

		std::string RulesFile = "RULES.INI";
		std::string RulesExpansionFile = "FIRESTRM.INI";
		std::string ArtFile = "ART.INI";
		std::string ArtExpansionFile = "ARTFS.INI";
		std::string AIFile = "AI.INI";
		std::string AIExpansionFile = "AIFS.INI";
		std::string SoundFile = "SOUND.INI";
		std::string SoundExpansionFile = "SOUND01.INI";
		std::string ThemeFile = "THEME.INI";
		std::string ThemeExpansionFile = "THEME01.INI";
		std::string BattleFile = "BATTLE.INI";
		std::string BattleExpansionFile = "BATTLEFS.INI";
		std::string LanguageRulesFile = "LANGRULE.INI";
		std::string LanguageRulesExpansionFile = "LANGFS.INI";
		std::string MultiplayerRulesFile = "MPLAYER.INI";
		std::string MultiplayerRulesExpansionFile = "MPLAYERFS.INI";
		std::string TutorialFile = "TUTORIAL.INI";
		std::string UIFile = "UI.INI";

		// The settings of the player.
		std::string SettingsFile = "SUN.INI";

		// These are used until a theater is loaded.
		std::string SchemePaletteFile = "UNITSNO.PAL";
		std::string GamePaletteFile = "TEMPERAT.PAL";

		void Read_INI(INIClass const & ini);

		bool Read_File(char const * directory);
};
