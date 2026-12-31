#pragma once

#include <vector>

#include "GridMap.h"
#include "GridPos.h"
#include "TacticalUnit.h"

class BoardRenderer
{
public:
    // 构造函数：
    BoardRenderer(const GridMap &map,
                  int originX, int originY, int tileSize);

    void DrawBoard() const;//底图、黑色格线、普通悬停的蓝色
    void DrawMovementRange(const std::vector<GridPos> &cells) const; // 绿色可达格
    void DrawUnits(const std::vector<TacticalUnit> &units) const;//绘制单位

    GridPos GetHoveredPos() const;

private:
    const GridMap &map_;
    int originX_;
    int originY_;
    int tileSize_;
};
