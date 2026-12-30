/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "syncrec.hh"

#include <cstdint>
#include <cstdio>

struct SyncRandomEntryType {
	int32_t Frame;
	uint32_t Caller;
	int32_t Index1;
	int32_t Index2;
	int32_t Value;
	int32_t Min;
	int32_t Max;
	uint8_t Kind;
	uint8_t Shape;
};

struct SyncFacingEntryType {
	int32_t Frame;
	uint32_t Caller;
	int16_t Facing;
	uint8_t Kind;
};

struct SyncTargetEntryType {
	int32_t Frame;
	uint32_t Caller;
	int32_t SubjectID;
	int32_t TargetID;
	int8_t SubjectRTTI;
	int8_t TargetRTTI;
};

struct SyncMissionEntryType {
	int32_t Frame;
	uint32_t Caller;
	int32_t SubjectID;
	int8_t SubjectRTTI;
	int8_t Before;
	int8_t After;
	uint8_t Kind;
};

struct SyncAnimEntryType {
	int32_t Frame;
	uint32_t Caller;
	int32_t AnimID;
	int32_t X;
	int32_t Y;
	int32_t Z;
	int16_t TypeHeapID;
};

struct SyncEventEntryType {
	int32_t Frame;
	int32_t SeenAt;	// Frame when it was recorded. Frame is when it is executed.
	int32_t House;
	uint8_t Type;
	uint8_t Source;
	uint8_t Length;
	uint8_t Bytes[40];	// Longer events are cut off.
};

// Set if the address is outside the program.
constexpr uint32_t SYNC_CALLER_EXTERN = 0x80000000u;

struct SyncCallerContextType {
	uint32_t MapImageBase;	// Where the addresses in the map file start.

	char const * (*Describe)(uint32_t rva);	// Can return nullptr.
};

void Sync_Set_Caller_Context(SyncCallerContextType const & context);

struct SyncNamesType {
	char const * (*Rtti)(int rtti);
	char const * (*Mission)(int mission);
	char const * (*Event)(int type);
	char const * (*Anim)(int heap_id);
};

template<typename T, unsigned SIZE>
class SyncHistoryClass {
	public:
		static_assert((SIZE & (SIZE - 1)) == 0, "SyncHistoryClass size must be a power of two.");

		void Add(T const & entry) { Entries[Total & (SIZE - 1)] = entry; Total++; }
		void Reset(void) { Total = 0; }

		unsigned Count(void) const { return(Total < SIZE ? Total : SIZE); }

		// n has to be less than Count().
		T const & Nth_Newest(unsigned n) const { return(Entries[(Total - 1 - n) & (SIZE - 1)]); }

	private:
		unsigned Total = 0;
		T Entries[SIZE] = {};
};

class SyncRecorderClass {
	public:
		void Set_Recording(bool on) { IsRecording = on; }
		bool Is_Recording(void) const { return(IsRecording); }
		void Reset(void);

		// A draw with a range draws plain numbers until one fits. Those are recorded as
		// SYNC_DRAW_INNER.
		void Begin_Ranged_Draw(void) { InRangedDraw = true; }
		void End_Ranged_Draw(void) { InRangedDraw = false; }
		bool In_Ranged_Draw(void) const { return(InRangedDraw); }

		void Add_Random(SyncRandomEntryType const & entry) { Randoms.Add(entry); }
		void Add_Facing(SyncFacingEntryType const & entry) { Facings.Add(entry); }
		void Add_Target(SyncTargetEntryType const & entry) { Targets.Add(entry); }
		void Add_Mission(SyncMissionEntryType const & entry) { Missions.Add(entry); }
		void Add_Anim(SyncAnimEntryType const & entry) { Anims.Add(entry); }
		void Add_Executed_Event(SyncEventEntryType const & entry) { Executed.Add(entry); }
		void Add_Queued_Event(SyncEventEntryType const & entry) { Queued.Add(entry); }

		void Print_All(FILE * fp, SyncNamesType const & names) const;

		void Print_Randoms(FILE * fp, SyncNamesType const & names, unsigned max) const;
		void Print_Facings(FILE * fp, unsigned max) const;
		void Print_Targets(FILE * fp, SyncNamesType const & names, unsigned max) const;
		void Print_Missions(FILE * fp, SyncNamesType const & names, unsigned max) const;
		void Print_Anims(FILE * fp, SyncNamesType const & names, unsigned max) const;
		void Print_Events(FILE * fp, SyncNamesType const & names, unsigned max) const;

	private:
		bool IsRecording = false;
		bool InRangedDraw = false;

		SyncHistoryClass<SyncRandomEntryType, 4096> Randoms;
		SyncHistoryClass<SyncFacingEntryType, 1024> Facings;
		SyncHistoryClass<SyncTargetEntryType, 1024> Targets;
		SyncHistoryClass<SyncMissionEntryType, 1024> Missions;
		SyncHistoryClass<SyncAnimEntryType, 512> Anims;
		SyncHistoryClass<SyncEventEntryType, 2048> Executed;
		SyncHistoryClass<SyncEventEntryType, 256> Queued;
};

void Sync_Format_Caller(char * buffer, size_t size, uint32_t rva);

extern SyncRecorderClass SyncRecorder;
