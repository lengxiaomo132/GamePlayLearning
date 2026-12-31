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
    // 鼠标点击选中角色，再次点击取消选中，点击可达格改变角色坐标，取消选中
    void HandleClick(const GridPos &cell,
                     std::vector<TacticalUnit> &units,
                     const GridMap &map);

    // Getter:
    int GetSelectedIndex() const;
    const std::vector<GridPos> &GetReachableCells() const;

private:
    void ClearSelection(); // 取消选中

    int selectedIndex_ = -1; //
    std::vector<GridPos> reachableCells_;
};