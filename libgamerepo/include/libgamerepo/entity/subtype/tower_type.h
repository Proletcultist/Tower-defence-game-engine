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
#include "libgamerepo/entity/subtype/damage_type.h"
#include "libgamerepo/entity/subtype/texture.h"
#include "libgamerepo/entity/subtype/tower_type.h"
#include "libgamerepo/entity/type.h"

namespace libgamerepo {
namespace entity {
namespace subtype {

class TowerType : public Entity {
    friend class Entity;

  private:
    const std::optional<IncludeEntityRelationship<Texture>> texture;
    const std::optional<IncludeEntityRelationship<DamageType>> damageType;
    const double attackRange;
    const uint32_t cooldown;
    const uint32_t sellPrice;
    const std::vector<std::pair<uint32_t, IncludeEntityRelationship<TowerType>>>
        promotions;

    static std::expected<std::unique_ptr<TowerType>,
                         error::EntityDeserializationError>
    fromMetaAndPropertiesBson(EntityMetadata meta,
                              bsoncxx::document::view bson);
    bsoncxx::document::value getPropertiesAsBson() const override;
    std::set<AnyRelationship> getForwardRelationships() const override {
        std::set<AnyRelationship> ret;

        if (texture) {
            ret.emplace(texture->toAny());
        }

        if (damageType) {
            ret.emplace(damageType->toAny());
        }

        for (const auto &p : promotions) {
            ret.emplace(p.second.toAny());
        }

        return ret;
    }

  public:
    TowerType(
        uint32_t id, std::string name,
        std::optional<IncludeEntityRelationship<Texture>> texture,
        std::optional<IncludeEntityRelationship<DamageType>> damageType,
        double attackRange, uint32_t cooldown, uint32_t sellPrice,
        std::vector<std::pair<uint32_t, IncludeEntityRelationship<TowerType>>>
            promotions)
        : Entity(entity::EntityMetadata(id, EntityType::TowerType,
                                        std::move(name))),
          texture(texture), damageType(damageType), attackRange(attackRange),
          cooldown(cooldown), sellPrice(sellPrice),
          promotions(std::move(promotions)) {}
    TowerType(uint32_t id)
        : TowerType(id, "TowerType", std::nullopt, std::nullopt, 0, 0, 0, {}) {}

    std::optional<IncludeEntityRelationship<Texture>> getTexture() const {
        return texture;
    }
    std::optional<IncludeEntityRelationship<DamageType>> getDamageType() const {
        return damageType;
    }
    double getAttachRange() const { return attackRange; }
    uint32_t getCooldown() const { return cooldown; }
    uint32_t getSellPrice() const { return sellPrice; }
    const std::vector<
        std::pair<uint32_t, IncludeEntityRelationship<TowerType>>> &
    getPromotions() const {
        return promotions;
    }
};
} // namespace subtype
} // namespace entity
} // namespace libgamerepo
