#include "TurnManager.h"

#include <stdexcept>
#include <algorithm>

TurnManager::TurnManager(double baseTurnInterval)
    : baseTurnInterval_(baseTurnInterval)
{
    if (baseTurnInterval_ <= 0.0)
        throw std::invalid_argument("base turn interval must be positive");
}

void TurnManager::StartTurnManager(std::vector<TacticalUnit> &units)
{
    // 初始化 nextActionTimes_ 数组，现在时间，现在行动单位
    nextActionTimes_.assign(units.size(), 0.0);
    currentTime_ = 0.0;
    currentUnitIndex_ = -1;

    // 设置每个角色第一次下次行动时间
    for (int i = 0; i < static_cast<int>(units.size()); ++i)
    {
        units[i].SetMovedThisTurn(false);
        // 速度越高，首次行动时刻越早。
        nextActionTimes_[i] = baseTurnInterval_ / units[i].GetSpeed();
    }

    // 选择第一个行动角色
    SelectNextUnit(units);
}

void TurnManager::EndTurn(std::vector<TacticalUnit> &units)
{
    if (currentUnitIndex_ < 0) // 防止访问units[-1]
        return;

    // 设置当前行动角色下一次行动时间
    if (!units[currentUnitIndex_].IsDead())
    {
        // 用本次行动的当前时刻，加上 SPD 决定的等待间隔。
        nextActionTimes_[currentUnitIndex_] =
            currentTime_ + (baseTurnInterval_ / units[currentUnitIndex_].GetSpeed());
    }

    SelectNextUnit(units);
}

int TurnManager::GetCurrentUnitIndex() const
{
    return currentUnitIndex_;
}

double TurnManager::GetCurrentTime() const
{
    return currentTime_;
}

double TurnManager::GetNextActionTime(int unitIndex) const
{
    return nextActionTimes_.at(unitIndex); // at和下标提取作用相同，但是at会自己检查边界，不会导致越界ub
}

std::vector<int> TurnManager::GetActionOrder(const std::vector<TacticalUnit> &units) const
{
    std::vector<int> order;

    int count = std::min(static_cast<int>(units.size()),
                         static_cast<int>(nextActionTimes_.size()));
    for (int i = 0; i < count; ++i)
    {
        if (!units[i].IsDead())
            order.push_back(i);
    }

    std::sort(order.begin(), order.end(), [&](int a, int b)//比较函数，用来决定 order 里两个下标谁应该排在前面
    {
        double timeA = nextActionTimes_[a];
        double timeB = nextActionTimes_[b];

        if (timeA != timeB)
            return timeA < timeB;//第一优先级：行动时刻更早的排前面

        double speedA = units[a].GetSpeed();
        double speedB = units[b].GetSpeed();
        if (speedA != speedB)
            return speedA > speedB;//第二优先级：速度更高的排前面

        return a < b;// 都一样的话，最后按下标决定：下标小的排前面
    });

    std::vector<int> ids;
    ids.reserve(order.size());
    for (int index : order)
        ids.push_back(units[index].GetId());

    return ids;
}

int TurnManager::FindNextUnit(const std::vector<TacticalUnit> &units) const
{
    //前后对比循环找出下一个行动时间最小，速度最快的角色，返回下标
    int best = -1;

    for (int i = 0; i < static_cast<int>(units.size()); ++i)
    {
        if (units[i].IsDead())
            continue;

        if (best == -1)
        {
            best = i; // 第一次循环，best=0，i变成1
            continue;
        }

        double time = nextActionTimes_[i];
        double bestTime = nextActionTimes_[best];

        if (time < bestTime ||                                                   // 第一种情况，下一个单位下次行动时间早
            (time == bestTime && units[i].GetSpeed() > units[best].GetSpeed())) // 第二种情况，下一次行动时间相同，比较单位速度，快的优先
        {
            best = i;
        }
    }

    return best;
}

void TurnManager::SelectNextUnit(std::vector<TacticalUnit> &units)
{
    int next = FindNextUnit(units);
    // 当单位列表全死或空时触发检测，直接返回没有下一个行动单位
    if (next == -1)
    {
        currentUnitIndex_ = -1;
        return;
    }

    // 正常则更新下一个行动角色并且更新现在回合时间
    currentUnitIndex_ = next;
    currentTime_ = nextActionTimes_[next];
    // 并且更改单位行动状态为已经移动，本次行动不可再次移动
    units[next].SetMovedThisTurn(false);
}