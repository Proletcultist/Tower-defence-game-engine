#pragma once

#include <cstdint>
#include <optional>

namespace libgamerepo {
namespace entity {
class EntityType {
  public:
    enum Value : int32_t {
        PoisoningEffect = 0,
    };

    EntityType(Value value) : value(value) {}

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

  private:
    const Value value;
};
} // namespace entity
} // namespace libgamerepo
