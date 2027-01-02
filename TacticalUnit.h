#pragma once

#include <string>
#include <vector>

#include "Skill.h"
#include "Faction.h"

// 单个战场单位：保存自己的数值、位置和技能列表。
// 它不知道地图、其他角色或行动顺序；这些规则以后由战场系统负责。
class TacticalUnit
{
public:
    // 构造函数：
    //  x、y 必须给出；其余数值暂时都有默认值，方便先做显示原型。
    TacticalUnit(int x, int y, std::string name = "Unit", double speed = 10.0,
                 Faction factionId = Faction::Enemy,
                 int maxHp = 100, int maxMp = 40,
                 int attack = 60, int defense = 5,
                 int moveRange = 4,
                 std::vector<Skill> skills = {});

    // Getter：
    int GetId() const;
    const std::string &GetName() const;
    Faction GetFactionId() const;
    int GetX() const;
    int GetY() const;
    int GetHp() const;
    int GetMaxHp() const;
    int GetMp() const;
    int GetMaxMp() const;
    int GetAttack() const;
    int GetDefense() const;
    double GetSpeed() const;
    int GetMoveRange() const;
    bool IsDead() const;
    const std::vector<Skill> &GetSkills() const;

    // 功能函数：
    void SetPosition(int x, int y); // 改x_，y_值，不检查
    int TakeDamage(int damage);     // 扣 HP，返回实际扣除量，最低为 0
    bool SpendMana(int cost);       // MP 足够才扣除，返回是否成功
    bool HasMovedThisTurn() const;
    void SetMovedThisTurn(bool moved);

private:
    static int nextId_;
    int id_;
    int x_; // 逻辑格子坐标
    int y_;
    std::string name_;
    double speed_; // 速度 SPD
    Faction factionId_;
    int hp_; // 当前 HP / 最大 HP
    int maxHp_;
    int mp_; // 当前 MP / 最大 MP
    int maxMp_;
    int attack_;  // 攻击力 ATK
    int defense_; // 防御力 DEF
    int moveRange_;             // 每回合可走的最多格数 MOV
    std::vector<Skill> skills_; // 该角色可使用的技能定义
    bool hasMovedThisTurn_ = false;
};

// 用角色列表和id找角色，返回指针
TacticalUnit *FindUnitById(std::vector<TacticalUnit> &units, int id);
const TacticalUnit *FindUnitById(const std::vector<TacticalUnit> &units, int id);

inline bool AreEnemies(const TacticalUnit &a, const TacticalUnit &b)
{
    return a.GetFactionId() != b.GetFactionId();
}