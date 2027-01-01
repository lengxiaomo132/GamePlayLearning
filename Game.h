#pragma once

#include <vector>

#include "BoardRenderer.h"
#include "GridMap.h"
#include "PlayerController.h"
#include "TacticalUnit.h"
#include "TurnManager.h"

// 战斗总协调者：创建各模块，控制输入和绘制的顺序。
class Game
{
public:
    Game();//创建模块控制器
    void Run();// 运行游戏，创建窗口进入帧循环

    Game(const Game &) = delete;
    Game &operator=(const Game &) = delete;

private:
    void SetupUnits();
    void HandleInput();
    void Draw();// 绘制放在Game，因为要调用其他模块数据

    // map_ 必须在 renderer_ 之前：renderer_ 保存了 map_ 的引用。
    GridMap map_;
    std::vector<TacticalUnit> units_;
    TurnManager turnManager_;
    PlayerController controller_;
    BoardRenderer renderer_;

    bool touchWasDown_ = false; // 上一帧是否有手指按住，防止一次长按触发多次
};
