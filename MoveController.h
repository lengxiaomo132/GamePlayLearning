#pragma once

#include <vector>

#include "GridMap.h"
#include "GridPos.h"
#include "TacticalUnit.h"

// 管理移动模式下的绿色可达格和点击移动。
class MoveController
{
public:
    // 进入移动模式：计算 activeUnitId 角色的可达格。
    void BeginMove(const std::vector<TacticalUnit> &units,
                   const GridMap &map,
                   int activeUnitId);
    // 处理移动模式中的格子点击：点自己取消，点绿色格移动并退出，
    // 其他点击忽略。返回 true 表示应退出移动模式。
    bool HandleMoveClick(const GridPos &cell,
                         std::vector<TacticalUnit> &units,
                         int activeUnitId);
    // 退出移动模式，清空绿色可达格。
    void ClearMovement();

    // Getter:
    const std::vector<GridPos> &GetReachableCells() const;

private:
    std::vector<GridPos> reachableCells_; // 当前移动模式的可达格
};