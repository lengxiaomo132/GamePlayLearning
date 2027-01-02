#pragma once

#include <vector>

#include "raylib.h"
#include "GridMap.h"
#include "GridPos.h"
#include "TacticalUnit.h"

class BoardRenderer
{
public:
    // 构造函数：
    BoardRenderer(const GridMap &map,
                  int originX, int originY, int tileSize);
    // 底图、黑色格线、普通悬停的蓝色
    void DrawBoard() const;
    // 绿色可达格
    void DrawMovementRange(const std::vector<GridPos> &cells) const;
    // 红色攻击范围
    void DrawAttackRange(const std::vector<GridPos> &cells) const;
    // 用金黄色底标出当前行动者所在的格子。
    void DrawActiveUnit(const std::vector<TacticalUnit> &units,
                        int activeUnitId) const;
    // 绘制单位
    void DrawUnits(const std::vector<TacticalUnit> &units) const;
    // 左侧行动顺序表：第一名的文字金色，其余蓝色，左侧一条绿色竖线。
    void DrawTurnOrder(const std::vector<TacticalUnit> &units,
                       const std::vector<int> &unitIds) const;
    // 画一个通用按钮；enabled 为 false 时用灰色显示，不能点击。
    void DrawButton(Rectangle bounds, const char *text,
                    int fontSize, bool enabled) const;

    // 把屏幕坐标转换成棋盘格子坐标；不在棋盘范围内返回 {-1, -1}。
    GridPos GetGridPosAt(Vector2 screenPos) const;
    // 返回角色所在格的屏幕矩形，用来摆放角色旁边的操作菜单。
    Rectangle GetUnitTileRect(const TacticalUnit &unit) const;
    GridPos GetHoveredPos() const; // 读取鼠标所指格子

private:
    // 根据阵营返回角色文字颜色，只在本类内部使用。
    static Color GetFactionColor(Faction faction);

private:
    const GridMap &map_;
    int originX_;
    int originY_;
    int tileSize_;
};
