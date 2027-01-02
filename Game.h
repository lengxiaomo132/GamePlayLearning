#pragma once

#include <vector>

#include "BoardRenderer.h"
#include "GridMap.h"
#include "MoveController.h"
#include "TacticalUnit.h"
#include "TurnManager.h"
#include "CombatController.h"

// 战斗总协调者：创建各模块，控制输入和绘制的顺序。
class Game
{
public:
    Game();
    void Run();

    Game(const Game &) = delete;
    Game &operator=(const Game &) = delete;

private:
    enum class ActionMode
    {
        Command, // 回合开始/移动完成后：显示 Attack / Move / End Turn 菜单
        Move,    // 已选择移动：显示绿色格
        Attack   // 已选择攻击：显示红色范围，点击敌人后自动移动并攻击
    };

    struct ActionMenuLayout
    {
        Rectangle attack;
        Rectangle move;
        Rectangle endTurn;
    };

    // 根据当前行动者的格子，算出三个按钮的屏幕矩形。
    ActionMenuLayout GetActionMenuLayout(const TacticalUnit &unit) const;

    void SetupUnits();
    void HandleInput();
    void Draw();

    void EnterMoveMode();
    void EnterAttackMode();
    void CancelActionMode();
    void EndCurrentTurn();

    // map_ 必须在 renderer_ 之前：renderer_ 保存了 map_ 的引用。
    GridMap map_;
    std::vector<TacticalUnit> units_;
    TurnManager turnManager_;
    BoardRenderer renderer_;
    MoveController moveController_;
    CombatController combatController_;

    ActionMode actionMode_ = ActionMode::Command;
    bool touchWasDown_ = false;
};