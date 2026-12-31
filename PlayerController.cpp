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

void PlayerController::HandleClick(const GridPos &cell,
                                   std::vector<TacticalUnit> &units,
                                   const GridMap &map)
{
    if (selectedIndex_ >= 0)
    {
        TacticalUnit &selected = units[selectedIndex_];

        // 再点自己：取消选中
        if (cell.x == selected.GetX() && cell.y == selected.GetY())
        {
            ClearSelection();
            return;
        }

        // 点在绿色格：移动并结束本次选中
        for (const GridPos &pos : reachableCells_)
        {
            if (pos.x == cell.x && pos.y == cell.y)
            {
                selected.SetPosition(cell.x, cell.y);
                ClearSelection();
                return;
            }
        }

        // 点其他角色、不可达格、棋盘外：全部忽略
        return;
    }

    // 没有选中角色：点到一个存活角色就选中它
    for (int i = 0; i < static_cast<int>(units.size()); ++i)
    {
        if (!units[i].IsDead() &&
            units[i].GetX() == cell.x &&
            units[i].GetY() == cell.y)
        {
            selectedIndex_ = i;
            reachableCells_ = ComputeReachableCells(units[i], map, units);
            return;
        }
    }
}