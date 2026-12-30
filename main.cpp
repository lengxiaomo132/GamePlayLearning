#include "raylib.h"
#include "BoardRenderer.h"

int main()
{
    GridMap map(8, 8);
    BoardRenderer renderer(map, 50, 50, 100);
    InitWindow(1000, 1000, "2x3 Board");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {

        BeginDrawing();
        ClearBackground(WHITE);

        renderer.DrawBoard();

        EndDrawing();
    }

    CloseWindow();
    return 0;
}