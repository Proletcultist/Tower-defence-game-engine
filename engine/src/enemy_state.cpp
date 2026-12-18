#include "engine/enemy_state.h"

namespace engine {
double EnemyState::getCurrentHP() const noexcept { return currentHP_; }
void EnemyState::setCurrentHP(double hp) noexcept { currentHP_ = hp; }
} // namespace engine