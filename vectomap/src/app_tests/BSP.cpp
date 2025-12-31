#include "BSP.h"

#include "glm/glm.hpp"

int BSPNode::HalfSpaceSeparation(Vec2 p)
{
    // V = BSPline.p1-p
    Vec2 v = { BSPline[0].x - p.x, BSPline[0].y - p.y };
    // Create Normal line 
    glm::vec3 norm = glm::normalize(glm::cross(
        glm::vec3(BSPline[0].x - BSPline[1].x, BSPline[0].y - BSPline[1].y, 0.0f),
        glm::vec3(BSPline[1].x - BSPline[1].x, BSPline[1].y - BSPline[1].y, 1.0f)));
    // if N·V (dot product) > 0 --> m_halfSpaceTest = false
    float dotProduct = glm::dot(glm::vec2(norm.x, norm.y), glm::vec2(v.x, v.y));
    //std::cout << "DotProduct: " << dotProduct << std::endl;
    if (abs(dotProduct) < 5)
        return 0;
    if (dotProduct > 5)
        return -1;
    return 1;
}

Vec2 BSPNode::SplitLine(Vec2 p1, Vec2 p2)
{
    float x1 = BSPline[0].x;    float y1 = BSPline[0].y;
    float x2 = BSPline[1].x;    float y2 = BSPline[1].y;
    float x3 = p1.x;            float y3 = p1.y;
    float x4 = p2.x;            float y4 = p2.y;

    Vec2 pInter;

    float leftUp = glm::determinant(glm::mat2(x1, y1, x2, y2));

    float leftDown = glm::determinant(glm::mat2(x3, y3, x4, y4));

    float div = glm::determinant(glm::mat2(
        glm::determinant(glm::mat2(x1, 1.0f, x2, 1.0f)),
        glm::determinant(glm::mat2(y1, 1.0f, y2, 1.0f)),
        glm::determinant(glm::mat2(x3, 1.0f, x4, 1.0f)),
        glm::determinant(glm::mat2(y3, 1.0f, y4, 1.0f))
    ));

    pInter.x = glm::determinant(glm::mat2(
        leftUp,
        glm::determinant(glm::mat2(x1, 1.0f, x2, 1.0f)),
        leftDown,
        glm::determinant(glm::mat2(x3, 1.0f, x4, 1.0f))
    ));
    pInter.x /= div;

    pInter.y = glm::determinant(glm::mat2(
        leftUp,
        glm::determinant(glm::mat2(y1, 1.0f, y2, 1.0f)),
        leftDown,
        glm::determinant(glm::mat2(y3, 1.0f, y4, 1.0f))
    ));
    pInter.y /= div;

    return pInter;

}

void BSPNode::AddLine(Vec2 p1, Vec2 p2)
{
    // If there is no line assigned to the node, assign the current line and create the child nodes
	if (BSPline.empty())
	{
		BSPline.push_back(p1);
		BSPline.push_back(p2);
        BSPFront = new BSPNode;
        BSPBehind = new BSPNode;
	}
    else
    {
        Vec2 pInter;
        // Search if the points are in front (1) or behind (-1) the BSPline
        int o1 = HalfSpaceSeparation(p1);
        int o2 = HalfSpaceSeparation(p2);
        // if one vertex is in front and the other behind, split into two new lines and move them to the respective BSPNode*
        if (o1 != 0 && o2 != 0 && o1 != o2)
        {
            pInter = SplitLine(p1, p2);
            if (o1 == 1)
            {
                BSPFront->AddLine(p1, pInter);
                BSPBehind->AddLine(pInter, p2);
            }
            else if (o1 == -1)
            {
                BSPFront->AddLine(pInter, p2);
                BSPBehind->AddLine(p1, pInter);
            }
        }
        else
        {
            if (o1 == 1 || o2 == 1)
                BSPFront->AddLine(p1, p2);
            else if (o1 == -1 || o2 == -1)
                BSPBehind->AddLine(p1, p2);
        }
    }
}

bool BSPNode::CheckPoint(Vec2 p)
{
    if (BSPline.empty())
        return false;

    int o = HalfSpaceSeparation(p);
    if (o >= 0)
    {
        if (BSPFront->BSPline.empty())
            return true;
        return BSPFront->CheckPoint(p);
    }
    else if (o == -1)
    {
        if (BSPBehind->BSPline.empty())
            return false;
        return BSPBehind->CheckPoint(p);
    }
}

void BSPNode::Clear()
{
    BSPline.clear();
    BSPFront = nullptr;
    BSPBehind = nullptr;
}

bool BSPNode::DeleteLine(Vec2 p1, Vec2 p2)
{
    Vec2 pInter;
    // Search if the points are in front (1) or behind (-1) the BSPline
    int o1 = HalfSpaceSeparation(p1);
    int o2 = HalfSpaceSeparation(p2);
    // if the Ps are the same as the current line, erase it
    if (p1 == BSPline[0] && p2 == BSPline[1])
    {
        Clear();
        return true;
    }
    // if one vertex is in front and the other behind, split into two new lines and move them to the respective BSPNode*
    else if (o1 != 0 && o2 != 0 && o1 != o2)
    {
        bool frontCleared = false, behindCleared = false;
        pInter = SplitLine(p1, p2);
        if (o1 == 1)
        {
            frontCleared = BSPFront->DeleteLine(p1, pInter);
            behindCleared = BSPBehind->DeleteLine(pInter, p2);
        }
        else if (o1 == -1)
        {
            frontCleared = BSPFront->DeleteLine(pInter, p2);
            behindCleared = BSPBehind->DeleteLine(p1, pInter);
        }

        return (frontCleared && behindCleared);
    }
    else
    {
        bool cleared = false;
        if (o1 == 1 || o2 == 1)
            cleared = BSPFront->DeleteLine(p1, p2);
        else if (o1 == -1 || o2 == -1)
            cleared = BSPBehind->DeleteLine(p1, p2);

        return cleared;
    }
    return false;
}