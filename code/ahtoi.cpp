/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include <cctype>


/// <summary>
/// Converts hexadecimal text without a prefix. Stops at the first character that isn't a
/// hexadecimal digit.
/// </summary>
int ahtoi(const char * str)
{
	int integer = 0;
	while (str) {
		if (!isxdigit((unsigned char)*str)) {
			break;
		}
		char ch = *str;

		integer *= 16; // desired base is 16
		str++;

		if (ch >= '0' && ch <= '9') {
			integer += ch - '0';
		} else {
			integer += toupper((unsigned char)ch) - ('A' - 10);
		}
	}
	return(integer);
}
