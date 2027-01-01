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

/* $Header: /CounterStrike/LOADDLG.H 1     3/03/97 10:25a Joe_bostic $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : LOADDLG.H                                                    *
 *                                                                                             *
 *                   Programmer : Maria Legg, Joe Bostic, Bill Randolph                        *
 *                                                                                             *
 *                   Start Date : March 19, 1995                                               *
 *                                                                                             *
 *                  Last Update : March 19, 1995                                               *
 *                                                                                             *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#pragma once

#include "session.h"

#include "house.hh"
#include "opents_version.h"

#include <cstddef>
#include <cstdint>

template<class T> class DynamicVectorClass;

class FileEntryClass {
	public:
		char Descr[128];    // save-game description
		char Filename[32];
		unsigned Scenario;  // scenario #
		HousesType House;   // house
		char PlayerName[64];
		int Num;            // save file number (from the extension)
		// Num is the number of the campaign, or -1.
		FILETIME DateTime;  // date/time stamp of file
		bool Valid;         // Is the scenario valid?
		GameType Type;

		FileEntryClass(void) :
			Scenario(0),
			House(HOUSE_NONE),
			Num(-1),
			Valid(true),
			Type(GAME_NORMAL)
		{
			Descr[0] = '\0';
			Filename[0] = '\0';
			PlayerName[0] = '\0';
			DateTime.dwHighDateTime = 0;
			DateTime.dwLowDateTime = 0;
		}
};

class LoadOptionsClass
{
	public:
		/*
		**	This defines the style of the dialog
		*/
		enum LoadStyleType {
			NONE = 0,
			LOAD,
			SAVE,
			WWDELETE
		};

		enum {
			GAMEVER_OPENTS = OPENTS_VERSION_PACKED
		};

		LoadOptionsClass (void);
		virtual ~LoadOptionsClass (void);

		bool Load(void);
		bool Save(char * description, std::size_t size);
		bool Delete(void);

		void Pick_Filename(char * file_name);
		bool Files_Present(void);

		virtual bool Load_File(const char * file_name);
		virtual bool Save_File(const char * file_name, const char * descr);
		virtual bool Delete_File(const char * file_name);
		virtual bool Read_File(FileEntryClass * entry, WIN32_FIND_DATAA * ff);

		static bool Stamp_Strings(FileEntryClass const & entry, char * date, std::size_t datesize,
			char * timeofday, std::size_t timesize);

	protected:
		/*
		**	Internal routines
		*/
		void Clear_List (void);                                     // clears the list & game # array
		void Gather_Files (void);
		int Initial_Row (void) const;
		int Num_From_Ext (char *fname);                             // translates filename to file #
		static int __cdecl Compare(const void *p1, const void *p2); // for qsort()

		bool Dialog(void);

		// The most files to list.
		virtual std::size_t Scan_Limit(void) const {return(SIZE_MAX);}

		// The text shown after saving, or TXT_NONE.
		virtual int Save_Confirmation(void) const;

		/*
		**	This is the requested style of the dialog
		*/
		LoadStyleType Style;

		char const * Extension;

		char * Description;
		std::size_t DescriptionSize;

		unsigned int MinSpaceRequired;	// In KB.

	public:
		enum LoadDialogState {
			STATE_PENDING	= -1,
			STATE_OK		= IDOK,
			STATE_CLOSE		= IDCANCEL
		} State;

		/*
		**	This is an array of pointers to FileEntryClass objects.  These objects
		**	are allocated on the fly as files are found, and pointers to them are
		**	added to the vector list.  Thus, all the objects must be free'd before
		**	the vector list is cleared.  This list is used for sorting the files
		**	by date/time.
		*/
		DynamicVectorClass<FileEntryClass *> Files;
};


// Loading only picks a file. Get it with Picked_File and load it yourself.
class MultiplayerLoadOptionsClass : public LoadOptionsClass
{
	public:
		static constexpr std::size_t LIST_LIMIT = 32;

		MultiplayerLoadOptionsClass(void);

		virtual bool Load_File(const char * file_name) override;
		virtual bool Read_File(FileEntryClass * entry, WIN32_FIND_DATAA * ff) override;

		char const * Picked_File(void) const {return(Picked);}

	protected:
		virtual std::size_t Scan_Limit(void) const override {return(LIST_LIMIT);}

	private:
		char Picked[32];
};
