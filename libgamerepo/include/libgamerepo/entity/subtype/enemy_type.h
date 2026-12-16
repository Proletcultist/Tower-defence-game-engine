#pragma once

#include <cstdint>
#include <expected>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>

#include "bsoncxx/document/value.hpp"
#include "bsoncxx/document/view.hpp"
#include "libgamerepo/entity/deserialization_error.h"
#include "libgamerepo/entity/entity.h"
#include "libgamerepo/entity/relationship.h"
#include "libgamerepo/entity/subtype/effect.h"
#include "libgamerepo/entity/subtype/texture.h"
#include "libgamerepo/entity/type.h"

namespace libgamerepo {
namespace entity {
namespace subtype {
class EnemyType : public Entity {
    friend class Entity;

  private:
    const std::optional<IncludeEntityRelationship<Texture>> texture;
    const double speed;
    const uint32_t HP;
    const uint32_t reward;
    const std::map<IncludeEntityRelationship<Effect>, double> effectMultipliers;

    static std::expected<std::unique_ptr<EnemyType>,
                         error::EntityDeserializationError>
    fromMetaAndPropertiesBson(EntityMetadata meta,
                              bsoncxx::document::view bson);
    bsoncxx::document::value getPropertiesAsBson() const override;
    std::set<AnyRelationship> getForwardRelationships() const override {
        std::set<AnyRelationship> ret;

        if (texture) {
            ret.emplace(texture->toAny());
        }

        for (const auto &a : effectMultipliers) {
            ret.emplace(a.first.toAny());
        }

        return ret;
    }

  public:
    EnemyType(
        uint32_t id, std::string name,
        std::optional<IncludeEntityRelationship<Texture>> texture, double speed,
        uint32_t HP, uint32_t reward,
        std::map<IncludeEntityRelationship<Effect>, double> effectMultipliers)
        : Entity(entity::EntityMetadata(id, EntityType::EnemyType,
                                        std::move(name))),
          texture(texture), speed(speed), HP(HP), reward(reward),
          effectMultipliers(std::move(effectMultipliers)) {}
    EnemyType(uint32_t id)
        : EnemyType(id, "EnemyType", std::nullopt, 0, 0, 0, {}) {}

    std::optional<IncludeEntityRelationship<Texture>> getTexture() const {
        return texture;
    }
    double getSpeed() const { return speed; }
    uint32_t getHP() const { return HP; }
    uint32_t getReward() const { return reward; }
    const std::map<IncludeEntityRelationship<Effect>, double> &
    getEffectMultipliers() const {
        return effectMultipliers;
    }
};
} // namespace subtype
} // namespace entity
} // namespace libgamerepo
