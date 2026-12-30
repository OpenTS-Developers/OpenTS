/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "grphmsct.h"

#include "grphmenu.h"
#include "grphmitm.h"
#include "grphmsct.h"
#include "ini.h"
#include "keyboard.h"


unsigned int GM_Build_Key(const char *list);

GraphicMenuItem * GM_Read_Shortcut_Item(const char * name, INIClass const & ini)
{
	int id = ini.Get_Int(name, "ID", -1);
	if (id == -1) {
		return(NULL);
	}
	char buffer[256];
	ini.Get_String(name, "Keys", "", buffer, sizeof(buffer));

	return(new GraphicMenuShortcutItem(id, buffer));
}


GraphicMenuShortcutItem::GraphicMenuShortcutItem(int id, const char * keys) :
	GraphicMenuItem(id)
{
	char buffer[256];
	strncpy(buffer, keys, sizeof(buffer));
	char *tok = strtok(buffer, ",");
	while (tok != NULL) {
		unsigned int key = GM_Build_Key(tok);
		if (key != 0) {
			Shortcuts.Add(key);
		}
		tok = strtok(NULL, ",;");
	}
}


unsigned int GM_Build_Key(const char *list)
{
	static struct {
		char const * Name;
		unsigned int Key;
	} _name2key[] =	{
		{ "BACKSPACE", KN_BACKSPACE },
		{ "ESC", KN_ESC }
	};

	int modifiers = 0;
	const char *lst = list;

	// The prefixes only work in this order.
	if (strnicmp(lst, "ctrl-", 5) == 0) {
		modifiers |= KN_CTRL_BIT;
		lst += 5;
	}
	if (strnicmp(lst, "alt-", 4) == 0) {
		modifiers |= KN_ALT_BIT;
		lst += 4;
	}
	if (strnicmp(lst, "shift-", 6) == 0) {
		modifiers |= KN_SHIFT_BIT;
		lst += 6;
	}

	unsigned int key;
	switch (strlen(lst)) {
		case 0:
			key = 0;
			break;

		case 1:
			if (*lst >= 'a' && *lst <= 'z') {
				key = (unsigned char)(*lst - ('a' - 'A'));
			} else {
				key = (unsigned char)*lst;
			}
			break;

		default: {
			int k = -1;
			for (int i = ARRAY_SIZE(_name2key) - 1; i >= 0; i--) {
				if (stricmp(lst, _name2key[i].Name) == 0) {
					k = i;
					break;
				}
			}

			if (k >= 0) {
				key = _name2key[k].Key;
			} else {
				key = 0;
			}
			break;
		}
	}

	if (key != VK_NONE)	{
		modifiers |= key;
	} else {
		modifiers = VK_NONE;
	}
	return(modifiers);
}


GraphicMenuShortcutItem::~GraphicMenuShortcutItem(void)
{
	//nothing
}


bool GraphicMenuShortcutItem::Is_Input_Key(KeyNumType key)
{
	if (!Enabled) {
		return(false);
	}

	for (unsigned int shortcut : Shortcuts) {
		if (shortcut == (unsigned int)key) {
			return(true);
		}
	}

	return(false);
}
