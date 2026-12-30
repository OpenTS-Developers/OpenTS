/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "animate.h"
#include "palette.h"
#include "win.h"

#define MakeID(d,c,b,a) ((LONG)(a)<<24 | (LONG)(b)<<16 | (LONG)(c)<<8 | (LONG)(d) )

class AnimFile : public Animate
{
	public:
		AnimFile(void);
		virtual ~AnimFile(void) override;

		int Get_Header_Size(void) const;

		virtual bool Load(FileClass *file) override;

		virtual void Reset(void) override;

		bool Process(void);

		bool Is_Valid(void) const;

		virtual Surface *Load_Frame(int frame) override;

		virtual PaletteClass &Get_Palette(void) override { return(Palette); }

		virtual int Get_Frame_Count(void) const override;
		virtual int Get_Width(void) const override;
		virtual int Get_Height(void) const override;

		int Large_Page_Size_In_File(int nLp) const;
		bool Load_Large_Page(int nLp);

		int Find_Large_Page_For_Record(int nRecord) const;
		void *Get_Large_Page_Pointer_For_Record(int nRecord);
		int Get_Large_Page_Size_For_Record(int nRecord);

		bool Decode_Frame(void *source, int size, void *dest, int dlength);

		enum {
			PALETTE_SIZE = 4 * 256,

			MAX_LARGE_PAGE_SIZE = (256 * 256),

			LARGE_PAGE_FILE_ID = MakeID('L','P','F',' '),
			ANIM_CONTENTS_ID = MakeID('A','N','I','M'),

			LPF_HEADER_HEAD_SIZE_IN_FILE = 256,

			LPF_TABLE_OFFSET = (LPF_HEADER_HEAD_SIZE_IN_FILE + PALETTE_SIZE),

			BBC_RUN_SKIP_DUMP = 1,
			MAX_RECORDS_PER_LP = 256,
			MAX_LARGE_PAGE = 256,
			MAX_RECORDS	= 65535,

			MAXNCYCS = 16,
		};

	private:
		struct LPFHeader {
			unsigned int id;				// 4 character ID == "LPF "
			unsigned short maxLps;			// Highest number of large pages. 256.
			unsigned short nLps;			// # largePages in this file.
			unsigned int nRecords;			// Including the last-to-first delta.
			unsigned short maxRecsPerLp;	// Highest number of records in a large page. 256.
			unsigned short lpfTableOffset;	// Position of LPFTable in the file. 1280.
			unsigned int contentType;		// 4 character ID == "ANIM"
			unsigned short width;			// Width of screen in pixels.
			unsigned short height;			// Height of screen in pixels.
			unsigned char variant;			// 0==ANIM.
			unsigned char version;			// 0==18 cycles per second, 1==70.
			unsigned char hasLastDelta;		// 1==Last record is a delta from last-to-first frame.
			unsigned char lastDeltaValid;	// If this is 0, ignore the last-to-first delta.
			unsigned char pixelType;		// 0==256 color.
			unsigned char highestBBComp;	// 1==RunSkipDump.
			unsigned char otherRecsPerFrm;	// 0.
			unsigned char bitmaptype;		// 1==320x200, 256-color.  Only one implemented so far.
			unsigned char recordTypes[32];	// Not yet implemented.
			unsigned int FrameCount;		// Number of frames, including the last-to-first delta.
			unsigned short framesPerSecond;	// Number of frames to play per second.
			unsigned short pad2[29];		// 58 bytes of filler to round up to 128 bytes total.
		};
		static_assert(sizeof(LPFHeader) == 128, "the LPF header is 128 bytes on disk");

		struct LPDescriptor {
			unsigned short baseRecord;	// Number of first record in this large page.
			unsigned short nRecords;	// Number of records in lp.
			unsigned short nBytes;		// Total number of bytes of contents, excluding header.
		};
		static_assert(sizeof(LPDescriptor) == 6, "a large page descriptor is 6 bytes on disk");

		struct LPStruct {
			unsigned short baseRecord;	// Number of first record in this large page.
			unsigned short nRecords;	// Number of records in lp.
			unsigned short nBytes;		// Total number of bytes of contents, excluding header.

			unsigned short BytesContinued;	// Unused.

			unsigned short RecordSizes[1];	// [nRecords] Array of lengths of each record in the large page.

		};
		static_assert(sizeof(LPStruct) == 10, "a large page header is 8 bytes on disk, and the struct carries the first of the record sizes that follow it");

		struct {
			short count;
			short rate;
			short flags;
			unsigned char low, high;
		} Cycles[MAXNCYCS];

		FileClass *File;

		bool Processed;

		bool FileOpen;

		LPFHeader Header;

		// Blue, green, red and an unused byte.
		unsigned char FilePalette[256][4];

		PaletteClass Palette;

		LPDescriptor LPFTable[256];

		Surface *SurfacePtr;

		void *BufferPtr;

		// -1 if none.
		int LastFrame;

		// -1 if none.
		int LastLargePage;
};
