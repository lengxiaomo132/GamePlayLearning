#pragma once

#include "GridMap.h"
#include "TacticalUnit.h"

struct MousePos
{
    int x_;
    int y_;
};

class BoardRenderer
{
public:
    BoardRenderer(const GridMap &map, int originX, int originY, int tileSize);
    void DrawBoard() const;
    void DrawUnits(const std::vector<TacticalUnit> &units) const;

private:
    MousePos GetHoveredPos() const;

private:
    const GridMap &map_;
    int originX_;
    int originY_;
    int tileSize_;
};
