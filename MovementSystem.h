#pragma once

#include <vector>

#include "GridMap.h"
#include "GridPos.h"
#include "TacticalUnit.h"

// 四方向 BFS：返回该角色可达、且可停留的格子，不包含起点。
std::vector<GridPos> ComputeReachableCells(
    const TacticalUnit &unit,
    const GridMap &map,
    const std::vector<TacticalUnit> &units);