/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "gamedirs.h"

#include "cdfile.h"
#include "dbgprint.h"

#include <algorithm>
#include <cstring>
#include <filesystem>
#include <system_error>
#include <windows.h>

// From the command line. Both are empty if they weren't set, and end with a separator otherwise.
static std::string DataDirectory;
static std::string UserDirectory;

static char const * const SavedGamesFolder = "Saved Games";

static char const * const ScreenshotsFolder = "Screenshots";

static char const * const ReplaysFolder = "Replays";


static std::string Trim_Path(std::string const & path)
{
	std::string::size_type first = path.find_first_not_of(" \t");
	if (first == std::string::npos) {
		return(std::string());
	}

	std::string::size_type last = path.find_last_not_of(" \t");
	return(path.substr(first, last - first + 1));
}


static std::string Terminate_Path(std::string const & path)
{
	if (path.empty()) {
		return(path);
	}

	switch (path[path.length() - 1]) {
		case '\\':
		case '/':
		case ':':
			return(path);

		default:
			return(path + (char)std::filesystem::path::preferred_separator);
	}
}


static bool Is_Same_Path(std::string const & left, std::string const & right)
{
	return(_stricmp(left.c_str(), right.c_str()) == 0);
}


static bool Is_Registered(std::string const & path)
{
	for (int index = 0; ; index++) {
		char const * registered = CDFileClass::Search_Path(index);
		if (registered == NULL) {
			return(false);
		}

		if (Is_Same_Path(registered, path)) {
			return(true);
		}
	}
}


std::string Data_Directory(void)
{
	return(DataDirectory);
}


static std::string DirectoryError;


static void Report_Directory_Error(char const * what, std::string const & path)
{
	char message[MAX_PATH + 128];

	sprintf(message, "The %s directory cannot be used:\n\n%s", what, path.c_str());
	DirectoryError = message;

	DebugString("[GameDirs] %s directory unusable: %s.\n", what, path.c_str());
	printf("The %s directory cannot be used: %s\n", what, path.c_str());
}


/// <summary>
/// The message for the player if Apply_Game_Directories has returned false.
/// </summary>
char const * Game_Directory_Error(void)
{
	return(DirectoryError.c_str());
}


static bool Is_Directory(std::string const & path)
{
	DWORD attributes = GetFileAttributes(path.c_str());

	return(attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_DIRECTORY) != 0);
}


void Set_Data_Directory(char const * path)
{
	DataDirectory = Terminate_Path(Trim_Path(path != NULL ? path : ""));
}


void Set_User_Directory(char const * path)
{
	UserDirectory = Terminate_Path(Trim_Path(path != NULL ? path : ""));

	CDFileClass::Set_User_Path(UserDirectory.c_str());
}


/// <summary>
/// Splits a list with commas. Each folder ends with a separator.
/// </summary>
std::vector<std::string> Parse_Search_Folders(char const * list)
{
	std::vector<std::string> folders;

	if (list == NULL) {
		return(folders);
	}

	std::string const text = list;
	std::string::size_type start = 0;

	while (start <= text.length()) {
		std::string::size_type end = text.find(',', start);
		if (end == std::string::npos) {
			end = text.length();
		}

		std::string const folder = Terminate_Path(Trim_Path(text.substr(start, end - start)));

		// The game always searches this folder first.
		if (folder == ".\\" || folder == "./") {
			if (end == text.length()) {
				break;
			}
			start = end + 1;
			continue;
		}

		if (!folder.empty()) {
			bool present = false;
			for (std::string const & existing : folders) {
				if (Is_Same_Path(existing, folder)) {
					present = true;
					break;
				}
			}

			if (!present) {
				folders.push_back(folder);
			}
		}

		if (end == text.length()) {
			break;
		}
		start = end + 1;
	}

	return(folders);
}


/// <summary>
/// Call this after the command line has been read. Creates the user directory if necessary, but the
/// data directory must exist.
/// </summary>
bool Apply_Game_Directories(void)
{
	if (!UserDirectory.empty()) {
		if (!Is_Directory(UserDirectory) && !CreateDirectory(UserDirectory.c_str(), NULL)) {
			Report_Directory_Error("user", UserDirectory);
			return(false);
		}

		DebugString("[GameDirs] User directory is %s.\n", UserDirectory.c_str());
	}

	if (!DataDirectory.empty()) {
		if (!Is_Directory(DataDirectory)) {
			Report_Directory_Error("data", DataDirectory);
			return(false);
		}

		CDFileClass::Add_Search_Drive(DataDirectory.c_str());
		DebugString("[GameDirs] Data directory is %s.\n", DataDirectory.c_str());
	}

	return(true);
}


