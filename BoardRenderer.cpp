#include "BoardRenderer.h"

#include <string>

#include "raylib.h"

BoardRenderer::BoardRenderer(const GridMap &map,
                             int originX, int originY, int tileSize)
    : map_(map),
      originX_(originX), originY_(originY), tileSize_(tileSize)
{
}

void BoardRenderer::DrawBoard() const
{
    const GridPos hovered = GetHoveredPos();

    for (int row = 0; row < map_.GetHeight(); ++row)
    {

        for (int column = 0; column < map_.GetWidth(); ++column)
        {
            int screenX = originX_ + column * tileSize_;
            int screenY = originY_ + row * tileSize_;

            bool isHovered = (column == hovered.x && row == hovered.y);
            Color fill = isHovered ? Color{170, 210, 250, 255} : WHITE;

            DrawRectangle(screenX, screenY, tileSize_, tileSize_, fill);
            DrawRectangleLines(screenX, screenY, tileSize_, tileSize_, BLACK);
        }
    }
}

void BoardRenderer::DrawMovementRange(const std::vector<GridPos> &cells) const
{
    const GridPos hovered = GetHoveredPos();

    for (const GridPos &cell : cells) // 遍历可达格
    {
        int screenX = originX_ + cell.x * tileSize_;
        int screenY = originY_ + cell.y * tileSize_;

        bool isHovered = (cell.x == hovered.x && cell.y == hovered.y);

        // 普通可达格浅绿；鼠标悬停的可达格深绿
        Color fill = isHovered ? Color{100, 190, 120, 255}
                               : Color{170, 228, 184, 255};

        DrawRectangle(screenX, screenY, tileSize_, tileSize_, fill);

        // 重新画一次黑边，避免绿色填充盖住 DrawBoard() 画的格线
        DrawRectangleLines(screenX, screenY, tileSize_, tileSize_, BLACK);
    }
}

void BoardRenderer::DrawAttackRange(const std::vector<GridPos> &cells) const
{
    const GridPos hovered = GetHoveredPos();

    for (const GridPos &cell : cells)
    {
        int screenX = originX_ + cell.x * tileSize_;
        int screenY = originY_ + cell.y * tileSize_;

        bool isHovered = (cell.x == hovered.x && cell.y == hovered.y);
        // 鼠标指着的格子变色
        Color fill = isHovered ? Color{235, 120, 120, 255}
                               : Color{255, 190, 190, 255};

        DrawRectangle(screenX, screenY, tileSize_, tileSize_, fill);
        DrawRectangleLines(screenX, screenY, tileSize_, tileSize_, BLACK);
    }
}

void BoardRenderer::DrawUnits(const std::vector<TacticalUnit> &units) const
{
    const int fontSize = tileSize_ / 2;
    const int hpFontSize = 16;

    for (const TacticalUnit &unit : units)
    {
        if (unit.IsDead())
            continue;

        int screenX = originX_ + unit.GetX() * tileSize_;
        int screenY = originY_ + unit.GetY() * tileSize_;

        std::string initial(1, unit.GetName()[0]);
        int textWidth = MeasureText(initial.c_str(), fontSize);
        int textX = screenX + (tileSize_ - textWidth) / 2;
        int textY = screenY + 16;

        Color color = GetFactionColor(unit.GetFactionId());
        DrawText(initial.c_str(), textX, textY, fontSize, color);

        std::string hpText = "HP " + std::to_string(unit.GetHp());
        int hpWidth = MeasureText(hpText.c_str(), hpFontSize);
        DrawText(hpText.c_str(),
                 screenX + (tileSize_ - hpWidth) / 2,
                 screenY + tileSize_ - hpFontSize - 6,
                 hpFontSize, DARKGRAY);
    }
}
void BoardRenderer::DrawActiveUnit(const std::vector<TacticalUnit> &units,
                                   int activeUnitId) const
{
    // 检测角色合法,存活
    const TacticalUnit *unit = FindUnitById(units, activeUnitId);
    if (unit == nullptr || unit->IsDead())
        return;

    int screenX = originX_ + unit->GetX() * tileSize_;
    int screenY = originY_ + unit->GetY() * tileSize_;

    // 当前行动者的底色用金黄色；重画黑边保持格线完整
    DrawRectangle(screenX, screenY, tileSize_, tileSize_,
                  Color{255, 220, 120, 255});
    DrawRectangleLines(screenX, screenY, tileSize_, tileSize_, BLACK);
}

