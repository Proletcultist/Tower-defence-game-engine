#pragma once

#include <cstdint>
#include <expected>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <utility>

#include "bsoncxx/document/value.hpp"
#include "bsoncxx/document/view.hpp"
#include "libgamerepo/entity/deserialization_error.h"
#include "libgamerepo/entity/entity.h"
#include "libgamerepo/entity/relationship.h"
#include "libgamerepo/entity/subtype/texture.h"
#include "libgamerepo/entity/subtype/tower_type.h"
#include "libgamerepo/entity/type.h"

namespace libgamerepo {
namespace entity {
namespace subtype {
class TowerSpot : public Entity {
    friend class Entity;

  private:
    const double x;
    const double y;
    const std::optional<IncludeEntityRelationship<Texture>> texture;
    const std::vector<std::pair<uint32_t, IncludeEntityRelationship<TowerType>>>
        buildableTowers;

    static std::expected<std::unique_ptr<TowerSpot>,
                         error::EntityDeserializationError>
    fromMetaAndPropertiesBson(EntityMetadata meta,
                              bsoncxx::document::view bson);
    bsoncxx::document::value getPropertiesAsBson() const override;
    std::set<AnyRelationship> getForwardRelationships() const override {
        std::set<AnyRelationship> ret;

        if (texture) {
            ret.emplace(texture->toAny());
        }

        for (const auto &bt : buildableTowers) {
            ret.emplace(bt.second.toAny());
        }

        return ret;
    }

  public:
    TowerSpot(
        uint32_t id, std::string name, double x, double y,
        std::optional<IncludeEntityRelationship<Texture>> texture,
        std::vector<std::pair<uint32_t, IncludeEntityRelationship<TowerType>>>
            buildableTowers)
        : Entity(entity::EntityMetadata(id, EntityType::TowerSpot,
                                        std::move(name))),
          x(x), y(y), texture(texture),
          buildableTowers(std::move(buildableTowers)) {}
    TowerSpot(uint32_t id)
        : TowerSpot(id, "TowerSpot", 0, 0, std::nullopt, {}) {}

    double getX() const { return x; }
    double getY() const { return y; }
    std::optional<IncludeEntityRelationship<Texture>> getTexture() const {
        return texture;
    }
    const std::vector<
        std::pair<uint32_t, IncludeEntityRelationship<TowerType>>> &
    getBuildableTowers() const {
        return buildableTowers;
    }
};
} // namespace subtype
} // namespace entity
} // namespace libgamerepo
