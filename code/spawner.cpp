/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/


#include "always.h"

#include "spawner.h"

#include "ccfile.h"
#include "ccini.h"
#include "dbgprint.h"
#include "launch/gamelaunch.h"


static void Log_Handicaps(Spawner::Config const & config)
{
	for (int index = config.HumanCount; index < Spawner::Config::SLOT_COUNT; index++) {
		Spawner::Config::SlotType const & seat = config.Slots[index];
		if (seat.Occupancy != Spawner::Config::OccupancyType::Computer) {
			continue;
		}

		int played = Spawner::Config::Playable_Handicap(seat.Handicap);
		if (played != seat.Handicap) {
			DebugString("[Spawner] Seat %d asked for difficulty %d and is played at %d.\n",
				index + 1, seat.Handicap, played);
		}
	}
}


/// <summary>
/// Loads SPAWN.INI. Check the request before you use it.
/// </summary>
/// <param name="file">Set if the file exists, even if the result is false.</param>
bool Spawner::Read_Request(Launch::Message::Request & request, std::optional<Config> & file, std::string & fault)
{
	file.reset();

	CCFileClass source("SPAWN.INI");
	if (!source.Is_Available()) {
		return(Launch::Fault(fault, "SPAWN.INI is missing. The game was started with -SPAWN, which needs it."));
	}

	CCINIClass ini;
	ini.Load(source, false);
	Config & config = file.emplace();
	config.Read_INI(ini);

	if (!config.Is_Launchable(fault)) {
		return(false);
	}

	config.To_Request(request);
	if (std::holds_alternative<Launch::Message::Play>(request.Verb)) {
		Log_Handicaps(config);
	}

	DebugString("[Spawner] Read SPAWN.INI.\n");
	return(true);
}
