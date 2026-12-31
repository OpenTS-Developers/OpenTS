/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "coord.h"

template<class T> class DynamicVectorClass;
class SaveStreamClass;

class IonBlastClass
{
	public:
		IonBlastClass(Coord coord);
		~IonBlastClass(void);

		void AI(void);
		void Draw_It(void);

		static void One_Time(void);
		static void Update_All(void);
		static void Clear_All(void);
		static void Delete_All(void);
		static void Draw_All(void);
		static void Serialize_All(SaveStreamClass & stream);

	private:
		Coord Position;

		int Lifetime;

	public:
		static DynamicVectorClass<IonBlastClass *> IonBlasts;
};
