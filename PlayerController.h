#pragma once

#include <vector>

#include "GridMap.h"
#include "GridPos.h"
#include "TacticalUnit.h"

// 保存“当前选中哪个角色”和“哪些格子是绿色”。
// 不读取鼠标、不画图；鼠标点击先由 main 换成 GridPos 再交给它。
class PlayerController
{
public:
    // 处理一次格子点击：未选中时选中当前行动者；已选中时点自己取消、
    // 点绿色可达格则移动并标记已移动；其他点击忽略。
    void HandleClick(const GridPos &cell,
                     std::vector<TacticalUnit> &units,
                     const GridMap &map,
                     int activeUnitIndex);
    void ClearSelection(); // 取消选中
    
    // Getter:
    int GetSelectedIndex() const;
    const std::vector<GridPos> &GetReachableCells() const;

private:
    int selectedIndex_ = -1; //
    std::vector<GridPos> reachableCells_;
};