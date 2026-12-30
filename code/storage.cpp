/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "storage.h"

#include "tiberium.h"
#include "vector.h"


StorageClass::StorageClass(void)
{
	for (int i = 0; i < ARRAY_SIZE(Values); i++) {
		Values[i] = 0;
	}
}


int StorageClass::Get_Total_Value(void) const
{
	int value = 0;
	for (int i = 0; i < ARRAY_SIZE(Values); i++) {
		if (Values[i] > 0) {
			value += Values[i] * Tiberiums[i]->CreditValue;
		}
	}

	return(value);
}


int StorageClass::Get_Total_Amount(void) const
{
	int amount = 0;
	for (int i = 0; i < ARRAY_SIZE(Values); i++) {
		amount += Values[i];
	}

	return(amount);
}


int StorageClass::Get_Amount(int slot) const
{
	return(Values[slot]);
}


int StorageClass::Increase_Amount(int by, int slot)
{
	Values[slot] += by;
	return(Values[slot]);
}


/// <summary>
/// Returns how much was removed. This is less than requested if the slot doesn't have enough.
/// </summary>
int StorageClass::Decrease_Amount(int by, int slot)
{
	int amount;
	if (Values[slot] < by) {
		amount = Values[slot];
	} else {
		amount = by;
	}
	Values[slot] -= amount;
	return(amount);
}


/// <summary>
/// Returns the slot of a single unit, from 0 to Get_Total_Amount() - 1.
/// </summary>
int StorageClass::Slot_Of_Unit(int unit) const
{
	int slot = 0;
	while (slot < ARRAY_SIZE(Values) - 1 && unit >= Values[slot]) {
		unit -= Values[slot];
		slot++;
	}
	return(slot);
}


StorageClass StorageClass::operator+(StorageClass &that) const
{
	StorageClass tmp;

	for (int i = 0; i < ARRAY_SIZE(Values); i++) {
		tmp.Values[i] = Values[i] + that.Values[i];
	}

	return(tmp);
}


StorageClass StorageClass::operator+=(StorageClass &that)
{
	for (int i = 0; i < ARRAY_SIZE(Values); i++) {
		Values[i] += that.Values[i];
	}

	return(*this);
}


StorageClass StorageClass::operator-(StorageClass &that) const
{
	StorageClass tmp;

	for (int i = 0; i < ARRAY_SIZE(Values); i++) {
		tmp.Values[i] = Values[i] - that.Values[i];
	}

	return(tmp);
}


StorageClass StorageClass::operator-=(StorageClass &that)
{
	for (int i = 0; i < ARRAY_SIZE(Values); i++) {
		Values[i] -= that.Values[i];
	}

	return(*this);
}


/// <summary>
/// Returns -1 if the storage is empty.
/// </summary>
int StorageClass::First_Used_Slot(void) const
{
	for (int i = 0; i < ARRAY_SIZE(Values); i++) {
		if (Values[i] > 0) {
			return(i);
		}
	}

	return(-1);
}
