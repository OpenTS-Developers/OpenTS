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

/* $Header: /CounterStrike/CREW.H 1     3/03/97 10:24a Joe_bostic $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : CREW.H                                                       *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : April 23, 1994                                               *
 *                                                                                             *
 *                  Last Update : April 23, 1994   [JLB]                                       *
 *                                                                                             *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#pragma once


#include "ability.hh"
#include <functional>

typedef enum VeterancyRankType {
	RANK_GREEN,
	RANK_REGULAR,
	RANK_VETERAN,
	RANK_ELITE,

	RANK_NONE = -1,
} VeterancyRankType;


class VeterancyClass
{
	public:
		using PromotedCallback = std::function<void(bool quiet)>;

		/*
		**	Constructors, Destructors, and overloaded operators.
		*/
		explicit VeterancyClass(PromotedCallback callback);
		~VeterancyClass(void);

		// A copy would call the callback of the original object. Copy the experience instead.
		VeterancyClass(const VeterancyClass &) = delete;
		VeterancyClass & operator=(const VeterancyClass &) = delete;

		void Made_A_Kill(int cost, int value);

		/*
		**	Query functions.
		*/
		bool Is_Green(void) const;
		bool Is_Regular(void) const;
		bool Is_Veteran(void) const;
		bool Is_Elite(void) const;
		double Get_Experience(void) const;
		VeterancyRankType Get_Rank() const;

		void Set_Green();
		void Set_Regular();
		void Set_Veteran(bool silent = true);
		void Set_Elite(bool silent = true);
		void Set_Experience(double value, bool silent = true);

		int To_Integer(void) const;
		void From_Integer(int value);

		template<typename S>
		void Serialize(S & stream)
		{
			stream.Serialize(Experience);
		}

	private:
		// 0 is regular, 1 veteran and 2 elite. Below 0 is green.
		double Experience;

		PromotedCallback On_Unit_Promoted_Callback;		
};

AbilityType Ability_From_Name(const char *name);
