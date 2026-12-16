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
#include "libgamerepo/entity/subtype/enemy_path.h"
#include "libgamerepo/entity/subtype/game_map_background.h"
#include "libgamerepo/entity/subtype/tower_spot.h"
#include "libgamerepo/entity/type.h"

namespace libgamerepo {
namespace entity {
namespace subtype {
class GameMap : public Entity {
    friend class Entity;

  private:
    const std::optional<IncludeEntityRelationship<GameMapBackground>>
        gameMapBackground;
    const std::vector<IncludeEntityRelationship<TowerSpot>> spots;
    const std::vector<IncludeEntityRelationship<EnemyPath>> paths;

    static std::expected<std::unique_ptr<GameMap>,
                         error::EntityDeserializationError>
    fromMetaAndPropertiesBson(EntityMetadata meta,
                              bsoncxx::document::view bson);
    bsoncxx::document::value getPropertiesAsBson() const override;
    std::set<AnyRelationship> getForwardRelationships() const override {
        std::set<AnyRelationship> ret;

        if (gameMapBackground) {
            ret.emplace(gameMapBackground->toAny());
        }

        for (const auto &a : spots) {
            ret.emplace(a.toAny());
        }
        for (const auto &w : paths) {
            ret.emplace(w.toAny());
        }

        return ret;
    }

  public:
    GameMap(uint32_t id, std::string name,
            std::optional<IncludeEntityRelationship<GameMapBackground>>
                gameMapBackground,
            std::vector<IncludeEntityRelationship<TowerSpot>> spots,
            std::vector<IncludeEntityRelationship<EnemyPath>> paths)
        : Entity(
              entity::EntityMetadata(id, EntityType::GameMap, std::move(name))),
          gameMapBackground(gameMapBackground), spots(std::move(spots)),
          paths(std::move(paths)) {}
    GameMap(uint32_t id) : GameMap(id, "GameMap", std::nullopt, {}, {}) {}

    std::optional<IncludeEntityRelationship<GameMapBackground>>
    getGameMapBackground() const {
        return gameMapBackground;
    }
    const std::vector<IncludeEntityRelationship<TowerSpot>> &getSpots() const {
        return spots;
    }
    const std::vector<IncludeEntityRelationship<EnemyPath>> &getPaths() const {
        return paths;
    }
};
} // namespace subtype
} // namespace entity
} // namespace libgamerepo
