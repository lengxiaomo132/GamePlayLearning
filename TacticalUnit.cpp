#include "TacticalUnit.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

int TacticalUnit::nextId_ = 1;

TacticalUnit::TacticalUnit(int x, int y, std::string name, double speed,
                           Faction factionId,
                           int maxHp, int maxMp,
                           int attack, int defense,
                           int moveRange,
                           std::vector<Skill> skills)
    : id_(nextId_++), // 第一个创建单位id为1
      x_(x), y_(y), name_(std::move(name)), speed_(speed),
      factionId_(factionId),
      hp_(maxHp), maxHp_(maxHp), mp_(maxMp), maxMp_(maxMp),
      attack_(attack), defense_(defense),
      moveRange_(moveRange),
      skills_(std::move(skills))
{
    if (name_.empty())
        throw std::invalid_argument("unit name must not be empty");
    if (maxHp_ <= 0)
        throw std::invalid_argument("max HP must be positive");
    if (maxMp_ < 0)
        throw std::invalid_argument("max MP must not be negative");
    if (attack_ < 0)
        throw std::invalid_argument("attack must not be negative");
    if (defense_ < 0)
        throw std::invalid_argument("defense must not be negative");
    if (speed_ <= 0.0)
        throw std::invalid_argument("speed must be positive");
    if (moveRange_ < 0)
        throw std::invalid_argument("move range must not be negative");
}

int TacticalUnit::GetId() const { return id_; }
const std::string &TacticalUnit::GetName() const { return name_; }
Faction TacticalUnit::GetFactionId() const { return factionId_; }
int TacticalUnit::GetX() const { return x_; }
int TacticalUnit::GetY() const { return y_; }
int TacticalUnit::GetHp() const { return hp_; }
int TacticalUnit::GetMaxHp() const { return maxHp_; }
int TacticalUnit::GetMp() const { return mp_; }
int TacticalUnit::GetMaxMp() const { return maxMp_; }
int TacticalUnit::GetAttack() const { return attack_; }
int TacticalUnit::GetDefense() const { return defense_; }
double TacticalUnit::GetSpeed() const { return speed_; }
int TacticalUnit::GetMoveRange() const { return moveRange_; }
bool TacticalUnit::IsDead() const { return hp_ == 0; }
const std::vector<Skill> &TacticalUnit::GetSkills() const { return skills_; }

void TacticalUnit::SetPosition(int x, int y)
{
    x_ = x;
    y_ = y;
}

int TacticalUnit::TakeDamage(int damage)
{
    if (damage <= 0 || IsDead())
        return 0;
    int actual = std::min(damage, hp_);
    hp_ -= actual;
    return actual;
}

bool TacticalUnit::SpendMana(int cost)
{
    if (cost < 0 || mp_ < cost)
        return false;
    mp_ -= cost;
    return true;
}

bool TacticalUnit::HasMovedThisTurn() const
{
    return hasMovedThisTurn_;
}

void TacticalUnit::SetMovedThisTurn(bool moved)
{
    hasMovedThisTurn_ = moved;
}

TacticalUnit *FindUnitById(std::vector<TacticalUnit> &units, int id)
{
    for (TacticalUnit &unit : units)
        if (unit.GetId() == id)
            return &unit;
    return nullptr;
}

const TacticalUnit *FindUnitById(const std::vector<TacticalUnit> &units, int id)
{
    for (const TacticalUnit &unit : units)
        if (unit.GetId() == id)
            return &unit;
    return nullptr;
}