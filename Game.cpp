#include "Game.h"

#include "raylib.h"

Game::Game()
    : map_(8, 8),
      turnManager_(100.0),
      renderer_(map_, 300, 50, 100)
{
    SetupUnits();                          // 创建单位
    turnManager_.StartTurnManager(units_); // 创建回合时间表
}

void Game::SetupUnits()
{
    units_.reserve(5);

    // x、y、名字、速度；其余属性继续使用默认值
    units_.emplace_back(1, 1, "Kage", 8, Faction::Player);
    units_.emplace_back(5, 1, "Qage", 9);
    units_.emplace_back(4, 1, "Eage", 10);
    units_.emplace_back(3, 1, "Aage", 11);
    units_.emplace_back(7, 1, "Mage", 30, Faction::Player);
}

void Game::HandleInput()
{
    int currentUnitId = turnManager_.GetCurrentUnitId();

    Vector2 pointerPosition{};
    bool clicked = false;

    // 检测点击
    //  电脑：鼠标左键
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        pointerPosition = GetMousePosition();
        clicked = true;
    }
#if defined(PLATFORM_WEB)
    // 触屏：点按手势
    else
    {
        // 触屏：只有“从没有手指到出现手指”的那一刻算一次点击
        bool touchDown = (GetTouchPointCount() > 0) &&
                         !IsMouseButtonDown(MOUSE_BUTTON_LEFT);

        if (touchDown && !touchWasDown_)
        {
            pointerPosition = GetTouchPosition(0);
            clicked = true;
        }

        touchWasDown_ = touchDown;
    }
#endif

    // 没点就没反应
    if (!clicked)
        return;

    GridPos cell = renderer_.GetGridPosAt(pointerPosition);
    controller_.HandleClick(cell, units_, map_, currentUnitId);

    const TacticalUnit *current = FindUnitById(units_, currentUnitId);
    if (current != nullptr && current->HasMovedThisTurn())
        turnManager_.EndTurn(units_);
}

void Game::Draw()
{
    BeginDrawing();
    ClearBackground(WHITE);

    int currentUnitId = turnManager_.GetCurrentUnitId();
    const TacticalUnit *current = FindUnitById(units_, currentUnitId);

    // 绘制当前行动单位信息
    if (current != nullptr)
    {
        DrawText(TextFormat("Current: %s   Time: %.2f",
                            current->GetName().c_str(),
                            turnManager_.GetCurrentTime()),
                 300, 15, 24, DARKGREEN);
    }

    // 绘制一系列图像界面
    renderer_.DrawBoard();
    renderer_.DrawMovementRange(controller_.GetReachableCells());
    renderer_.DrawActiveUnit(units_, currentUnitId);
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
