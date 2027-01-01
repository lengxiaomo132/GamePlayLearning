#include "PlayerController.h"
#include "MovementSystem.h"

void PlayerController::ClearSelection()
{
    selectedIndex_ = -1;
    reachableCells_.clear();
}

int PlayerController::GetSelectedIndex() const
{
    return selectedIndex_;
}

const std::vector<GridPos> &PlayerController::GetReachableCells() const
{
    return reachableCells_;
}

void PlayerController::HandleClick(const GridPos &cell,//输入的是鼠标左键点击的格子，监听输入在main.cpp里面
                                   std::vector<TacticalUnit> &units,
                                   const GridMap &map,
                                   int activeUnitIndex)
{
    //检测当前行动角色在units列表
    if (activeUnitIndex < 0 || activeUnitIndex >= static_cast<int>(units.size()))
    {
        ClearSelection();
        return;
    }

    // 行动者换了就清除旧的选中状态
    if (selectedIndex_ != -1 && selectedIndex_ != activeUnitIndex)
        ClearSelection();

    TacticalUnit &activeUnit = units[activeUnitIndex];

    if (selectedIndex_ >= 0)
    {
        TacticalUnit &selected = units[selectedIndex_];

        // 再点自己：取消选中
        if (cell.x == selected.GetX() && cell.y == selected.GetY())
        {
            ClearSelection();
            return;
        }

        // 点绿色格：移动一次并标记本回合已移动
        for (const GridPos &pos : reachableCells_)
        {
            if (pos.x == cell.x && pos.y == cell.y)
            {
                selected.SetPosition(cell.x, cell.y);
                selected.SetMovedThisTurn(true);
                ClearSelection();
                return;
            }
        }

        // 其他情况（包括点其他角色）：忽略
        return;
    }

    // 只能选中当前行动者；已死亡或本回合已移动则不能再选
    if (activeUnit.IsDead() || activeUnit.HasMovedThisTurn())
        return;

    if (cell.x == activeUnit.GetX() && cell.y == activeUnit.GetY())
    {
        selectedIndex_ = activeUnitIndex;
        reachableCells_ = ComputeReachableCells(activeUnit, map, units);
    }
}