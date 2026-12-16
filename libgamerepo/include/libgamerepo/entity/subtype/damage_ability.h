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
#include "libgamerepo/entity/subtype/damage_type.h"
#include "libgamerepo/entity/type.h"

namespace libgamerepo {
namespace entity {
namespace subtype {
class DamageAbility : public Ability {
    friend class Entity;
    friend class Ability;

  private:
    const std::optional<IncludeEntityRelationship<DamageType>> damageType;

    static std::expected<std::unique_ptr<DamageAbility>,
                         error::EntityDeserializationError>
    fromMetaAndPropertiesBson(EntityMetadata meta,
                              bsoncxx::document::view bson);
    bsoncxx::document::value getPropertiesAsBson() const override;
    std::set<AnyRelationship> getForwardRelationships() const override {
        std::set<AnyRelationship> ret;

        if (damageType) {
            ret.emplace(damageType->toAny());
        }

        return ret;
    }

  public:
    DamageAbility(
        uint32_t id, std::string name,
        std::optional<IncludeEntityRelationship<DamageType>> damageType)
        : Ability(id, AbilityType::damage, std::move(name)),
          damageType(damageType) {}
    DamageAbility(uint32_t id)
        : DamageAbility(id, "DamageAbility", std::nullopt) {}

    std::optional<IncludeEntityRelationship<DamageType>> getDamageType() const {
        return damageType;
    }
};
} // namespace subtype
} // namespace entity
} // namespace libgamerepo
