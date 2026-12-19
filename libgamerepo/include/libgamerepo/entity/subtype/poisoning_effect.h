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
class PoisoningEffect : public Effect {
    friend class Entity;
    friend class Effect;

  private:
    const uint32_t damage;
    const uint32_t poisoningDuration; // msecs
    const uint32_t poisoningRate;     // msecs between damage

    static std::expected<std::unique_ptr<PoisoningEffect>,
                         error::EntityDeserializationError>
    fromMetaAndPropertiesBson(EntityMetadata meta,
                              bsoncxx::document::view bson);
    bsoncxx::document::value getPropertiesAsBson() const override;
    std::set<AnyRelationship> getForwardRelationships() const override {
        return {};
    }

  public:
    PoisoningEffect(uint32_t id, std::string name, double range,
                    uint32_t duration, uint32_t rate, uint32_t damage,
                    uint32_t poisoningDuration, uint32_t poisoningRate)
        : Effect(id, EffectType::poisoning, std::move(name), range, duration,
                 rate),
          damage(damage), poisoningDuration(poisoningDuration),
          poisoningRate(poisoningRate) {}
    PoisoningEffect(uint32_t id)
        : PoisoningEffect(id, "PoisoningEffect", 0, 0, 0, 0, 0, 0) {}

    uint32_t getDamage() const { return damage; }
    uint32_t getPoisoningDuration() const { return poisoningDuration; }
    uint32_t getPoisoningRate() const { return poisoningRate; }
};
} // namespace subtype
} // namespace entity
} // namespace libgamerepo
