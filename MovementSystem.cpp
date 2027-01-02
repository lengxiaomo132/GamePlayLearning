#include "MovementSystem.h"

#include <algorithm>
#include <queue>

#include "CombatController.h"

namespace
{
    // 被任何一个其他角色占有，返回true，否则返回false
    bool IsOccupiedByAnotherAliveUnit(const GridPos &pos,
                                      const TacticalUnit &unit,
                                      const std::vector<TacticalUnit> &units)
    {
        for (const TacticalUnit &other : units)
        {
            if (other.GetId() == unit.GetId() || other.IsDead())
                continue;

            if (other.GetX() == pos.x && other.GetY() == pos.y)
                return true;
        }
        return false;
    }

    // 两份逻辑共用的 BFS 结果：最短步数和上一个格子。
    struct MovementBfsResult
    {
        std::vector<int> distance; // 每个格子的最短步数，-1 表示没走到过。
        std::vector<int> parent;   // 路线上的上一个格子下标(普攻时移动到的格子)
    };

    // 普通移动和自动找攻击落点共用的四方向 BFS。
    MovementBfsResult RunMovementBfs(const TacticalUnit &unit,
                                     const GridMap &map,
                                     const std::vector<TacticalUnit> &units)
    {
        MovementBfsResult result;

        const int width = map.GetWidth();
        const int height = map.GetHeight();
        const int startX = unit.GetX();
        const int startY = unit.GetY();

        // 角色不能出界
        if (unit.IsDead() || width <= 0 || height <= 0 ||
            startX < 0 || startX >= width || startY < 0 || startY >= height)
            return result;

        // 每个格子的最短步数，-1 表示没走到过。
        result.distance.assign(width * height, -1); // 创建一个数组，有width*height格，每个初始为-1
        result.parent.assign(width * height, -1);
        std::queue<GridPos> pending;

        // 记录角色位置为距离0，以角色位置开始BFS，算出可达格子
        int startIndex = startY * width + startX;
        result.distance[startIndex] = 0; // y*width+x 把二维格子坐标压成数组下标，每个格子不重叠
        pending.push({startX, startY});

        const int dx[4] = {1, -1, 0, 0}; // 这两组数表示四个相邻方向：右(1,0)、左(-1,0)、下(0,1)、上(0,-1)
        const int dy[4] = {0, 0, 1, -1};

        while (!pending.empty())
        {
            // 拿出等待队列里的一个格子
            GridPos current = pending.front();
            pending.pop();

            // 记录当前格距离角色距离，后面取合法相邻格时相邻格的距离会加1
            int currentIndex = current.y * width + current.x;
            int currentDistance = result.distance[currentIndex];
            // 检查他的范围有没有超过角色行动力
            if (currentDistance >= unit.GetMoveRange())
                continue;

            // 依次试四个方向的相邻格
            for (int direction = 0; direction < 4; ++direction)
            {
                // 取四个方向中的一个
                GridPos next{current.x + dx[direction], current.y + dy[direction]};

                // 不出界
                if (next.x < 0 || next.x >= width ||
                    next.y < 0 || next.y >= height)
                    continue;

                // 没走过
                int index = next.y * width + next.x;
                if (result.distance[index] != -1)
                    continue;

                // 没被占
                if (IsOccupiedByAnotherAliveUnit(next, unit, units))
                    continue;

                // 记录当前位置可走到，距离加1，加入pending等待下一次探索
                result.distance[index] = currentDistance + 1;
                result.parent[index] = currentIndex;
                pending.push(next);
            }
        }

        return result;
    }
}

std::vector<GridPos> ComputeReachableCells(
    const TacticalUnit &unit,
    const GridMap &map,
    const std::vector<TacticalUnit> &units)
{
    std::vector<GridPos> result; // 可达格子集

    if (unit.IsDead() || unit.HasMovedThisTurn() || unit.GetMoveRange() <= 0)
        return result;

    MovementBfsResult bfs = RunMovementBfs(unit, map, units);
    if (bfs.distance.empty())
        return result;

    const int width = map.GetWidth();
    const int height = map.GetHeight();

    for (int y = 0; y < height; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
            if (bfs.distance[y * width + x] > 0)
                result.push_back({x, y});
        }
    }

    return result;
}

bool FindAttackPath(const TacticalUnit &attacker,
                    const TacticalUnit &target,
                    const GridMap &map,
                    const std::vector<TacticalUnit> &units,
                    std::vector<GridPos> &path)
{
    path.clear();

    if (attacker.IsDead() || target.IsDead() || !AreEnemies(attacker, target))
        return false;

    const int width = map.GetWidth();
    const int height = map.GetHeight();
    const int startX = attacker.GetX();
    const int startY = attacker.GetY();

    if (startX < 0 || startX >= width || startY < 0 || startY >= height)
        return false;

    const int startIndex = startY * width + startX;

    // 和普通移动共用同一份 BFS 结果。
    MovementBfsResult bfs = RunMovementBfs(attacker, map, units);
    if (bfs.distance.empty())
        return false;

    const int moveRange = attacker.GetMoveRange();

    // 已经移动过就只能原地攻击；否则可以使用剩余移动力。
    const int maxDistance = attacker.HasMovedThisTurn() ? 0 : moveRange;

    int bestIndex = -1;
    int bestDistance = maxDistance + 1;

    // 选能攻击到目标的落点中，移动步数最少的。
    for (int y = 0; y < height; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
            int index = y * width + x;
            int step = bfs.distance[index];

            if (step < 0 || step > maxDistance)
                continue;

            if (!IsWithinBasicAttackRange(x, y, target.GetX(), target.GetY()))
                continue;

            if (step < bestDistance)
            {
                bestDistance = step;
                bestIndex = index;
            }
        }
    }

    if (bestIndex < 0)
        return false;

    // 从落点沿 parent 回到起点，得到移动路径。
    int currentIndex = bestIndex;
    while (currentIndex != startIndex)
    {
        path.push_back({currentIndex % width, currentIndex / width});

        currentIndex = bfs.parent[currentIndex];
        if (currentIndex < 0)
        {
            path.clear();
            return false;
        }
    }

    std::reverse(path.begin(), path.end());
    return true;
}