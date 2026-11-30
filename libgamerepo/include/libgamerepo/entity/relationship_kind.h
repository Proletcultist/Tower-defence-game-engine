#pragma once

#include <cstdint>
#include <optional>

namespace libgamerepo {
namespace entity {
class EntityRelationshipKind {
  public:
    enum class Value : int32_t {
        include = 0,
        reference = 1,

        part_of = 2,  // Reverse of include
        backlink = 3, // Reverse of reference
    };

    EntityRelationshipKind(Value value) : value(value) {}

    operator Value() const { return value; }
    static std::optional<EntityRelationshipKind> fromUnderlying(int32_t und) {
        switch (und) {
        case static_cast<int32_t>(Value::include):
            return EntityRelationshipKind(Value::include);
        case static_cast<int32_t>(Value::reference):
            return EntityRelationshipKind(Value::reference);
        case static_cast<int32_t>(Value::part_of):
            return EntityRelationshipKind(Value::part_of);
        case static_cast<int32_t>(Value::backlink):
            return EntityRelationshipKind(Value::backlink);
        default:
            return {};
        }
    }
    int32_t toUnderlying() const { return static_cast<int32_t>(value); }

  private:
    const Value value;
};
} // namespace entity
} // namespace libgamerepo
