#include "TurnManager.h"

#include <algorithm>
#include <stdexcept>

TurnManager::TurnManager(double baseTurnInterval)
    : baseTurnInterval_(baseTurnInterval)
{
    if (baseTurnInterval_ <= 0.0)
        throw std::invalid_argument("base turn interval must be positive");
}

void TurnManager::StartTurnManager(std::vector<TacticalUnit> &units)
{
    nextActionTimes_.clear();
    currentTime_ = 0.0;
    currentUnitId_ = -1;

    // 创建每个单位的下一回合行动时间表
    for (TacticalUnit &unit : units)
    {
        unit.SetMovedThisTurn(false);
        nextActionTimes_[unit.GetId()] = baseTurnInterval_ / unit.GetSpeed();
    }

    // 选择第一个行动角色
    SelectNextUnit(units);
}

void TurnManager::EndTurn(std::vector<TacticalUnit> &units)
{
    if (currentUnitId_ < 0)
        return;

    const TacticalUnit *current = FindUnitById(units, currentUnitId_);
    if (current != nullptr && !current->IsDead())
    {
        nextActionTimes_[currentUnitId_] =
            currentTime_ + baseTurnInterval_ / current->GetSpeed();
    }

    SelectNextUnit(units);
}

int TurnManager::GetCurrentUnitId() const
{
    return currentUnitId_;
}

double TurnManager::GetCurrentTime() const
{
    return currentTime_;
}

double TurnManager::GetNextActionTime(int unitId) const
{
    return nextActionTimes_.at(unitId);
}

std::vector<int> TurnManager::GetActionOrder(const std::vector<TacticalUnit> &units) const
{
    std::vector<const TacticalUnit *> alive;

    for (const TacticalUnit &unit : units)
    {
        if (!unit.IsDead() && nextActionTimes_.find(unit.GetId()) != nextActionTimes_.end())
            alive.push_back(&unit);
    }

    std::sort(alive.begin(), alive.end(),
              [this](const TacticalUnit *a, const TacticalUnit *b)
    {
        double timeA = nextActionTimes_.at(a->GetId());
        double timeB = nextActionTimes_.at(b->GetId());

        if (timeA != timeB)
            return timeA < timeB;

        if (a->GetSpeed() != b->GetSpeed())
            return a->GetSpeed() > b->GetSpeed();

        // 同时刻同速度：ID 小的（先创建的）优先。
        return a->GetId() < b->GetId();
    });

    std::vector<int> ids;
    ids.reserve(alive.size());
    for (const TacticalUnit *unit : alive)
        ids.push_back(unit->GetId());

    return ids;
}

void TurnManager::SelectNextUnit(std::vector<TacticalUnit> &units)
{
    // 取单位行动顺序
    std::vector<int> order = GetActionOrder(units);
    if (order.empty())
    {
        currentUnitId_ = -1;
        return;
    }

    // 得到当前行动单位id，当前时间
    currentUnitId_ = order.front();
    currentTime_ = nextActionTimes_.at(currentUnitId_);//带边界检查的提取

    // 设置角色状态为未移动
    TacticalUnit *next = FindUnitById(units, currentUnitId_);
    if (next != nullptr)
        next->SetMovedThisTurn(false);
}