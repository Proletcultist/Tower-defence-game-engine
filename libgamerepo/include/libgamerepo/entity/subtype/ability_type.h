#pragma once

#include "libgamerepo/entity/type.h"
#include <cstdint>
#include <optional>

namespace libgamerepo {
namespace entity {
namespace subtype {
class AbilityType {
  public:
    enum Value : int32_t {
        healing = 0,
        damage = 1,
    };

    AbilityType(Value value) : value(value) {}

    operator Value() const { return value; }
    EntityType asEntityType() const {
        switch (value) {
        case AbilityType::healing:
            return EntityType::HealingAbility;
        case AbilityType::damage:
            return EntityType::DamageAbility;
        }
    }

  private:
    const Value value;
};
} // namespace subtype
} // namespace entity
} // namespace libgamerepo
