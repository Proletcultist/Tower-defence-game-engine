#pragma once

#include "libgamerepo/entity/type.h"
#include <cstdint>
#include <optional>

namespace libgamerepo {
namespace entity {
namespace subtype {
class EffectType {
  public:
    enum Value : int32_t {
        poisoning = 0,
        damage = 1,
        slowness = 2,
    };

    EffectType(Value value) : value(value) {}

    operator Value() const { return value; }
    EntityType asEntityType() const {
        switch (value) {
        case EffectType::poisoning:
            return EntityType::PoisoningEffect;
        case EffectType::damage:
            return EntityType::DamageEffect;
        case EffectType::slowness:
            return EntityType::SlownessEffect;
        }
    }

  private:
    const Value value;
};
} // namespace subtype
} // namespace entity
} // namespace libgamerepo
