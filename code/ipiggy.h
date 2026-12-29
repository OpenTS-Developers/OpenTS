/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "iloco.h"

#include <memory>


struct IPiggyback
{
	// Takes over the locomotor only if this returns true.
	virtual bool Begin_Piggyback(std::unique_ptr<ILocomotion> & carried) = 0;

	// Returns the previous locomotor. Assign it to the unit again.
	virtual std::unique_ptr<ILocomotion> End_Piggyback(void) = 0;

	virtual bool Is_Ok_To_End(void) = 0;

	virtual bool Is_Piggybacking(void) = 0;
};


inline IPiggyback * Piggyback_Of(ILocomotion * locomotion)
{
	return(dynamic_cast<IPiggyback *>(locomotion));
}
