#include "Skill.h"

#include <stdexcept>
#include <utility>

Skill::Skill(std::string name, int power, int mpCost, int range,
             double actionInterval, bool requiresCast)
    : name_(std::move(name)),
      power_(power),
      mpCost_(mpCost),
      range_(range),
      actionInterval_(actionInterval),
      requiresCast_(requiresCast)
{
    if (name_.empty())
        throw std::invalid_argument("skill name must not be empty");
    if (power_ <= 0)
        throw std::invalid_argument("skill power must be positive");
    if (mpCost_ < 0)
        throw std::invalid_argument("skill MP cost must not be negative");
    if (range_ < 1)
        throw std::invalid_argument("skill range must be at least 1");
    if (actionInterval_ <= 0.0)
        throw std::invalid_argument("skill action interval must be positive");
}

const std::string &Skill::Name() const { return name_; }
int Skill::Power() const { return power_; }
int Skill::MpCost() const { return mpCost_; }
int Skill::Range() const { return range_; }
double Skill::ActionInterval() const { return actionInterval_; }
bool Skill::RequiresCast() const { return requiresCast_; }
