#include "GridMap.h"

GridMap::GridMap(int width, int height)
:width_(width), height_(height)
{
}

int GridMap::GetWidth() const
{
    return width_;
}

int GridMap::GetHeight() const
{
    return height_;
}
