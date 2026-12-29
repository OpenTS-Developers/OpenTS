/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "ftimer.h"
#include "timer.h"

#include <vector>

class AbstractClass;
class AircraftClass;
class CRCEngine;


// The aircraft one object launches, recovers and replaces. This class decides what each aircraft
// does next and never looks inside one; the host carries the decisions out on the map.
class AircraftSpawnerClass
{
	public:
		enum WavePhaseType {
			WAVE_IDLE,			// Waiting for a target.
			WAVE_LAUNCHING,		// Putting aircraft in the air until the whole wave is up.
			WAVE_COOLDOWN		// The wave is attacking or on its way back.
		};

		enum SlotPhaseType {
			SLOT_DOCKED,
			SLOT_PREPARING,		// In the air beside the spawner, waiting for the rest of the wave.
			SLOT_ATTACKING,
			SLOT_RETURNING,
			SLOT_RELOADING,		// Aboard the spawner, being rearmed and repaired.
			SLOT_DEAD			// Holds no aircraft until its timer runs out.
		};

		// All in game frames.
		struct SettingsType
		{
			int RegenRate = 0;
			int ReloadRate = 0;
			int LaunchRate = 0;
			int LogicRate = 0;
		};

		struct SlotType
		{
			AircraftClass * Aircraft = nullptr;
			SlotPhaseType Phase = SLOT_DEAD;
			CDTimerClass<FrameTimerClass> Timer;

			template<typename S>
			void Serialize(S & stream)
			{
				stream.Serialize(Aircraft);
				stream.Serialize(Phase);
				stream.Serialize(Timer);
			}
		};

		class HostClass
		{
			public:
				virtual ~HostClass(void) = default;

				// The spawner cannot launch or direct aircraft now.
				virtual bool Is_Disabled(void) const = 0;
				virtual bool In_Range(AbstractClass * target) const = 0;
				virtual bool Can_Launch(AircraftClass const & craft) const = 0;
				virtual bool Can_Attack(AircraftClass const & craft, AbstractClass * target) const = 0;
				virtual bool Has_Ammo(AircraftClass const & craft) const = 0;
				virtual bool Is_Home(AircraftClass const & craft) const = 0;

				virtual AircraftClass * Create(void) = 0;
				virtual bool Launch(AircraftClass & craft, AbstractClass * target) = 0;
				virtual void Hold(AircraftClass & craft, AbstractClass * target) = 0;
				virtual void Attack(AircraftClass & craft, AbstractClass * target) = 0;
				virtual void Recall(AircraftClass & craft) = 0;
				// Takes the aircraft off the map. Returns false when it did not survive.
				virtual bool Dock(AircraftClass & craft) = 0;
				virtual void Service(AircraftClass & craft) = 0;
				// The spawner has already forgotten the aircraft when this is called.
				virtual void Release(AircraftClass & craft, bool docked) = 0;
		};

		explicit AircraftSpawnerClass(int count = 0);

		void Fill(HostClass & host);
		void AI(HostClass & host, SettingsType const & settings);

		void Queue_Target(AbstractClass * target);
		void Abandon_Target(void);

		void Release_Airborne(HostClass & host, SettingsType const & settings);
		void Release_All(HostClass & host, SettingsType const & settings);

		bool Detach_Aircraft(AircraftClass const * craft, SettingsType const & settings);
		void Detach_Target(AbstractClass const * target);

		int Active_Count(void) const;
		int Docked_Count(void) const;
		AbstractClass * Current_Target(void) const {return(Target);}
		WavePhaseType Wave_Phase(void) const {return(Wave);}
		std::vector<SlotType> const & All_Slots(void) const {return(Slots);}

		void Compute_CRC(CRCEngine & crc) const;

		template<typename S>
		void Serialize(S & stream)
		{
			stream.Serialize(Slots);
			stream.Serialize(Wave);
			stream.Serialize(LogicTimer);
			stream.Serialize(LaunchTimer);
			stream.Serialize(Target);
			stream.Serialize(QueuedTarget);
		}

	private:
		static bool Is_Aboard(SlotType const & slot);
		static void Empty_Slot(SlotType & slot, int delay);
		bool May_Attack(HostClass const & host, SlotType const & slot) const;
		bool Any_May_Attack(HostClass const & host) const;
		void Slot_AI(HostClass & host, SettingsType const & settings, SlotType & slot);
		void Wave_AI(HostClass & host);

		std::vector<SlotType> Slots;
		WavePhaseType Wave;
		CDTimerClass<FrameTimerClass> LogicTimer;
		CDTimerClass<FrameTimerClass> LaunchTimer;
		AbstractClass * Target;
		// An order the spawner's weapon gave, taken up at the next logic step.
		AbstractClass * QueuedTarget;
};
