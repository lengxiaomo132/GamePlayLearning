#include "raylib.h"
#include "BoardRenderer.h"
#include "PlayerController.h"
#include <vector>

int main()
{
    GridMap map(8, 8);

    std::vector<TacticalUnit> units;
    units.emplace_back(1, 1, "Kage");
    units.emplace_back(5, 1, "Qage");
    units.emplace_back(4, 1, "Eage");
    units.emplace_back(3, 1, "Aage");
    units.emplace_back(7, 1, "Mage");

    BoardRenderer renderer(map, 50, 50, 100);
    PlayerController controller;

    InitWindow(1000, 1000, "Mini Tactics Board");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            controller.HandleClick(renderer.GetHoveredPos(), units, map);

        BeginDrawing();
        ClearBackground(WHITE);

        renderer.DrawBoard();
        renderer.DrawMovementRange(controller.GetReachableCells());
        renderer.DrawUnits(units);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
