#pragma once

#include <cstdint>
#include <vector>

#include "engine/enemy_wave_on_path.h"

namespace engine {
struct EnemyWave {
  std::vector<EnemyWaveOnPath> paths;
  uint32_t duration = 0;
  const EnemyWave *nextWave = nullptr;
};
} // namespace engine