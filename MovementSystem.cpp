#include "MovementSystem.h"

#include <queue>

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
}

std::vector<GridPos> ComputeReachableCells(
    const TacticalUnit &unit,
    const GridMap &map,
    const std::vector<TacticalUnit> &units)
{
    std::vector<GridPos> result; // 可达格子集

    if (unit.IsDead() || unit.HasMovedThisTurn() || unit.GetMoveRange() <= 0)
        return result;

    const int width = map.GetWidth();
    const int height = map.GetHeight();
    const int startX = unit.GetX();
    const int startY = unit.GetY();

    // 角色不能出界
    if (startX < 0 || startX >= width || startY < 0 || startY >= height)
        return result;

    // 每个格子的最短步数，-1 表示没走到过。
    std::vector<int> distance(width * height, -1); // 创建一个数组，有width*height格，每个初始为-1
    std::queue<GridPos> pending;

    // 记录角色位置为距离0，以角色位置开始BFS，算出可达格子
    distance[startY * width + startX] = 0; // y*width+x 把二维格子坐标压成数组下标，每个格子不重叠
    pending.push({startX, startY});

    const int dx[4] = {1, -1, 0, 0}; // 这两组数表示四个相邻方向：右(1,0)、左(-1,0)、下(0,1)、上(0,-1)
    const int dy[4] = {0, 0, 1, -1};

    while (!pending.empty())
    {
        // 拿出等待队列里的一个格子
        GridPos current = pending.front();
        pending.pop();

        // 记录当前格距离角色距离，后面取合法相邻格时相邻格的距离会加1
        int currentDistance = distance[current.y * width + current.x];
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
            if (distance[index] != -1)
                continue;

            // 没被占
            if (IsOccupiedByAnotherAliveUnit(next, unit, units))
                continue;

            // 记录当前位置可走到，距离加1，加入pending等待下一次探索，加入result输出为可走到的格子
            distance[index] = currentDistance + 1;
            pending.push(next);
            result.push_back(next);
        }
    }

    return result;
}