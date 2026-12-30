#include "raylib.h"
#include "BoardRenderer.h"
#include <vector>

int main()
{
    GridMap map(8, 8);
    
    std::vector<TacticalUnit> units;
    units.emplace_back(1, 1, "Kage");
    units.emplace_back(5, 1, "Mage");

    BoardRenderer renderer(map, 50, 50, 100);

    InitWindow(1000, 1000, "Mini Tactics Board");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {

        BeginDrawing();
        ClearBackground(WHITE);

        renderer.DrawBoard();
        renderer.DrawUnits(units);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
