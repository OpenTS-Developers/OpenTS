/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/


#pragma once

#include <sal.h>


namespace Headless
{
	struct Task
	{
		char const * Name;
		// Returns false if the options are wrong. Call Fail first.
		bool (*Check)(void);
		bool (*Run)(void);
	};

	void Request(Task const & task);
	bool Is_Active(void);
	bool Check_Request(void);
	void Run(void);
	void Fail(_Printf_format_string_ char const * format, ...);
	int Exit_Code(void);
	char const * Failure(void);
}
