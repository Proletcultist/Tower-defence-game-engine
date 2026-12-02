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
    };

    EntityRelationshipKind(Value value) : value(value) {}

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

    auto operator<=>(const EntityRelationshipKind &) const = default;

  private:
    const Value value;
};
} // namespace entity
} // namespace libgamerepo
