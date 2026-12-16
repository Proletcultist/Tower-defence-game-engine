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
#include "libgamerepo/entity/metadata.h"
#include "libgamerepo/entity/relationship.h"
#include "libgamerepo/entity/subtype/effect_type.h"
#include "libgamerepo/entity/type.h"

namespace libgamerepo {
namespace entity {
namespace subtype {
class Effect : public Entity {
    friend class Entity;

  private:
    const double range;
    const uint32_t duration;
    const uint32_t rate;

    static std::expected<std::unique_ptr<Effect>,
                         error::EntityDeserializationError>
    fromMetaAndPropertiesBson(EntityMetadata meta,
                              bsoncxx::document::view bson);
    virtual bsoncxx::document::value getPropertiesAsBson() const override = 0;
    virtual std::set<AnyRelationship>
    getForwardRelationships() const override = 0;

  protected:
    Effect(uint32_t id, EffectType type, std::string name, double range,
           uint32_t duration, uint32_t rate)
        : Entity(EntityMetadata(id, type.asEntityType(), std::move(name))),
          range(range), duration(duration), rate(rate) {}

  public:
    double getRange() const { return range; }
    uint32_t getDuration() const { return duration; }
    uint32_t getRate() const { return rate; }
};
} // namespace subtype
} // namespace entity
} // namespace libgamerepo
