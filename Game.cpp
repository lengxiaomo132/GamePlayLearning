#include "Game.h"

#include "raylib.h"

Game::Game()
    : map_(8, 8),
      turnManager_(100.0),
      renderer_(map_, 300, 50, 100)
{
    SetupUnits();//创建单位
    turnManager_.StartTurnManager(units_);//创建回合时间表
}

void Game::SetupUnits()
{
    units_.reserve(5);

    // x、y、名字、速度；其余属性继续使用默认值
    units_.emplace_back(1, 1, "Kage", 8);
    units_.emplace_back(5, 1, "Qage", 9);
    units_.emplace_back(4, 1, "Eage", 10);
    units_.emplace_back(3, 1, "Aage", 11);
    units_.emplace_back(7, 1, "Mage", 30);
}

void Game::HandleInput()
{
    int currentIndex = turnManager_.GetCurrentUnitIndex();

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        controller_.HandleClick(renderer_.GetHoveredPos(),
                                units_, map_, currentIndex);

        // 当前原型中，成功移动后立即结束该角色的回合。
        if (currentIndex >= 0 && units_[currentIndex].HasMovedThisTurn())
            turnManager_.EndTurn(units_);
    }
}

void Game::Draw()
{
    BeginDrawing();
    ClearBackground(WHITE);

    int currentIndex = turnManager_.GetCurrentUnitIndex();

    if (currentIndex >= 0)
    {
        DrawText(TextFormat("Current: %s   Time: %.2f",
                            units_[currentIndex].GetName().c_str(),
                            turnManager_.GetCurrentTime()),
                 300, 15, 24, DARKGREEN);
    }

    renderer_.DrawBoard();
    renderer_.DrawMovementRange(controller_.GetReachableCells());
    renderer_.DrawActiveUnit(units_, currentIndex);
    renderer_.DrawUnits(units_);
    renderer_.DrawTurnOrder(units_, turnManager_.GetActionOrder(units_));

    EndDrawing();
}

void Game::Run()
{
    InitWindow(1200, 1000, "Mini Tactics Board");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        HandleInput();
        Draw();
    }

    CloseWindow();
}
