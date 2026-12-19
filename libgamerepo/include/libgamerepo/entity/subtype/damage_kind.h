#pragma once

#include "bsoncxx/types.hpp"
#include "libgamerepo/entity/deserialization_error_fwd.h"
#include <cstdint>
#include <optional>

namespace libgamerepo {
namespace entity {
namespace subtype {
class DamageKind {
  public:
    enum Value : int32_t {
        projectile = 0,
        instantReach = 1,
        homingProjectile = 2,
    };

    DamageKind(Value value) : value(value) {}

    static std::expected<DamageKind, error::EntityDeserializationError>
    fromBson(bsoncxx::types::b_int32 bson);
    bsoncxx::types::b_int32 toBson() const;

    operator Value() const { return value; }

  private:
    static std::optional<DamageKind> fromUnderlying(int32_t und) {
        switch (und) {
        case static_cast<int32_t>(Value::projectile):
            return DamageKind(Value::projectile);
        case static_cast<int32_t>(Value::instantReach):
            return DamageKind(Value::instantReach);
        case static_cast<int32_t>(Value::homingProjectile):
            return DamageKind(Value::homingProjectile);
        default:
            return std::nullopt;
        }
    }
    int32_t toUnderlying() const { return static_cast<int32_t>(value); }

    Value value;
};
} // namespace subtype
} // namespace entity
} // namespace libgamerepo
