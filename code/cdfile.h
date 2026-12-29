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

/* $Header: /CounterStrike/CDFILE.H 1     3/03/97 10:24a Joe_bostic $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Westwood LIbrary                                             *
 *                                                                                             *
 *                    File Name : CDFILE.H                                                     *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : October 18, 1994                                             *
 *                                                                                             *
 *                  Last Update : October 18, 1994   [JLB]                                     *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#pragma once

#include "bfiofile.h"

class CDFileClass : public BufferIOFileClass
{
		typedef BufferIOFileClass BASECLASS;

	public:
		CDFileClass(char const *filename);
		CDFileClass(void);
		virtual ~CDFileClass(void) override;

		CDFileClass(CDFileClass const & file) = delete;
		CDFileClass & operator = (CDFileClass const & file) = delete;

		virtual char const * Set_Name(char const *filename) override;
		virtual int Open(char const *filename, int rights=READ) override;
		virtual int Open(int rights=READ) override;
		virtual int Delete(void) override;

		void Searching(int on) {IsDisabled = !on;};

		static void Add_Search_Drive(char const * path);
		static void Clear_Search_Drives(void);
		static char const * Search_Path(int index);

		static void Set_User_Path(char const * path);
		static char const * User_Path(void);

	private:

		char const * Capture_Name(char const * filename);
		void Point_At_Own_Copy(void);

		static bool Has_Directory(char const * filename);
		static bool User_Path_For(char const * filename, char * buffer, int size);

		/*
		**	Is multi-drive searching disabled for this file object?
		*/
		bool IsDisabled;

		// The name as passed to Set_Name, without the folder where the file was found.
		char const * RequestedName;

		/*
		**	This is the control record for each of the drives specified in the search
		**	path. There can be many such search paths available.
		*/
		struct SearchDriveType {
			void * Next;        // Pointer to next search record.
			char const * Path;  // Pointer to path string.
		};

		/*
		**	This points to the first path record.
		*/
		static SearchDriveType * First;
};