/// <summary>
/// Call Apply_Game_Directories first. The folders are relative to the data directory.
/// </summary>
void Init_Search_Folders(char const * list)
{
	std::string const home = Data_Directory();

	for (std::string const & folder : Parse_Search_Folders(list)) {
		std::string const path = home + folder;

		if (!Is_Registered(path)) {
			CDFileClass::Add_Search_Drive(path.c_str());
			DebugString("[GameDirs] Searching %s.\n", path.c_str());
		}
	}
}


/// <summary>
/// Use this only for files that aren't opened with our file classes. Those look in the user
/// directory themselves.
/// </summary>
std::string User_File_Write_Name(char const * filename)
{
	if (UserDirectory.empty()) {
		return(filename);
	}

	return(UserDirectory + filename);
}


std::string Launcher_File_Name(char const * path)
{
	if (std::filesystem::path(path).has_root_path()) {
		return(path);
	}

	return(User_File_Write_Name(path));
}


static std::string Own_Folder_Name(char const * folder, char const * filename)
{
	std::string const path = UserDirectory + folder;

	CreateDirectory(path.c_str(), NULL);

	return(path + (char)std::filesystem::path::preferred_separator + filename);
}


/// <summary>
/// Returns the path of a saved game. Creates the folder if necessary.
/// </summary>
std::string Saved_Game_Name(char const * filename)
{
	return(Own_Folder_Name(SavedGamesFolder, filename));
}


/// <summary>
/// Returns the path of a screenshot. Creates the folder if necessary.
/// </summary>
std::string Screenshot_Name(char const * filename)
{
	return(Own_Folder_Name(ScreenshotsFolder, filename));
}


/// <summary>
/// Returns the path of a replay. Creates the folder if necessary.
/// </summary>
std::string Replay_Name(char const * filename)
{
	return(Own_Folder_Name(ReplaysFolder, filename));
}


/// <summary>
/// The files don't have to exist. False if one of the paths is empty.
/// </summary>
bool Is_Same_File(std::string const & left, std::string const & right)
{
	if (left.empty() || right.empty()) {
		return(false);
	}

	std::error_code error;
	if (std::filesystem::equivalent(left, right, error)) {
		return(true);
	}

	std::string const left_path = std::filesystem::absolute(left, error).lexically_normal().string();
	std::string const right_path = std::filesystem::absolute(right, error).lexically_normal().string();
	return(stricmp(left_path.c_str(), right_path.c_str()) == 0);
}


/// <summary>
/// Replaces the characters that Windows doesn't allow in file names, and removes spaces and dots at
/// the end. The name must not have a folder.
/// </summary>
std::string Valid_File_Name(std::string name)
{
	for (char & character : name) {
		if ((unsigned char)character < ' ' || std::strchr("<>:\"/\\|?*", character) != NULL) {
			character = '_';
		}
	}
	while (!name.empty() && (name.back() == ' ' || name.back() == '.')) {
		name.pop_back();
	}
	return(name);
}


static void Scan_Folder(char const * prefix, char const * pattern, std::vector<std::string> & names)
{
	std::string const search = std::string(prefix) + pattern;

	WIN32_FIND_DATA block;
	HANDLE handle = FindFirstFile(search.c_str(), &block);
	if (handle == INVALID_HANDLE_VALUE) {
		return;
	}

	do {
		if ((block.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY|FILE_ATTRIBUTE_HIDDEN|FILE_ATTRIBUTE_SYSTEM|FILE_ATTRIBUTE_TEMPORARY)) != 0) {
			continue;
		}

		bool present = false;
		for (std::string const & existing : names) {
			if (Is_Same_Path(existing, block.cFileName)) {
				present = true;
				break;
			}
		}

		if (!present) {
			names.push_back(block.cFileName);
		}
	} while (FindNextFile(handle, &block));

	FindClose(handle);
}


/// <summary>
/// Returns the names without their paths, sorted and each only once. Doesn't look into MIX
/// archives.
/// </summary>
std::vector<std::string> Search_Files(char const * pattern)
{
	std::vector<std::string> names;

	char const * user = CDFileClass::User_Path();
	if (user != NULL) {
		Scan_Folder(user, pattern, names);
	}

	Scan_Folder("", pattern, names);

	for (int index = 0; ; index++) {
		char const * path = CDFileClass::Search_Path(index);
		if (path == NULL) {
			break;
		}

		Scan_Folder(path, pattern, names);
	}

	std::sort(names.begin(), names.end(), [](std::string const & left, std::string const & right) {
		return(_stricmp(left.c_str(), right.c_str()) < 0);
	});

	return(names);
}
