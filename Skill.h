#pragma once

#include <string>

// 一个技能的静态定义；剩余冷却、咏唱进度等运行时状态以后交给规则层保存。
class Skill
{
public:
    Skill(std::string name, int power, int mpCost, int range,
          double actionInterval, bool requiresCast);

    const std::string &Name() const;
    int Power() const;
    int MpCost() const;
    int Range() const;
    double ActionInterval() const;
    bool RequiresCast() const;

private:
    std::string name_;          // 技能名称
    int power_;                 // 技能基础威力
    int mpCost_;                // 释放时消耗的 MP
    int range_;                 // 射程（按曼哈顿距离计算）
    double actionInterval_;     // 技能行动间隔；实际等待 = actionInterval / SPD
    bool requiresCast_;         // true 表示需要咏唱，false 表示立即结算
};
