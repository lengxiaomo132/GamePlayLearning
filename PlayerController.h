#pragma once

#include <vector>

#include "GridMap.h"
#include "GridPos.h"
#include "TacticalUnit.h"

// 保存当前选中角色的 ID 和绿色可达格缓存；不读鼠标、不画图。
class PlayerController
{
public:
    // 处理一次格子点击，activeUnitId 是当前行动者的角色 ID：
    // 未选中时,点击当前行动者则选中,并计算可达格；已选中时,点自己取消选中，
    // 点绿色可达格则移动一次并标记已移动，其他点击忽略。
    void HandleClick(const GridPos &cell,
                     std::vector<TacticalUnit> &units,
                     const GridMap &map,
                     int activeUnitId);
    // 清空选中角色和绿色可达格（移动完成或换回合时调用）。
    void ClearSelection();

    // Getter:
    int GetSelectedUnitId() const;
    const std::vector<GridPos> &GetReachableCells() const;

private:
    int selectedUnitId_ = -1;             // 当前选中角色 ID，-1 表示未选中
    std::vector<GridPos> reachableCells_; // 当前选中角色的可达格缓存
};