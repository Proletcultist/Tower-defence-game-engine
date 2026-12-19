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
#include "libgamerepo/entity/subtype/enemy_wave_on_path.h"
#include "libgamerepo/entity/type.h"

namespace libgamerepo {
namespace entity {
namespace subtype {
class EnemyWave : public Entity {
    friend class Entity;

  private:
    const std::vector<IncludeEntityRelationship<EnemyWaveOnPath>> paths;
    const uint32_t duration;

    static std::expected<std::unique_ptr<EnemyWave>,
                         error::EntityDeserializationError>
    fromMetaAndPropertiesBson(EntityMetadata meta,
                              bsoncxx::document::view bson);
    bsoncxx::document::value getPropertiesAsBson() const override;
    std::set<AnyRelationship> getForwardRelationships() const override {
        std::set<AnyRelationship> ret;

        for (const auto &p : paths) {
            ret.emplace(p.toAny());
        }

        return ret;
    }

  public:
    EnemyWave(uint32_t id, std::string name,
              std::vector<IncludeEntityRelationship<EnemyWaveOnPath>> paths,
              uint32_t duration)
        : Entity(entity::EntityMetadata(id, EntityType::EnemyWave,
                                        std::move(name))),
          paths(std::move(paths)), duration(duration) {}
    EnemyWave(uint32_t id) : EnemyWave(id, "EnemyWave", {}, 0) {}

    const std::vector<IncludeEntityRelationship<EnemyWaveOnPath>> &
    getPaths() const {
        return paths;
    }
    uint32_t getDuration() const { return duration; }
};
} // namespace subtype
} // namespace entity
} // namespace libgamerepo
