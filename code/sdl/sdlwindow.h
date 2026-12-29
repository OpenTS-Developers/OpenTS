/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "nativewindow.hh"
#include "ui/uiinput.h"

#include <span>
#include <string>
#include <utility>
#include <vector>


struct SDL_Cursor;


struct MainWindowIcon
{
	std::span<unsigned char const> Pixels; // RGBA.
	int Width;
	int Height;
};


void Main_Window_Destroy(void);

void Main_Window_Set_Unattended(bool unattended);

bool Main_Window_Create(bool windowed, int width, int height, MainWindowIcon const * icon = nullptr);
NativeWindow Main_Window_Native(void);
bool Main_Window_Drawable_Size(int & width, int & height);
bool Main_Window_Minimized(void);

bool Main_Window_Client_Rect(int & x, int & y, int & width, int & height);

void Main_Window_Resize(int width, int height);

int Main_Window_Refresh_Rate(void);

std::vector<std::pair<int, int>> Main_Window_Fullscreen_Sizes(void);

void Main_Window_Pump_Events(void);

void Main_Window_Request_Repaint(void);

void Main_Window_Take_Focus(void);

void Main_Window_Capture_Mouse(bool capture);
bool Main_Window_Mouse_Captured(void);
void Main_Window_Confine_Cursor(bool confine);

bool Main_Window_Cursor_Position(int & x, int & y);
void Main_Window_Warp_Cursor(int x, int y);

bool Main_Window_Key_Down(int virtualkey);
bool Main_Window_Key_Toggled(int virtualkey);

std::string Main_Window_Key_Name(int virtualkey);

SDL_Cursor * Main_Window_Create_Cursor(unsigned int const * pixels, int width, int height, int hotx, int hoty);
void Main_Window_Destroy_Cursor(SDL_Cursor * cursor);

void Main_Window_Set_Cursor(SDL_Cursor * cursor);

SDL_Cursor * Main_Window_System_Cursor(UICursor shape);

void Main_Window_Set_Arrow(SDL_Cursor * cursor);

std::string Main_Window_Clipboard_Text(void);
void Main_Window_Set_Clipboard_Text(std::string const & text);

void Main_Window_Error_Box(char const * title, char const * text);

bool Main_Window_Confirm_Box(char const * title, char const * text, char const * yes, char const * no);