void BoardRenderer::DrawTurnOrder(const std::vector<TacticalUnit> &units,
                                  const std::vector<int> &unitIds) const
{
    if (unitIds.empty())
        return;

    // 定义绘制基本信息
    const int lineX = 30;
    const int textX = 54;
    const int startY = 90;
    const int rowSpacing = 72;
    const int fontSize = 32;        // 其他角色字号
    const int currentFontSize = 40; // 当前行动者字号，以后只改这一处

    // 计算末行坐标(减1是因为乘以行间距)
    int lastRowY = startY + (static_cast<int>(unitIds.size()) - 1) * rowSpacing;

    // 绿色竖线：从第一名延伸到最后一名的下方就停止
    DrawRectangle(lineX, startY, 6, lastRowY - startY + fontSize,
                  Color{45, 165, 90, 255});

    // 渲染名字
    for (int i = 0; i < static_cast<int>(unitIds.size()); ++i)
    {
        // 找角色
        const TacticalUnit *unit = FindUnitById(units, unitIds[i]);
        if (unit == nullptr)
            continue;

        Color color;
        if (i == 0)
            color = Color{218, 165, 32, 255}; // 当前行动者：金色
        else
            color = GetFactionColor(unit->GetFactionId()); // 我方蓝、敌方红

        // 第一位字体变大
        int nameFontSize = (i == 0) ? currentFontSize : fontSize;
        DrawText(unit->GetName().c_str(),
                 textX, startY + i * rowSpacing, nameFontSize, color);
    }
}

void BoardRenderer::DrawButton(Rectangle bounds, const char *text,
                               int fontSize, bool enabled) const
{
    Color fill = enabled ? Color{232, 232, 232, 255}
                         : Color{205, 205, 205, 255};
    Color textColor = enabled ? BLACK : Color{120, 120, 120, 255};

    DrawRectangleRec(bounds, fill);
    DrawRectangleLinesEx(bounds, 2.0f, BLACK);

    int textWidth = MeasureText(text, fontSize);
    DrawText(text,
             static_cast<int>(bounds.x + (bounds.width - textWidth) / 2.0f),
             static_cast<int>(bounds.y + (bounds.height - fontSize) / 2.0f),
             fontSize, textColor);
}

GridPos BoardRenderer::GetGridPosAt(Vector2 screenPos) const
{
    int column = -1;
    int row = -1;

    int boardRight = originX_ + map_.GetWidth() * tileSize_;
    int boardBottom = originY_ + map_.GetHeight() * tileSize_;

    if (screenPos.x >= originX_ && screenPos.x < boardRight &&
        screenPos.y >= originY_ && screenPos.y < boardBottom)
    {
        column = (static_cast<int>(screenPos.x) - originX_) / tileSize_;
        row = (static_cast<int>(screenPos.y) - originY_) / tileSize_;
    }

    return GridPos{column, row};
}

Rectangle BoardRenderer::GetUnitTileRect(const TacticalUnit &unit) const
{
    float x = static_cast<float>(originX_ + unit.GetX() * tileSize_);
    float y = static_cast<float>(originY_ + unit.GetY() * tileSize_);
    return Rectangle{x, y, static_cast<float>(tileSize_), static_cast<float>(tileSize_)};
}

GridPos BoardRenderer::GetHoveredPos() const
{
    return GetGridPosAt(GetMousePosition());
}

Color BoardRenderer::GetFactionColor(Faction faction)
{
    return faction == Faction::Player
               ? Color{35, 100, 210, 255} // 我方蓝色
               : Color{210, 50, 50, 255}; // 敌方红色
}
