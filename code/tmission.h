/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2025 Electronic Arts Inc.
 * Copyright 2026 OpenTS contributors
 *
 * Contains material derived from Electronic Arts source code.
 * Modified by OpenTS contributors, 2026.
 * EA's GPLv3 Section 7 additional terms and supplemental warranty
 * disclaimers apply; see LICENSE.md.
 ******************************************************************************/

#pragma once

#include "dialog.hh"
#include "facing.hh"
#include "house.hh"
#include "mission.hh"
#include "quarry.hh"
#include "scrspeed.hh"
#include "target.hh"
#include "theme.hh"
#include "tmission.hh"
#include "voc.hh"
#include "vox.hh"
#include "vq.hh"

/*
**	This structure contains one team mission value & its argument.
*/
class TeamMissionClass
{
	public:
		TeamMissionClass(void) : Mission(TMISSION_NONE) { Data.Value = 0; }
		TeamMissionClass(TeamMissionType mission, int data) : Mission(mission) { Data.Value = data; }

		void Fill_In(char const * entry);
		int Build_INI_Entry(char * ptr) const;

		template<typename S>
		void Serialize(S & stream)
		{
			stream.Serialize(Mission);
			stream.Serialize_Bytes(&Data, sizeof(Data));
		}

		TeamMissionType Mission;		// Mission type.
		union {
			QuarryType		Quarry;			// Combat quarry type.
			MissionType		Mission;		// General mission orders.
			VQType			Movie;
			VocType			Sound;
			VoxType			Speech;
			ScrollSpeedType	Speed;
			ThemeType 		Theme;
			HousesType		House;
			FacingType		Facing;
			int Value;						// Usually a waypoint number.
			// For the two missions with a building and a property.
			struct {
				unsigned int Type : 16;
				TargetPropertyType Prop : 16;
			};
			// For TMISSION_PLAY_ANIM: the index in AnimTypes and the number of loops.
			struct {
				unsigned int AType : 16;
				signed int ALoops : 16;
			};
		} Data;
};

extern char const * const TMissions[TMISSION_COUNT];
extern char const * const TMissionsHelp[TMISSION_COUNT];
