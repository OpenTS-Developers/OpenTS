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

/* $Header: /CounterStrike/CDFILE.CPP 1     3/03/97 10:24a Joe_bostic $ */
/***********************************************************************************************
 ***             C O N F I D E N T I A L  ---  W E S T W O O D   S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Westwood Library                                             *
 *                                                                                             *
 *                    File Name : CDFILE.CPP                                                   *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : October 18, 1994                                             *
 *                                                                                             *
 *                  Last Update : September 22, 1995 [JLB]                                     *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 *   CDFileClass::Clear_Search_Drives -- Removes all record of a search path.                  *
 *   CDFileClass::Open -- Opens the file object -- with path search.                           *
 *   CDFileClass::Open -- Opens the file wherever it can be found.                             *
 *   CDFileClass::Set_Name -- Performs a multiple directory scan to set the filename.          *
 *   CDFileClass::Set_Search_Drives -- Sets a list of search paths for file access.            *
 *   Is_Disk_Inserted -- Checks to see if a disk is inserted in specified drive.               *
 *   harderr_handler -- Handles hard DOS errors.                                               *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#include "always.h"

#include "cdfile.h"

#include <filesystem>
#include <string>

/*
**	Pointer to the first search path record.
*/
CDFileClass::SearchDriveType * CDFileClass::First = NULL;

static std::string UserPath;


CDFileClass::CDFileClass(char const *filename) :
	IsDisabled(false),
	RequestedName(NULL)
{
	CDFileClass::Set_Name(filename);
//	memset (RawPath, 0, sizeof(RawPath));
}


CDFileClass::CDFileClass(void) :
	IsDisabled(false),
	RequestedName(NULL)
{
}


CDFileClass::~CDFileClass(void)
{
	Capture_Name(NULL);
}


/***********************************************************************************************
 * CDFileClass::Open -- Opens the file object -- with path search.                             *
 *                                                                                             *
 *    This will open the file object, but since the file object could have been constructed    *
 *    with a pathname, this routine will try to find the file first. For files opened for      *
 *    writing, then use the existing filename without performing a path search.                *
 *                                                                                             *
 * INPUT:   rights   -- The access rights to use when opening the file                         *
 *                                                                                             *
 * OUTPUT:  bool; Was the open successful?                                                     *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   10/18/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
int CDFileClass::Open(int rights)
{
	if ((rights & WRITE) != 0) {
		Point_At_Own_Copy();
	}

	return(BASECLASS::Open(rights));
}


/***********************************************************************************************
 * CDFC::Add_Search_Drive -- Add a new path to the search path list                            *
 *                                                                                             *
 *                                                                                             *
 *                                                                                             *
 * INPUT:    path                                                                              *
 *                                                                                             *
 * OUTPUT:   Nothing                                                                           *
 *                                                                                             *
 * WARNINGS: None                                                                              *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *    5/22/96 10:12AM ST : Created                                                             *
 *=============================================================================================*/
void CDFileClass::Add_Search_Drive(char const * path)
{
	SearchDriveType *srch;					// Working pointer to path object.
	/*
	**	Allocate a record structure.
	*/
	srch	= new SearchDriveType;

	/*
	**	Attach the path to this structure.
	*/
	srch->Path = strdup(path);
	srch->Next = NULL;

	/*
	**	Attach this path record to the end of the path chain.
	*/
	if (!First) {
		First = srch;
	} else {
		SearchDriveType * chain = First;

		while (chain->Next) {
			chain = (SearchDriveType *)chain->Next;
		}
		chain->Next = srch;
	}
}


void CDFileClass::Set_User_Path(char const * path)
{
	UserPath.clear();

	if (path == NULL || *path == '\0') return;

	UserPath = path;

	switch (UserPath[UserPath.length()-1]) {
		case ':':
		case '/':
		case '\\':
			break;

		default:
			UserPath += std::filesystem::path::preferred_separator;
			break;
	}
}


char const * CDFileClass::User_Path(void)
{
	return(UserPath.empty() ? NULL : UserPath.c_str());
}


bool CDFileClass::Has_Directory(char const * filename)
{
	return(filename != NULL && strpbrk(filename, "\\/:") != NULL);
}


bool CDFileClass::User_Path_For(char const * filename, char * buffer, int size)
{
	if (UserPath.empty() || filename == NULL) return(false);
	if (Has_Directory(filename)) return(false);
	if ((int)(UserPath.length() + strlen(filename)) >= size) return(false);

	strcpy(buffer, UserPath.c_str());
	strcat(buffer, filename);
	return(true);
}


char const * CDFileClass::Capture_Name(char const * filename)
{
	char * captured = (filename != NULL) ? strdup(filename) : NULL;

	if (RequestedName != NULL) {
		free((char *)RequestedName);
	}
	RequestedName = captured;

	return(RequestedName);
}


// Only write to and delete files in the user folder, never one that was found in a search path.
void CDFileClass::Point_At_Own_Copy(void)
{
	if (IsDisabled || RequestedName == NULL) return;

	char path[_MAX_PATH];

	if (User_Path_For(RequestedName, path, sizeof(path))) {
		BASECLASS::Set_Name(path);
	} else {
		BASECLASS::Set_Name(RequestedName);
	}
}


