#include "PlayerController.h"
#include "MovementSystem.h"

void PlayerController::ClearSelection()
{
    selectedUnitId_ = -1;
    reachableCells_.clear();
}

int PlayerController::GetSelectedUnitId() const
{
    return selectedUnitId_;
}

const std::vector<GridPos> &PlayerController::GetReachableCells() const
{
    return reachableCells_;
}

void PlayerController::HandleClick(const GridPos &cell,
                                   std::vector<TacticalUnit> &units,
                                   const GridMap &map,
                                   int activeUnitId)
{
    //检测当前行动角色存在
    TacticalUnit *activeUnit = FindUnitById(units, activeUnitId);
    if (activeUnit == nullptr)
    {
        ClearSelection();
        return;
    }

    // 行动者换了就清除旧的选中状态
    if (selectedUnitId_ != -1 && selectedUnitId_ != activeUnitId)
        ClearSelection();

    // 选中角色后操作
    if (selectedUnitId_ != -1)
    {
        //检测选中角色存在
        TacticalUnit *selected = FindUnitById(units, selectedUnitId_);
        if (selected == nullptr)
        {
            ClearSelection();
            return;
        }

        //再次点击选中角色取消选中
        if (cell.x == selected->GetX() && cell.y == selected->GetY())
        {
            ClearSelection();
            return;
        }

        //点击可到达格子就移动
        for (const GridPos &pos : reachableCells_)
        {
            if (pos.x == cell.x && pos.y == cell.y)
            {
                selected->SetPosition(cell.x, cell.y);
                selected->SetMovedThisTurn(true);
                ClearSelection();
                return;
            }
        }

        return;
    }

    // 只能选中当前行动者；已死亡或本回合已移动则不能再选
    if (activeUnit->IsDead() || activeUnit->HasMovedThisTurn())
        return;

    //选中当前行动单位,计算可达格
    if (cell.x == activeUnit->GetX() && cell.y == activeUnit->GetY())
    {
        selectedUnitId_ = activeUnitId;
        reachableCells_ = ComputeReachableCells(*activeUnit, map, units);
    }
}
