#include "raylib.h"
#include "BoardRenderer.h"

BoardRenderer::BoardRenderer(const GridMap &map, int originX, int originY, int tileSize)
    : map_(map), originX_(originX), originY_(originY), tileSize_(tileSize)
{
}

void BoardRenderer::DrawBoard()
{
    int hoveredPosX = GetHoveredPos().x_;
    int hoveredPosY = GetHoveredPos().y_;

    for (int row = 0; row < map_.GetHeight(); ++row)
    {

        for (int column = 0; column < map_.GetWidth(); ++column)
        {
            int screenX = originX_ + column * tileSize_;
            int screenY = originY_ + row * tileSize_;

            bool isHovered = (column == hoveredPosX && row == hoveredPosY);
            Color fill = isHovered ? Color{170, 210, 250, 255} : WHITE;

            DrawRectangle(screenX, screenY, tileSize_, tileSize_, fill);
            DrawRectangleLines(screenX, screenY, tileSize_, tileSize_, BLACK);
        }
    }
}

MousePos BoardRenderer::GetHoveredPos()
{
    Vector2 mouse = GetMousePosition();

    int hoveredColumn = -1;
    int hoveredRow = -1;
    int boardRight = originX_ + map_.GetWidth() * tileSize_;
    int boardBottom = originY_ + map_.GetHeight() * tileSize_;

    if (mouse.x >= originX_ && mouse.x < boardRight &&
        mouse.y >= originY_ && mouse.y < boardBottom)
    {
        hoveredColumn = (static_cast<int>(mouse.x) - originX_) / tileSize_;
        hoveredRow = (static_cast<int>(mouse.y) - originY_) / tileSize_;
    }
    return MousePos{hoveredColumn, hoveredRow};
}
