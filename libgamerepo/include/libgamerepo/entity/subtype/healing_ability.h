#pragma once

#include <cstdint>
#include <expected>
#include <memory>
#include <set>
#include <string>
#include <optional>

#include "bsoncxx/document/value.hpp"
#include "bsoncxx/document/view.hpp"
#include "libgamerepo/entity/deserialization_error.h"
#include "libgamerepo/entity/entity.h"
#include "libgamerepo/entity/relationship.h"
#include "libgamerepo/entity/type.h"
#include "libgamerepo/entity/subtype/ability.h"

namespace libgamerepo {
namespace entity {
namespace subtype {
class HealingAbility : public Ability {
    friend class Entity;
    friend class Ability;

  private:
    const uint32_t HP;

    static std::expected<std::unique_ptr<HealingAbility>, error::EntityDeserializationError>
    fromMetaAndPropertiesBson(EntityMetadata meta,
                              bsoncxx::document::view bson);
    bsoncxx::document::value getPropertiesAsBson() const override;
    std::set<AnyRelationship> getForwardRelationships() const override {
        return {};
    }

  public:
    HealingAbility(uint32_t id, std::string name,
                    uint32_t HP)
        : Ability(id, AbilityType::healing, std::move(name)),
        HP(HP) {}
    HealingAbility(uint32_t id) : HealingAbility(id, "HealingAbility", 0) {}

    uint32_t getHP() const { return HP; }
};
} // namespace subtype
} // namespace entity
} // namespace libgamerepo
