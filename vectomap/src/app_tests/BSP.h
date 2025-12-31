#pragma once

#include "batch/BatchVertexBuffer.h"

#include <vector>

class BSPNode
{
public:

	BSPNode() { BSPBehind = nullptr; BSPFront = nullptr; }
	// Create tree:
	void AddLine(Vec2 p1, Vec2 p2);
	int HalfSpaceSeparation(Vec2 p);
	Vec2 SplitLine(Vec2 p1, Vec2 p2);
	// Check point:
	bool CheckPoint(Vec2 p);
	// Clear:
	void Clear();
	bool DeleteLine(Vec2 p1, Vec2 p2);
	
private:
	std::vector<Vec2> BSPline;	// 2 points (Vec2) for each line
	BSPNode* BSPFront;			// lines or sub-lines in front of the BSPline
	BSPNode* BSPBehind;			// lines or sub-lines behind of the BSPline
};