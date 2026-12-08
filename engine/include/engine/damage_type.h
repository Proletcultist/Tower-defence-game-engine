#pragma once

#include <vector>

#include "engine/effect.h"

namespace engine {
struct Texture;

enum class DamageKind { Projectile, InstantReach, HomingProjectile };

struct DamageType {
  const Texture *texture = nullptr;
  std::vector<const Effect *> effects;
  DamageKind kind = DamageKind::Projectile;
};
}
