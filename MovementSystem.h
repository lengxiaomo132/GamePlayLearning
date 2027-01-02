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

// 找一条路，让 attacker 走到能普攻 target 的落点。
// path 不含起点、包含终点；如果原地就能攻击，path 为空。
// 找到可以攻击的位置返回 true，否则返回 false。
bool FindAttackPath(const TacticalUnit &attacker,
                    const TacticalUnit &target,
                    const GridMap &map,
                    const std::vector<TacticalUnit> &units,
                    std::vector<GridPos> &path);