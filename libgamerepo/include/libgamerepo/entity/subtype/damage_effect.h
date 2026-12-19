#pragma once

#include <cstdint>
#include <expected>
#include <memory>
#include <set>
#include <string>

#include "bsoncxx/document/value.hpp"
#include "bsoncxx/document/view.hpp"
#include "libgamerepo/entity/deserialization_error.h"
#include "libgamerepo/entity/entity.h"
#include "libgamerepo/entity/relationship.h"
#include "libgamerepo/entity/subtype/effect.h"
#include "libgamerepo/entity/subtype/effect_type.h"
#include "libgamerepo/entity/type.h"

namespace libgamerepo {
namespace entity {
namespace subtype {
class DamageEffect : public Effect {
    friend class Entity;
    friend class Effect;

  private:
    const uint32_t damage;

    static std::expected<std::unique_ptr<DamageEffect>,
                         error::EntityDeserializationError>
    fromMetaAndPropertiesBson(EntityMetadata meta,
                              bsoncxx::document::view bson);
    bsoncxx::document::value getPropertiesAsBson() const override;
    std::set<AnyRelationship> getForwardRelationships() const override {
        return {};
    }

  public:
    DamageEffect(uint32_t id, std::string name, double range, uint32_t duration,
                 uint32_t rate, uint32_t damage)
        : Effect(id, EffectType::damage, std::move(name), range, duration,
                 rate),
          damage(damage) {}
    DamageEffect(uint32_t id) : DamageEffect(id, "DamageEffect", 0, 0, 0, 0) {}

    uint32_t getDamage() const { return damage; }
};
} // namespace subtype
} // namespace entity
} // namespace libgamerepo
