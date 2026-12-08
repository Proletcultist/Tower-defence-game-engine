#pragma once

#include <cstdint>
#include <optional>
#include "libgamerepo/entity/deserialization_error_fwd.h"
#include "bsoncxx/types.hpp"

namespace libgamerepo {
namespace entity {

class EntityType {
  public:
    enum Value : int32_t {
        PoisoningEffect = 0,
        GameLevel = 1,
    };

    EntityType(Value value) : value(value) {}

    static std::expected<EntityType, error::EntityDeserializationError>
    fromBson(bsoncxx::types::b_int32 bson);
    bsoncxx::types::b_int32 toBson() const;

  private:

    operator Value() const { return value; }
    static std::optional<EntityType> fromUnderlying(int32_t und) {
        switch (und) {
        case static_cast<int32_t>(Value::PoisoningEffect):
            return EntityType(Value::PoisoningEffect);
        default:
            return {};
        }
    }
    int32_t toUnderlying() const { return static_cast<int32_t>(value); }

    const Value value;
};
} // namespace entity
} // namespace libgamerepo
