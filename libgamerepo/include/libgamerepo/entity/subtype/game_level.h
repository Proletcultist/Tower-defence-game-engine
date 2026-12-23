#pragma once

#include <cstdint>
#include <expected>
#include <memory>
#include <optional>
#include <set>
#include <string>

#include "bsoncxx/document/value.hpp"
#include "bsoncxx/document/view.hpp"
#include "libgamerepo/entity/deserialization_error.h"
#include "libgamerepo/entity/entity.h"
#include "libgamerepo/entity/relationship.h"
#include "libgamerepo/entity/subtype/ability.h"
#include "libgamerepo/entity/subtype/enemy_wave.h"
#include "libgamerepo/entity/subtype/game_map.h"
#include "libgamerepo/entity/type.h"

namespace libgamerepo {
namespace entity {
namespace subtype {
class GameLevel : public Entity {
    friend class Entity;

  private:
    const uint32_t initialPlayerMoney;
    const uint32_t initialPlayerHPs;
    const std::optional<IncludeEntityRelationship<GameMap>> gameMap;
    const std::vector<IncludeEntityRelationship<Ability>> abilities;
    const std::vector<IncludeEntityRelationship<EnemyWave>> waves;

    static std::expected<std::unique_ptr<GameLevel>,
                         error::EntityDeserializationError>
    fromMetaAndPropertiesBson(EntityMetadata meta,
                              bsoncxx::document::view bson);
    bsoncxx::document::value getPropertiesAsBson() const override;
    std::set<AnyRelationship> getForwardRelationships() const override {
        std::set<AnyRelationship> ret;

        if (gameMap) {
            ret.emplace(gameMap->toAny());
        }

        for (const auto &a : abilities) {
            ret.emplace(a.toAny());
        }
        for (const auto &w : waves) {
            ret.emplace(w.toAny());
        }

        return ret;
    }

  public:
    GameLevel(uint32_t id, std::string name, uint32_t initialPlayerMoney, uint32_t initialPlayerHPs,
              std::optional<IncludeEntityRelationship<GameMap>> gameMap,
              std::vector<IncludeEntityRelationship<Ability>> abilities,
              std::vector<IncludeEntityRelationship<EnemyWave>> waves)
        : Entity(entity::EntityMetadata(id, EntityType::GameLevel,
                                        std::move(name))),
          initialPlayerMoney(initialPlayerMoney),
          initialPlayerHPs(initialPlayerHPs), gameMap(gameMap),
          abilities(std::move(abilities)), waves(std::move(waves)) {}
    GameLevel(uint32_t id)
        : GameLevel(id, "GameLevel", 0, 100, std::nullopt, {}, {}) {}

    uint32_t getInitialPlayerMoney() const { return initialPlayerMoney; }
    uint32_t getInitialPlayerHPs() const { return initialPlayerHPs; }
    std::optional<IncludeEntityRelationship<GameMap>> getGameMap() const {
        return gameMap;
    }
    const std::vector<IncludeEntityRelationship<Ability>> &
    getAbilities() const {
        return abilities;
    }
    const std::vector<IncludeEntityRelationship<EnemyWave>> &
    getEnemyWaves() const {
        return waves;
    }
};
} // namespace subtype
} // namespace entity
} // namespace libgamerepo
