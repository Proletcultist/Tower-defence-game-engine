#pragma once

#include <cstdint>
#include <vector>

#include "engine/enemy_path.h"
#include "engine/enemy_type.h"

namespace engine {
struct EnemyWaveOnPath {
  const EnemyPath *path = nullptr;
  std::vector<const EnemyType *> enemyTypes;
  uint32_t spawnRate = 0;
};
} // namespace engine