/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "keyboard.h"
#include "msanim.h"
#include "msengine.h"
#include "rect.h"

class GraphicMenuItem;
class INIClass;
class MSSfxEntry;
template<class T> class DynamicVectorClass;

// The destructor doesn't free the text. Call Release.
class GraphicMenuString
{
	public:
		GraphicMenuString(void)
		{
			// Set and the functions that add an extension don't check the size.
			Buffer = new char[10];
		}
		~GraphicMenuString(void) {}

		void Set(char const * string)
		{
			strcpy(Buffer, string);
		}


		void Replace(char const * string)
		{
			delete [] Buffer;
			int len = strlen(string) + 1;
			Buffer = new char[len + 1];
			strcpy(Buffer, string);
		}


		void Replace_With_Extension(char const * string, char const * ext, int extlen)
		{
			delete [] Buffer;
			int len = strlen(string) + extlen;
			Buffer = new char[len + 1];
			strcpy(Buffer, string);
			strcat(Buffer, ext);
		}

		void Set_With_Extension(char const *string, char const *ext)
		{
			strcpy(Buffer, string);
			strcat(Buffer, ext);
		}

		void Set_Extension(char const * ext)
		{
			strcat(Buffer, ext);
		}

		void Release(void)
		{
			delete [] Buffer;
		}

		void Reserve(int len)
		{
			Buffer = new char[len];
		}

		char const * Peek(void)
		{
			return(Buffer);
		}

	private:
		char * Buffer;
};

class GraphicMenu
{
	friend GraphicMenu * _Graphic_Menu(INIClass const & ini, const char * name);

	typedef DynamicVectorClass<GraphicMenuItem *> ITEM_LIST;

	public:
		GraphicMenu(void);
		virtual ~GraphicMenu(void);

		void Set_Animation(MSAnim * anim);
		void Set_Theme_Name(const char * name);

		void Add_Item(GraphicMenuItem * item);

		void Set_Item_Enabled(int item_id, bool enabled);
		int Presentation(void);
		GraphicMenuItem * Get_Item_Under_Mouse(Point2D const & mouse);
		GraphicMenuItem * Get_Item_For_Key(KeyNumType key);

	public:
		MSEngine Engine;

		GraphicMenuString BackgroundName;

		GraphicMenuString ThemeName;

	private:
		MSAnim * CurrentAnim;

		ITEM_LIST Items;
};


GraphicMenu * Do_Graphic_Menu(const char * ini, const char * name);
