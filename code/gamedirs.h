/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include <string>
#include <vector>

void Set_Data_Directory(char const * path);
void Set_User_Directory(char const * path);

bool Apply_Game_Directories(void);

std::string Data_Directory(void);

void Init_Search_Folders(char const * list);

char const * Game_Directory_Error(void);

std::string User_File_Write_Name(char const * filename);
std::string Launcher_File_Name(char const * path);

std::string Saved_Game_Name(char const * filename);

std::string Screenshot_Name(char const * filename);

std::vector<std::string> Parse_Search_Folders(char const * list);
std::vector<std::string> Search_Files(char const * pattern);
