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

/* $Header: /CounterStrike/BASE.H 1     3/03/97 10:24a Joe_bostic $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : BASE.H                                                       *
 *                                                                                             *
 *                   Programmer : Bill Randolph                                                *
 *                                                                                             *
 *                   Start Date : 03/27/95                                                     *
 *                                                                                             *
 *                  Last Update : March 27, 1995                                               *
 *                                                                                             *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#pragma once

#include "coord.h"
#include "rect.h"
#include "vector.h"

#include "house.hh"
#include "struct.hh"



class CCINIClass;
class CRCEngine;
class BuildingClass;
class HouseClass;
class SaveStreamClass;

/****************************************************************************
**	This class defines one "node" in the pre-built base list.  Each node
**	contains a type of building to build, and the COORDINATE to build it at.
*/
class BaseNodeClass
{
	public:
		BaseNodeClass(void) {};
		BaseNodeClass(StructType building, Cell cell) : Type(building), CellID(cell) {};
		bool operator == (BaseNodeClass const & node);
		bool operator != (BaseNodeClass const & node);
		bool operator > (BaseNodeClass const & node);

		StructType Type;

		// Cell(0, 0) if the building has no position yet.
		Cell CellID;

		template<typename S>
		void Serialize(S & stream)
		{
			stream.Serialize(Type);
			stream.Serialize(CellID);
		}
};


/****************************************************************************
**	This is the class that defines a pre-built base for the computer AI.
** (Despite its name, this is NOT the "base" class for C&C's class hierarchy!)
*/
class BaseClass
{
	public:

		/*
		**	Constructor/Destructor
		*/
		BaseClass(void);
		~BaseClass(void) {Nodes.Clear();}

		/*
		**	Initialization
		*/
		//void Init(void) {Nodes.Clear(); InnerCells.Clear(); OuterCells.Clear();}
		void Init(void) {Nodes.Clear();}

		/*
		**	The standard suite of load/save support routines
		*/
		void Read_INI(CCINIClass const & ini, char const * hname);
		void Write_INI(CCINIClass & ini, char const * hname);
		void Serialize(SaveStreamClass & stream);
		virtual void Compute_CRC(CRCEngine &) const;

		/*
		**	Tells if the given node has been built or not
		*/
		bool Is_Built(int index) const;

		/*
		**	Returns a pointer to the object for the given node
		*/
		BuildingClass * Get_Building(int index) const;

		/*
		**	Tells if the given building ptr is a node in this base's list.
		*/
		bool Is_Node(BuildingClass const * obj);

		/*
		**	Returns a pointer to the requested node.
		*/
		BaseNodeClass * Get_Node(BuildingClass const * obj);
		BaseNodeClass * Get_Node(int index) { return(&Nodes[index]); }
		BaseNodeClass * Get_Node(Cell const & cell);

		/*
		**	Returns a pointer to the next "hole" in the Nodes list.
		*/
		BaseNodeClass * Next_Buildable(StructType type = STRUCT_NONE);
		int Next_Buildable_Index(StructType type = STRUCT_NONE);

		/*
		**	This is the list of "nodes" that define the base.  Portions of this
		**	list can be pre-built by simply saving those buildings in the INI
		**	along with non-base buildings, so Is_Built will return true for them.
		*/
		DynamicVectorClass<BaseNodeClass> Nodes;

		int PercentBuilt;

		// Despite the name, these are the cells at the edge of the base area. New buildings are
		// placed there.
		DynamicVectorClass<Cell> InnerCells;
		// Positions of the walls in the base plan. If there are any, the AI places its base
		// defenses there.
		DynamicVectorClass<Cell> OuterCells;

		Cell PlacementCenter;

		Rect BaseAreaRect;

		// BaseAreaRect with a border of one cell, where the walls are planned.
		Rect LastBaseAreaRect;

		/*
		**	This is the house this base belongs to.
		*/
		HouseClass * House;

		static char const * const INI_NAME;
};
