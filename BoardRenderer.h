#pragma once

#include "GridMap.h"

struct MousePos
{
    int x_;
    int y_;
};

class BoardRenderer
{
public:
    BoardRenderer(const GridMap &map, int originX, int originY, int tileSize);
    void DrawBoard();
    

private:
    MousePos GetHoveredPos();

private:
    GridMap map_;
    int originX_;
    int originY_;
    int tileSize_;
};
