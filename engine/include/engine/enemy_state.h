#pragma once

#include <vector>

#include "engine/effect.h"

namespace engine {
class EnemyState {
  public:
    double x = 0.0;
    double y = 0.0;
    int waypointIndex = 0;

    std::vector<EffectInstance> activeEffects;

    double getCurrentHP() const noexcept;
    void setCurrentHP(double hp) noexcept;

  private:
    double currentHP_ = 0.0;
};
} // namespace engine