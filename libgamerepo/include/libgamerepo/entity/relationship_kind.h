#pragma once

#include "bsoncxx/types.hpp"
#include "libgamerepo/entity/deserialization_error_fwd.h"
#include <cstdint>
#include <optional>

namespace libgamerepo {
namespace entity {
class EntityRelationshipKind {
  public:
    enum Value : int32_t {
        include = 0,
        reference = 1,
    };

    EntityRelationshipKind(Value value) : value(value) {}

    static std::expected<EntityRelationshipKind,
                         error::EntityDeserializationError>
    fromBson(bsoncxx::types::b_int32 bson);
    bsoncxx::types::b_int32 toBson() const;

    auto operator<=>(const EntityRelationshipKind &) const = default;

  private:
    operator Value() const { return value; }
    static std::optional<EntityRelationshipKind> fromUnderlying(int32_t und) {
        switch (und) {
        case static_cast<int32_t>(Value::include):
            return EntityRelationshipKind(Value::include);
        case static_cast<int32_t>(Value::reference):
            return EntityRelationshipKind(Value::reference);
        default:
            return {};
        }
    }
    int32_t toUnderlying() const { return static_cast<int32_t>(value); }

    const Value value;
};
} // namespace entity
} // namespace libgamerepo
