#pragma once

#include <cstdint>

namespace engine {
struct Effect {
  double range = 0.0;
  uint32_t duration = 0;
  double rate = 0.0;

  virtual ~Effect() = 0;
};

inline Effect::~Effect() = default;

struct Damage : Effect {
  uint32_t damage = 0;
};
}
