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

#pragma once

#include "_astar.h"
#include "coord.h"
#include "nodes.h"
#include "priority.h"
#include "vector.h"

#include <optional>
#include <set>
#include <utility>
#include <vector>

#include "facing.hh"
#include "move.hh"
#include "mzone.hh"
#include "zone.hh"

class CellClass;
class FootClass;
class TechnoClass;
template<class T> class DynamicVectorClass;
template<class T> class TRect;
typedef TRect<int> Rect;

class AStarClass
{
	public:
		enum ObstacleAvoidanceType {
			AVOIDANCE_NONE,	// Ignore moving units, unless they are stuck.
			AVOIDANCE_SOFT,	// Prefer a way around them.
			AVOIDANCE_HARD,	// Go around them if there is any way.
		};

		/*-----------------------------------------------------------------------------------
		**	Constructor & destructors.
		*/
		AStarClass(void);
		~AStarClass(void);

		PathStruct * Find_Path(Cell const & from, Cell const & to, FootClass * foot, FacingType * moves, int max_loops, MZoneType mzone, ObstacleAvoidanceType avoidance);

		void Clear(void);
		void Reset(void);
		void Update_Map_Dimensions(Rect const & dimensions);

		int Test_Cell_Walk(Cell const & from, Cell const & to, FootClass const * foot, bool from_bridge, bool to_bridge, MZoneType mzone);

	private:
		struct RegularNode {
			CellClass ** CellSlot; // Points into Map.Array.

			// In height levels. Includes BRIDGE_CELL_HEIGHT on a bridge.
			int CellHeight;

			RegularNode * Parent;
		};

		struct RegularOpenNode {
			RegularNode * Node;

			float MovementCost;

			float Score;

			int PathLength;

			RegularOpenNode(void)
			{
				PathLength = 0;
				Score = 0;
				MovementCost = 0;
			}

			bool operator==(const RegularOpenNode & other) const { return((double)Score == (double)other.Score); }
			bool operator!=(const RegularOpenNode & other) const { return((double)Score != (double)other.Score); }
			bool operator<(const RegularOpenNode & other) const { return((double)Score < (double)other.Score); }
			bool operator>(const RegularOpenNode & other) const { return((double)Score > (double)other.Score); }
			bool operator<=(const RegularOpenNode & other) const { return((double)Score <= (double)other.Score); }
			bool operator>=(const RegularOpenNode & other) const { return((double)Score >= (double)other.Score); }
		};

		struct RegularNodePool {
			RegularNode Nodes[131072];

			int ActiveCount;
			RegularNodePool(void) : ActiveCount(0) {}
		};

	private:
		PathStruct * Find_Path_Regular(Cell const & from, Cell const & to, FootClass * foot, FacingType * moves, int max_loops, bool with_hs);
		RegularOpenNode Create_Node(std::optional<RegularOpenNode> const & parent, CellClass ** cell, Cell const & to, float movement_cost);
		bool Is_Visited(int, bool base_level, int index);
		double Get_Movement_Cost(CellClass ** from, CellClass ** to, bool bridge, MoveType move, FootClass * foot);
		void Apply_Path_Collision_Avoidance(FootClass * foot);
		FootClass * Find_Moving_Blocker(Cell const & cell, int cell_height);
		PathStruct * Build_Final_Path(RegularOpenNode const & final_node, FacingType * moves);
		void Cut_Corners(PathStruct * path, FootClass * foot);
		int Try_Diagonal_Shortcut(FootClass * foot, FacingType * moves, unsigned int * heights, int initial_first_leg_length, int initial_second_leg_length, Cell & cell);
		void Optimize_Moves(PathStruct * path, FootClass * foot);
		void Splice_Path(FacingType * moves, int start_index, int end_index, int & splice_index, Cell & cell);
		bool Plot_Straight_Line(FacingType * moves, int move_count, Cell const & from, Cell const & to, FootClass * foot, int cell_height, bool fearless);

		bool Find_Path_Hierarchical(Cell const & from, Cell const & to, MZoneType mzone, FootClass const * foot);
		void Ban_Blocked_Subzone_Edges(FootClass const * foot);
		bool Subzone_Edge_Banned(int subzone1, int subzone2, int subzone_level);
		void Ban_Subzone_Edge(int subzone1, int subzone2, int subzone_level);
		void Ban_Neighborhood_Subzone_Edges(int subzone, int subzone_level);

	private:

		// Nothing changes these four settings.
		bool IsAvoidBridges;

		bool IsAvoidPathCollision;

		float MovementCostMultiplier;

		bool UseLocomotorEnterCheck;

		RegularNodePool * RegularNodes;

		PriorityQueueClass<RegularOpenNode> * RegularQueue;

		// One entry per cell. The costs are only valid if the cell is marked with UniqueID.
		int * RegularVisited;

		int * RegularBridgeVisited;

		float * RegularBridgeMovementCosts;

		float * RegularMovementCosts;

		int UniqueID;

		// Set, but never used.
		int ObjectSpeed;

		int CurrentCellHeight;

		int DestCellHeight;

		// HS is the hierarchical search.
		bool IsHSEnabled;

		ObstacleAvoidanceType Avoidance;

		// One entry per subzone. UniqueID marks the entries of the current search.
		int * HierOnPath[SUBZONE_COUNT];

		int * HierOpened[SUBZONE_COUNT];

		float * HierCosts[SUBZONE_COUNT];

		std::vector<AStarHierarchicalNode> HierNodePool;

		PriorityQueueClass<AStarHierarchicalNode> * HierQueue;

		// How far the search has followed the subzones, and the cell where it was then.
		int HierNodeIndex;

		Cell HierLastNodeCell;

		// Pairs of subzones. The lower ID comes first.
		std::set<std::pair<int, int>> HierBannedEdges[SUBZONE_COUNT];

		int HierSubzonePath[SUBZONE_COUNT][500];

		int HierSubzonePathCount[SUBZONE_COUNT];
};

Cell Follow_Path(Cell const & cell, int count, FacingType const * path);

int Map_Cell_Index(Cell const & cell);
int Map_Cell_Count(void);

extern int AStarFacingToOffset[FACING_COUNT];
