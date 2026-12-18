#pragma once

#include <cstdint>
#include <map>

namespace engine {
struct Texture;
struct Effect;

struct EnemyType {
  const Texture *texture = nullptr;
  double speed = 0.0;
  uint32_t HPs = 0;
  uint32_t reward = 0;
  std::map<const Effect *, double> effectMultipliers;
};
} // namespace engine