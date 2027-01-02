#pragma once

#include <algorithm>
#include <cstdlib>
#include <vector>

#include "GridMap.h"
#include "GridPos.h"
#include "MovementSystem.h"
#include "TacticalUnit.h"

// 两个格子是否在周围八格内，不包含同一格。
inline bool IsWithinBasicAttackRange(int fromX, int fromY, int targetX, int targetY)
{
    int dx = std::abs(fromX - targetX);
    int dy = std::abs(fromY - targetY);
    return dx <= 1 && dy <= 1 && (dx + dy) > 0;
}

// 封装函数 IsWithinBasicAttackRange
inline bool IsWithinBasicAttackRange(const TacticalUnit &attacker,
                                     const TacticalUnit &target)
{
    return IsWithinBasicAttackRange(attacker.GetX(), attacker.GetY(),
                                    target.GetX(), target.GetY());
}

// 负责普通攻击的规则和执行。目前没有成员变量，函数都是静态函数。
class CombatController
{
public:
    // 双方存活、是敌人、目标在周围八格内才能普攻。
    bool CanBasicAttack(const TacticalUnit &attacker,
                        const TacticalUnit &target) const
    {
        return !attacker.IsDead() && !target.IsDead() &&
               AreEnemies(attacker, target) &&
               IsWithinBasicAttackRange(attacker, target);
    }

    // 普攻伤害最低为 1。
    int GetBasicAttackDamage(const TacticalUnit &attacker,
                             const TacticalUnit &target) const
    {
        return std::max(1, attacker.GetAttack() - target.GetDefense());
    }

    // 执行普攻，返回实际扣除的 HP；不能攻击时返回 0。
    int PerformBasicAttack(TacticalUnit &attacker, TacticalUnit &target) const
    {
        if (!CanBasicAttack(attacker, target))
            return 0;

        return target.TakeDamage(GetBasicAttackDamage(attacker, target));
    }

    // 红色范围：
    // 可移动到的格子 + 从当前位置或这些格子能攻击到的周围八格。
    // 不包含角色自己当前所在的格子。
    std::vector<GridPos> ComputeBasicAttackRange(
        const TacticalUnit &unit,
        const GridMap &map,
        const std::vector<TacticalUnit> &units) const
    {
        std::vector<GridPos> result;
        if (unit.IsDead())
            return result;

        const int width = map.GetWidth();
        const int height = map.GetHeight();
        if (width <= 0 || height <= 0)
            return result;

        // 用一个长度 width * height 的布尔数组记录每个格子是否已经加入红色范围
        std::vector<bool> marked(width * height, false);

        // 尝试把某个格子标红,[&] 表示它可以访问外面的 result、marked、width、height 和 unit
        auto Mark = [&](int x, int y)
        {
            // 超出地图 → 忽略
            if (x < 0 || x >= width || y < 0 || y >= height)
                return;
            // 是角色自己的格子 → 忽略，保持金色高亮
            if (x == unit.GetX() && y == unit.GetY())
                return;

            // 二维坐标 (x, y) 被压成一维下标
            int index = y * width + x;

            // 已经标过 → 忽略，避免重复
            if (marked[index])
                return;
            // 没标过 → 设为 true，并加入 result
            marked[index] = true;
            result.push_back({x, y});
        };

        // 第一步：计入可达格
        std::vector<GridPos> reachable = ComputeReachableCells(unit, map, units);
        for (const GridPos &cell : reachable)
            Mark(cell.x, cell.y);
        // 给一个格子，把它周围八格都交给 Mark()
        auto AddAttackNeighbors = [&](const GridPos &from)
        {
            for (int dy = -1; dy <= 1; ++dy)
            {
                for (int dx = -1; dx <= 1; ++dx)
                {
                    if (dx == 0 && dy == 0)
                        continue;

                    Mark(from.x + dx, from.y + dy);
                }
            }
        };
        // 第二步：计入攻击格
        AddAttackNeighbors({unit.GetX(), unit.GetY()}); // 第一行处理“原地不移动直接攻击”的范围
        for (const GridPos &cell : reachable)
            AddAttackNeighbors(cell); // 第二行处理“先移动再攻击”的范围
        // 第三步：返回所有可攻击格
        return result;
    }

    // 对 cell 上的存活敌人执行一次普攻：
    // 找攻击落点 -> 移动到终点 -> 标记已移动 -> 扣血。
    // 攻击成功返回 true；没有敌人或够不到返回 false。
    bool TryBasicAttackAtCell(TacticalUnit &attacker,
                              const GridPos &cell,
                              const GridMap &map,
                              std::vector<TacticalUnit> &units) const
    {
        if (attacker.IsDead())
            return false;

        // 找被点击格上的存活敌人
        TacticalUnit *target = nullptr;
        for (TacticalUnit &unit : units)
        {
            if (!unit.IsDead() &&
                AreEnemies(attacker, unit) &&
                unit.GetX() == cell.x && unit.GetY() == cell.y)
            {
                target = &unit;
                break;
            }
        }

        if (target == nullptr)
            return false;

        std::vector<GridPos> path;
        if (!FindAttackPath(attacker, *target, map, units, path))
            return false;

        if (!path.empty())
            attacker.SetPosition(path.back().x, path.back().y);

        attacker.SetMovedThisTurn(true);

        return PerformBasicAttack(attacker, *target) > 0;
    }
};