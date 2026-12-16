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
#include "libgamerepo/entity/subtype/enemy_type.h"
#include "libgamerepo/entity/type.h"

namespace libgamerepo {
namespace entity {
namespace subtype {
class EnemyWaveOnPath : public Entity {
    friend class Entity;

  private:
    const std::optional<ReferenceEntityRelationship<EnemyPath>> path;
    const std::vector<IncludeEntityRelationship<EnemyType>> enemyTypes;
    const uint32_t spawnRate;

    static std::expected<std::unique_ptr<EnemyWaveOnPath>,
                         error::EntityDeserializationError>
    fromMetaAndPropertiesBson(EntityMetadata meta,
                              bsoncxx::document::view bson);
    bsoncxx::document::value getPropertiesAsBson() const override;
    std::set<AnyRelationship> getForwardRelationships() const override {
        std::set<AnyRelationship> ret;

        if (path) {
            ret.emplace(path->toAny());
        }

        for (const auto &et : enemyTypes) {
            ret.emplace(et.toAny());
        }

        return ret;
    }

  public:
    EnemyWaveOnPath(
        uint32_t id, std::string name,
        std::optional<ReferenceEntityRelationship<EnemyPath>> path,
        std::vector<IncludeEntityRelationship<EnemyType>> enemyTypes,
        uint32_t spawnRate)
        : Entity(entity::EntityMetadata(id, EntityType::EnemyWaveOnPath,
                                        std::move(name))),
          path(path), enemyTypes(std::move(enemyTypes)), spawnRate(spawnRate) {}
    EnemyWaveOnPath(uint32_t id)
        : EnemyWaveOnPath(id, "EnemyWaveOnPath", std::nullopt, {}, 0) {}

    std::optional<ReferenceEntityRelationship<EnemyPath>> getPath() const {
        return path;
    }
    const std::vector<IncludeEntityRelationship<EnemyType>> &
    getEnemyTypes() const {
        return enemyTypes;
    }
    uint32_t getSpawnRate() const { return spawnRate; }
};
} // namespace subtype
} // namespace entity
} // namespace libgamerepo
