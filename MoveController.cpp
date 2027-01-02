#include "MoveController.h"
#include "MovementSystem.h"

void MoveController::BeginMove(const std::vector<TacticalUnit> &units,
                               const GridMap &map,
                               int activeUnitId)
{
    ClearMovement();

    const TacticalUnit *active = FindUnitById(units, activeUnitId);
    if (active == nullptr || active->IsDead() || active->HasMovedThisTurn())
        return;

    reachableCells_ = ComputeReachableCells(*active, map, units);
}

bool MoveController::HandleMoveClick(const GridPos &cell,
                                     std::vector<TacticalUnit> &units,
                                     int activeUnitId)
{
    TacticalUnit *active = FindUnitById(units, activeUnitId);
    if (active == nullptr)
    {
        ClearMovement();
        return true;
    }

    // 再次点击角色自己：取消移动模式
    if (cell.x == active->GetX() && cell.y == active->GetY())
    {
        ClearMovement();
        return true;
    }

    // 点绿色格：移动一次并退出移动模式
    for (const GridPos &pos : reachableCells_)
    {
        if (pos.x == cell.x && pos.y == cell.y)
        {
            active->SetPosition(cell.x, cell.y);
            active->SetMovedThisTurn(true);
            ClearMovement();
            return true;
        }
    }

    // 其他点击忽略，继续留在移动模式
    return false;
}

void MoveController::ClearMovement()
{
    reachableCells_.clear();
}

const std::vector<GridPos> &MoveController::GetReachableCells() const
{
    return reachableCells_;
}