#pragma once

#include <unordered_map>
#include <vector>

#include "TacticalUnit.h"

// 按速度安排行动次序：下一次行动时刻最早的角色先行动。
class TurnManager
{
public:
    // 设置所有角色共用的基础回合间隔。
    explicit TurnManager(double baseTurnInterval = 100.0);
    // 初始化行动时刻表(nextActionTimes_)：按“基础间隔 / SPD”计算首次时刻，并选出先手。
    void StartTurnManager(std::vector<TacticalUnit> &units);
    // 结束当前角色的回合：安排它的下次行动时刻，再选出下一个行动者。
    void EndTurn(std::vector<TacticalUnit> &units);

    // Getter函数：
    int GetCurrentUnitId() const;
    double GetCurrentTime() const;
    double GetNextActionTime(int unitId) const;
    // 返回按行动顺序排列的角色 ID 列表，第一个是当前行动者。
    std::vector<int> GetActionOrder(const std::vector<TacticalUnit> &units) const;
    
private:
    // 把下一个角色设为当前行动者，更新当前时刻并重置“已移动”。
    void SelectNextUnit(std::vector<TacticalUnit> &units);

    double baseTurnInterval_;             // 所有角色共用的基础回合间隔
    double currentTime_ = 0.0;            // 当前战斗内部时刻
    int currentUnitId_  = -1;           // 当前行动者id
    std::unordered_map<int, double> nextActionTimes_; // 角色 ID -> 下次行动时刻
};