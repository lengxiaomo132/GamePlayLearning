#include "Game.h"
#include "CombatController.h"

#include "raylib.h"



Game::Game()
    : map_(8, 8),
      turnManager_(100.0),
      renderer_(map_, 300, 50, 100)
{
    SetupUnits();                          // 创建单位
    turnManager_.StartTurnManager(units_); // 创建回合时间表
}

Game::ActionMenuLayout Game::GetActionMenuLayout(const TacticalUnit &unit) const
{
    Rectangle tile = renderer_.GetUnitTileRect(unit);

    const float width = 240.0f;
    const float height = 64.0f;
    const float gap = 12.0f;
    const float totalHeight = height * 3.0f + gap * 2.0f;

    float x = tile.x + tile.width + 8.0f;
    if (x + width > static_cast<float>(GetScreenWidth()) - 8.0f)
        x = tile.x - width - 8.0f;

    float y = tile.y + (tile.height - totalHeight) / 2.0f;
    if (y < 8.0f)
        y = 8.0f;
    if (y + totalHeight > static_cast<float>(GetScreenHeight()) - 8.0f)
        y = static_cast<float>(GetScreenHeight()) - 8.0f - totalHeight;

    return {
        Rectangle{x, y, width, height},
        Rectangle{x, y + height + gap, width, height},
        Rectangle{x, y + (height + gap) * 2.0f, width, height}};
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

    // 空格：结束当前回合
    if (IsKeyPressed(KEY_SPACE))
    {
        EndCurrentTurn();
        return;
    }

    Vector2 pointerPosition{};
    bool clicked = false;

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        pointerPosition = GetMousePosition();
        clicked = true;
    }
#if defined(PLATFORM_WEB)
    else
    {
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

    if (!clicked)
        return;

    GridPos cell = renderer_.GetGridPosAt(pointerPosition);

    if (actionMode_ == ActionMode::Command)
    {
        const TacticalUnit *current = FindUnitById(units_, currentUnitId);
        if (current == nullptr)
            return;

        ActionMenuLayout menu = GetActionMenuLayout(*current);

        if (CheckCollisionPointRec(pointerPosition, menu.attack))
        {
            EnterAttackMode();
            return;
        }

        if (CheckCollisionPointRec(pointerPosition, menu.move))
        {
            EnterMoveMode();
            return;
        }

        if (CheckCollisionPointRec(pointerPosition, menu.endTurn))
        {
            EndCurrentTurn();
            return;
        }

        return; // 命令模式下点棋盘其它位置：暂时不处理
    }

    if (actionMode_ == ActionMode::Move)
    {
        if (moveController_.HandleMoveClick(cell, units_, currentUnitId))
            actionMode_ = ActionMode::Command;

        return;
    }

    if (actionMode_ == ActionMode::Attack)
    {
        TacticalUnit *attacker = FindUnitById(units_, currentUnitId);
        if (attacker == nullptr)
            return;

        // 点击角色自己：取消攻击模式
        if (cell.x == attacker->GetX() && cell.y == attacker->GetY())
        {
            CancelActionMode();
            return;
        }

        // 点击红色区域里的敌人：自动移动并攻击；成功后结束回合
        if (combatController_.TryBasicAttackAtCell(*attacker, cell, map_, units_))
            EndCurrentTurn();
    }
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

    if (actionMode_ == ActionMode::Move)
    {
        renderer_.DrawMovementRange(moveController_.GetReachableCells());
    }
    else if (actionMode_ == ActionMode::Attack && current != nullptr)
    {
        renderer_.DrawAttackRange(
            combatController_.ComputeBasicAttackRange(*current, map_, units_));
    }

    renderer_.DrawActiveUnit(units_, currentUnitId);
    renderer_.DrawUnits(units_);
    renderer_.DrawTurnOrder(units_, turnManager_.GetActionOrder(units_));

    // 命令模式才显示操作按钮；移动/攻击模式隐藏按钮，避免盖住格子。
    if (actionMode_ == ActionMode::Command && current != nullptr)
    {
        ActionMenuLayout menu = GetActionMenuLayout(*current);
        renderer_.DrawButton(menu.attack, "Attack", 40, true);
        renderer_.DrawButton(menu.move, "Move", 40, !current->HasMovedThisTurn());
        renderer_.DrawButton(menu.endTurn, "End Turn", 40, true);
    }

    EndDrawing();
}

void Game::EnterMoveMode()
{
    int currentUnitId = turnManager_.GetCurrentUnitId();
    const TacticalUnit *current = FindUnitById(units_, currentUnitId);

    if (current == nullptr || current->IsDead() || current->HasMovedThisTurn())
        return;

    actionMode_ = ActionMode::Move;
    moveController_.BeginMove(units_, map_, currentUnitId);
}

void Game::EnterAttackMode()
{
    int currentUnitId = turnManager_.GetCurrentUnitId();
    const TacticalUnit *current = FindUnitById(units_, currentUnitId);

    if (current == nullptr || current->IsDead())
        return;

    actionMode_ = ActionMode::Attack;
    moveController_.ClearMovement();
}

void Game::CancelActionMode()
{
    actionMode_ = ActionMode::Command;
    moveController_.ClearMovement();
}

void Game::EndCurrentTurn()
{
    actionMode_ = ActionMode::Command;
    moveController_.ClearMovement();
    turnManager_.EndTurn(units_);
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
