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

struct CellNode {
	Cell Element;

	float Score;

	CellNode(void) {}

	CellNode(Cell &cell) {
		Element = cell;
	}

	CellNode(Cell const & cell, float score) : Element(cell), Score(score) {}

	// These only compare the scores.
	bool operator==(const CellNode & other) const { return((double)Score == (double)other.Score); }
	bool operator!=(const CellNode & other) const { return((double)Score != (double)other.Score); }
	bool operator<(const CellNode & other) const { return((double)Score < (double)other.Score); }
	bool operator>(const CellNode & other) const { return((double)Score > (double)other.Score); }
	bool operator<=(const CellNode & other) const { return((double)Score <= (double)other.Score); }
	bool operator>=(const CellNode & other) const { return((double)Score >= (double)other.Score); }

	template<typename S>
	void Serialize(S & stream)
	{
		stream.Serialize(Element);
		stream.Serialize(Score);
	}
};



struct AStarHierarchicalNode {
	int PoolIndex;

	// Position in HierNodePool, or -1 for the first node.
	int ParentIndex;

	int SubzoneID;

	float Score;

	int Depth;

	AStarHierarchicalNode(void) {}

	// These only compare the scores.
	bool operator==(const AStarHierarchicalNode & other) const { return((double)Score == (double)other.Score); }
	bool operator!=(const AStarHierarchicalNode & other) const { return((double)Score != (double)other.Score); }
	bool operator<(const AStarHierarchicalNode & other) const { return((double)Score < (double)other.Score); }
	bool operator>(const AStarHierarchicalNode & other) const { return((double)Score > (double)other.Score); }
	bool operator<=(const AStarHierarchicalNode & other) const { return((double)Score <= (double)other.Score); }
	bool operator>=(const AStarHierarchicalNode & other) const { return((double)Score >= (double)other.Score); }

};
