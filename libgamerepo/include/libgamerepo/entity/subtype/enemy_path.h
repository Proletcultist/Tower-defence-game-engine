#pragma once

#include <cstdint>
#include <expected>
#include <memory>
#include <set>
#include <string>
#include <utility>

#include "bsoncxx/document/value.hpp"
#include "bsoncxx/document/view.hpp"
#include "libgamerepo/entity/deserialization_error.h"
#include "libgamerepo/entity/entity.h"
#include "libgamerepo/entity/relationship.h"
#include "libgamerepo/entity/type.h"

namespace libgamerepo {
namespace entity {
namespace subtype {
class EnemyPath : public Entity {
    friend class Entity;

  private:
    const std::vector<std::pair<double, double>> waypoints;

    static std::expected<std::unique_ptr<EnemyPath>,
                         error::EntityDeserializationError>
    fromMetaAndPropertiesBson(EntityMetadata meta,
                              bsoncxx::document::view bson);
    bsoncxx::document::value getPropertiesAsBson() const override;
    std::set<AnyRelationship> getForwardRelationships() const override {
        return {};
    }

  public:
    EnemyPath(uint32_t id, std::string name,
              std::vector<std::pair<double, double>> waypoints)
        : Entity(entity::EntityMetadata(id, EntityType::EnemyPath,
                                        std::move(name))),
          waypoints(waypoints) {}
    EnemyPath(uint32_t id) : EnemyPath(id, "EnemyPath", {}) {}

    const std::vector<std::pair<double, double>> &getWaypoints() const {
        return waypoints;
    }
};
} // namespace subtype
} // namespace entity
} // namespace libgamerepo
