#pragma once

#include <cstdint>
#include <expected>
#include <memory>
#include <string>
#include <vector>

#include "bsoncxx/document/value.hpp"
#include "bsoncxx/document/view.hpp"
#include "libgamerepo/entity/deserialization_error.h"
#include "libgamerepo/entity/entity.h"
#include "libgamerepo/entity/relationship.h"
#include "libgamerepo/entity/type.h"

namespace libgamerepo {

namespace repository {
class GameRepository;
}

namespace entity {
namespace subtype {
class PoisoningEffect : public Entity {
    friend class repository::GameRepository;

  private:
    const uint32_t damage;
    const uint32_t duration; // msecs
    const uint32_t rate;     // msecs between damage

    static std::expected<PoisoningEffect, error::EntityDeserializationError>
    fromBson(bsoncxx::document::view bson);
    bsoncxx::document::value toBson() const override;

  public:
    PoisoningEffect(uint32_t id, std::string name,
                    std::vector<EntityRelatioship> relationships,
                    uint32_t damage, uint32_t duration, uint32_t rate)
        : Entity(entity::EntityMetadata(id, EntityType::PoisoningEffect,
                                        std::move(name)),
                 std::move(relationships)),
          damage(damage), duration(duration), rate(rate) {}
    PoisoningEffect(uint32_t id)
        : Entity(EntityMetadata(id, EntityType::PoisoningEffect,
                                "PoisoningEffect"),
                 std::vector<EntityRelatioship>()),
          damage(0), duration(0), rate(0) {}

    uint32_t getDamage() const { return damage; }
    uint32_t getDuration() const { return duration; }
    uint32_t getRate() const { return rate; }
};
} // namespace subtype
} // namespace entity
} // namespace libgamerepo
