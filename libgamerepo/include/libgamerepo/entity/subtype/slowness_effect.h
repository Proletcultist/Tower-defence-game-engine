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
class SlownessEffect : public Effect {
    friend class Entity;
    friend class Effect;

  private:
    const double multiplier;
    const uint32_t slownessDuration; // msecs

    static std::expected<std::unique_ptr<SlownessEffect>,
                         error::EntityDeserializationError>
    fromMetaAndPropertiesBson(EntityMetadata meta,
                              bsoncxx::document::view bson);
    bsoncxx::document::value getPropertiesAsBson() const override;
    std::set<AnyRelationship> getForwardRelationships() const override {
        return {};
    }

  public:
    SlownessEffect(uint32_t id, std::string name, double range,
                   uint32_t duration, uint32_t rate, double multiplier,
                   uint32_t slownessDuration)
        : Effect(id, EffectType::slowness, std::move(name), range, duration,
                 rate),
          multiplier(multiplier), slownessDuration(slownessDuration) {}
    SlownessEffect(uint32_t id)
        : SlownessEffect(id, "SlownessEffect", 0, 0, 0, 0, 0) {}

    double getMultiplier() const { return multiplier; }
    uint32_t getSlownessDuration() const { return slownessDuration; }
};
} // namespace subtype
} // namespace entity
} // namespace libgamerepo
