/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "launch/gamelaunch.h"
#include "replay/replaymessages.h"
#include "replay/replayreader.h"

#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class EventClass;
class FileClass;

namespace Replay
{
	enum class OpenResult : std::uint8_t {
		OK,
		UNREADABLE,		// It isn't a replay, or it is damaged.
		OTHER_ENGINE,	// See Info for the engine.
		OTHER_VERSION,	// See Info for the data version.
	};

	// How the game differs from the recording. Only the first frame of each kind is stored.
	struct DifferenceType {
		bool Build = false;				// The build or the INI files are different or unknown.
		char const * Start = nullptr;	// The part of the start state that differs.
		std::optional<std::uint32_t> HashFrame;
		std::uint32_t RecordedHash = 0;
		std::uint32_t CurrentHash = 0;
		std::optional<std::uint32_t> OutcomeFrame;		// The event was rejected in only one of the two games.
		std::optional<std::uint32_t> UnplayableFrame;	// A recorded event couldn't be run.

		// Build doesn't count.
		bool Any(void) const { return(Start != nullptr || HashFrame || OutcomeFrame || UnplayableFrame); }
	};

	// Relative to the speed of the recorded match.
	enum class SpeedType : std::uint8_t {
		HALF,
		NORMAL,
		DOUBLE,
		QUADRUPLE,
		OCTUPLE,
		UNLIMITED,
	};

	// If Result isn't OK, LastRecord is the last frame that could be read.
	struct SealsType {
		ReadResult Result = ReadResult::OK;
		std::optional<std::uint32_t> LastRecord;
		std::vector<Message::Seal> Seals;
	};

	SealsType Read_Seals(FileReader & reader);
	std::optional<std::uint32_t> First_Seal_Difference(SealsType const & recorded, SealsType const & again);
}


// Plays a replay. Call Open, set up and start the game, call Start, and then call Begin_Frame before
// each frame. The functions that need the running game are in replayplayback_game.cpp, so that the
// tests can use the others.
class ReplayPlaybackClass
{
	public:
		// Map is the content of the file. Machine.MapPath is only its name.
		struct SetupType {
			Launch::Game Game;
			Launch::Machine Machine;
			std::vector<char> Map;
		};

		bool Open(std::string const & file, std::string const & map_path, Launch::Game::LimitsType const & limits, SetupType & setup, Launch::ResultCode & code, std::string & message);
		void Close(void);
		bool Is_Active(void) const { return(Input != nullptr); }

		bool Start(void);

		bool Begin_Frame(int frame);
		int Get_Frame_Rate(void) const;
		bool Check_Hash(unsigned int hash);
		bool Get_Next_Event(EventClass & event, std::optional<bool> & outcome);
		bool Check_Event_Result(bool ran);

		void Report_Difference(void);

		// The controls of the viewer.
		bool Is_Over(void) const { return(Over); }
		bool Is_Paused(void) const { return(Paused); }
		bool Is_Frame_Due(void);
		void Toggle_Pause(void);
		void Step_Frame(void);
		Replay::SpeedType Get_Speed(void) const { return(Speed); }
		void Change_Speed(int steps);
		void Reset_Speed(void);
		int Get_Play_Rate(void) const;
		bool Is_Sound_Off(void) const { return(Speed > Replay::SpeedType::DOUBLE); }

		// In microseconds, at normal speed.
		std::uint64_t Get_Time(void) const { return(Time_At(CurrentFrame.value_or(0))); }
		std::uint64_t Get_Length(void) const { return(LastFrame ? Time_At(*LastFrame + 1) : 0); }

		// Call these before Close.
		Replay::DifferenceType const & Differences(void) const { return(Found); }
		std::size_t Checked_Hashes(void) const { return(Checked); }
		std::optional<std::uint32_t> Last_Record(void) const { return(LastRecord); }
		bool Is_Started(void) const { return(Started); }
		bool Is_Damaged(void) const { return(Step == Replay::FrameStep::FAILED); }

		// Verify_Seals and Read_Seals read all frames, so call them before the first Begin_Frame.
		Replay::Message::RecordingInfo const & Info(void) const { return(Recording); }
		bool Has_End(void) const { return(Input->Complete()); }
		bool Has_Map(void) const { return(Input->Find(Replay::TAG_MAP) != nullptr); }
		bool Read_Map(Replay::Bytes & map) const;
		Replay::SealReport Verify_Seals(void) { return(Replay::Verify_Seals(*Input)); }
		Replay::SealsType Read_Seals(void) { return(Replay::Read_Seals(*Input)); }

		// The functions above with the same names call these. The tests call these directly, because
		// they have no running game.
		Replay::OpenResult Open(std::unique_ptr<FileClass> file);
		bool Start(Replay::Message::StartState const & current_state, Replay::Message::BuildIdentity const & current_build);
		Replay::Message::Event const * Get_Next_Event(void);
		void Set_Speed(Replay::SpeedType speed) { Speed = speed; }

	private:
		// From Frame on, each frame takes Micros. Time is when Frame begins.
		struct FrameTimeType {
			std::uint32_t Frame = 0;
			std::uint32_t Micros = 0;
			std::uint64_t Time = 0;
		};

		Replay::OpenResult Read_Start(void);
		void Read_Length(void);
		std::uint64_t Time_At(std::uint32_t frame) const;
		bool Choose_Map(std::string const & map_path, SetupType & setup, std::string & tried) const;
		bool Read_Next(void);

		std::unique_ptr<FileClass> File;
		std::unique_ptr<Replay::FileReader> Input;	// Null if no replay is open.
		Replay::Message::RecordingInfo Recording;
		Launch::Message::Game Launched;
		Replay::Message::StartState RecordedStart;
		std::optional<std::uint32_t> LastFrame;
		std::vector<FrameTimeType> FrameTimes;

		Replay::FrameStep Step = Replay::FrameStep::RECORD;
		std::optional<std::uint32_t> NextFrame;	// The frame of Next, if there is a record.
		Replay::Message::Frame Next;

		std::optional<std::uint32_t> CurrentFrame;
		Replay::Message::Frame Current;		// Empty if the frame has no record.
		std::size_t EventsRead = 0;			// The number of events of Current that have been read.
		std::unique_ptr<char[]> EventData;	// Only set if running the event doesn't free its data.
		std::optional<std::uint32_t> LastRecord;
		std::uint32_t FrameMicros = 0;		// 0 means no limit.

		bool Over = false;	// All frames have been played.
		bool Paused = false;
		bool Stepping = false;	// Play one frame although the replay is paused.
		Replay::SpeedType Speed = Replay::SpeedType::NORMAL;

		bool Started = false;
		bool Reported = false;	// The viewer knows that the replay differs from the match.
		Replay::DifferenceType Found;
		std::size_t Checked = 0;
};

extern ReplayPlaybackClass ReplayPlayback;
