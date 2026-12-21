#pragma once

#include "bsoncxx/types.hpp"
#include "libgamerepo/entity/deserialization_error_fwd.h"
#include <cstdint>
#include <optional>
#include <expected>

namespace libgamerepo {
namespace entity {

class EntityType {
  public:
    enum Value : int32_t {
        PoisoningEffect = 0,
        GameLevel = 1,
        DamageAbility = 2,
        DamageEffect = 3,
        DamageType = 4,
        EnemyPath = 5,
        EnemyType = 6,
        EnemyWave = 7,
        EnemyWaveOnPath = 8,
        GameMap = 9,
        GameMapBackground = 10,
        HealingAbility = 11,
        SlownessEffect = 12,
        Texture = 13,
        TowerSpot = 14,
        TowerType = 15,
    };

    EntityType(Value value) : value(value) {}

    static std::expected<EntityType, error::EntityDeserializationError>
    fromBson(bsoncxx::types::b_int32 bson);
    bsoncxx::types::b_int32 toBson() const;

    operator Value() const { return value; }
    static std::optional<EntityType> fromUnderlying(int32_t und) {
        switch (und) {
        case static_cast<int32_t>(Value::PoisoningEffect):
            return EntityType(Value::PoisoningEffect);
        case static_cast<int32_t>(Value::GameLevel):
            return EntityType(Value::GameLevel);
        case static_cast<int32_t>(Value::DamageAbility):
            return EntityType(Value::DamageAbility);
        case static_cast<int32_t>(Value::DamageEffect):
            return EntityType(Value::DamageEffect);
        case static_cast<int32_t>(Value::DamageType):
            return EntityType(Value::DamageType);
        case static_cast<int32_t>(Value::EnemyPath):
            return EntityType(Value::EnemyPath);
        case static_cast<int32_t>(Value::EnemyType):
            return EntityType(Value::EnemyType);
        case static_cast<int32_t>(Value::EnemyWave):
            return EntityType(Value::EnemyWave);
        case static_cast<int32_t>(Value::EnemyWaveOnPath):
            return EntityType(Value::EnemyWaveOnPath);
        case static_cast<int32_t>(Value::GameMap):
            return EntityType(Value::GameMap);
        case static_cast<int32_t>(Value::GameMapBackground):
            return EntityType(Value::GameMapBackground);
        case static_cast<int32_t>(Value::HealingAbility):
            return EntityType(Value::HealingAbility);
        case static_cast<int32_t>(Value::SlownessEffect):
            return EntityType(Value::SlownessEffect);
        case static_cast<int32_t>(Value::Texture):
            return EntityType(Value::Texture);
        case static_cast<int32_t>(Value::TowerSpot):
            return EntityType(Value::TowerSpot);
        case static_cast<int32_t>(Value::TowerType):
            return EntityType(Value::TowerType);
        default:
            return {};
        }
    }

  private:
    int32_t toUnderlying() const { return static_cast<int32_t>(value); }

    const Value value;
};
} // namespace entity
} // namespace libgamerepo
