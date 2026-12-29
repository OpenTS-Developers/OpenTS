/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

class MSSfx
{
	public:
		MSSfx(char const * name, char const * file_name);
		~MSSfx(void);
		char const * Get_Name(void) {return(Name);}
		void Play(int volume);

	private:
		char * Name;

		void * Sample;

		bool Loaded;
};
