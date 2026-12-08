#pragma once

#include <cstdint>
#include <utility>
#include <vector>

#include "engine/damage_type.h"

namespace engine {
struct Texture;
struct TowerType;

using TowerOption = std::pair<uint32_t, const TowerType *>;

struct TowerType {
  const Texture *texture = nullptr;
  const DamageType *damageType = nullptr;
  double attackRange = 0.0;
  int cooldown = 0;
  uint32_t sellPrice = 0;
  std::vector<TowerOption> promotions;

  uint32_t getSellPrice() const noexcept { return sellPrice; }
  const std::vector<TowerOption> &getPromotions() const noexcept {
    return promotions;
  }
};
}
