#pragma once

#include <cstdint>

#include "engine/enemy_path.h"
#include "engine/enemy_state.h"
#include "engine/enemy_type.h"

namespace engine {
class Enemy {
public:
  static Enemy createEnemy(const EnemyType &enemyType, const EnemyPath &path);
  const EnemyType &getType() const noexcept;

  uint32_t id = 0;
  double maxHP = 0.0;
  double speed = 0.0;
  double damage = 1.0;
  int pathIndex = -1;
  EnemyState state;

private:
  Enemy() = default;
  const EnemyType *type_ = nullptr;
};
} // namespace engine