/// <summary>
/// Returns NULL after the last path.
/// </summary>
char const * CDFileClass::Search_Path(int index)
{
	SearchDriveType const * srch = First;

	while (srch != NULL && index > 0) {
		srch = (SearchDriveType const *)srch->Next;
		index--;
	}

	return(srch != NULL ? srch->Path : NULL);
}


/***********************************************************************************************
 * CDFileClass::Clear_Search_Drives -- Removes all record of a search path.                    *
 *                                                                                             *
 *    Use this routine to clear out any previous path(s) set with Add_Search_Drive()           *
 *    function.                                                                                *
 *                                                                                             *
 * INPUT:   none                                                                               *
 *                                                                                             *
 * OUTPUT:  none                                                                               *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   10/18/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
void CDFileClass::Clear_Search_Drives(void)
{
	SearchDriveType	* chain;			// Working pointer to path chain.

	chain = First;
	while (chain) {
		SearchDriveType	*next;

		next = (SearchDriveType *)chain->Next;
		if (chain->Path) {
			free((char *)chain->Path);
		}
		delete chain;

		chain = next;
	}
	First = 0;
}


char const * CDFileClass::Set_Name(char const *filename)
{
	filename = Capture_Name(filename);

	if (!IsDisabled) {
		char path[_MAX_PATH];

		if (User_Path_For(filename, path, sizeof(path))) {
			BASECLASS::Set_Name(path);
			if (BASECLASS::Is_Available()) {
				return(File_Name());
			}
		}
	}

	/*
	**	Try to find the file in the current directory first. If it can be found, then
	**	just return with the normal file name setting process. Do the same if there is
	**	no multi-drive search path.
	*/
	BASECLASS::Set_Name(filename);
	if (IsDisabled || !First || filename == NULL || BASECLASS::Is_Available()) return(File_Name());

	/*
	**	Attempt to find the file first. Check the current directory. If not found there, then
	**	search all the path specifications available. If it still can't be found, then just
	**	fall into the normal raw file filename setting system.
	*/
	SearchDriveType * srch = First;

	while (srch) {
		char path[_MAX_PATH];

		if (strlen(srch->Path) + strlen(filename) < sizeof(path)) {

			/*
			**	Build a pathname to search for.
			*/
			strcpy(path, srch->Path);
			strcat(path, filename);

			BASECLASS::Set_Name(path);
			if (BASECLASS::Is_Available()) {
				return(File_Name());
			}
		}

		/*
		**	It wasn't found, so try the next path entry.
		*/
		srch = (SearchDriveType *)srch->Next;
	}

	/*
	**	At this point, all path searching has failed. Just set the file name to the
	**	plain text passed to this routine and be done with it.
	*/
	BASECLASS::Set_Name(filename);
	return(File_Name());
}


/***********************************************************************************************
 * CDFileClass::Open -- Opens the file wherever it can be found.                               *
 *                                                                                             *
 *    This routine is similar to the RawFileClass open except that if the file is being        *
 *    opened only for READ access, it will search all specified directories looking for the    *
 *    file. If after a complete search the file still couldn't be found, then it is opened     *
 *    using the normal BufferIOFileClass system -- resulting in normal error procedures.       *
 *                                                                                             *
 * INPUT:   filename -- Pointer to the override filename to supply for this file object. It    *
 *                      would be the base filename (sans any directory specification).         *
 *                                                                                             *
 *          rights   -- The access rights to use when opening the file.                        *
 *                                                                                             *
 * OUTPUT:  bool; Was the file opened successfully? If so then the filename may be different   *
 *                than requested. The location of the file can be determined by examining the  *
 *                filename of this file object. The filename will contain the complete         *
 *                pathname used to open the file.                                              *
 *                                                                                             *
 * WARNINGS:   none                                                                            *
 *                                                                                             *
 * HISTORY:                                                                                    *
 *   10/18/1994 JLB : Created.                                                                 *
 *=============================================================================================*/
int CDFileClass::Open(char const *filename, int rights)
{
	CDFileClass::Close();

	/*
	**	Verify that there is a filename associated with this file object. If not, then this is a
	**	big error condition.
	*/
	if (!filename) {
		Error(ENOENT, false);
	}

	/*
	**	If writing is requested, then multiple drive searching is not performed.
	*/
	if (IsDisabled || (rights & WRITE) != 0) {

		BASECLASS::Set_Name( Capture_Name(filename) );
		return( CDFileClass::Open( rights ) );
	}

	/*
	**	Perform normal multiple drive searching for the filename and open
	**	using the normal procedure.
	*/
	Set_Name(filename);
	return(BASECLASS::Open(rights));
}


/// <summary>
/// Only deletes the copy in the user folder. The file can still be found in a search path
/// afterwards.
/// </summary>
int CDFileClass::Delete(void)
{
	Point_At_Own_Copy();

	return(BASECLASS::Delete());
}
