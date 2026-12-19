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
#include "libgamerepo/entity/subtype/ability_type.h"
#include "libgamerepo/entity/type.h"

namespace libgamerepo {
namespace entity {
namespace subtype {
class Ability : public Entity {
    friend class Entity;

  private:
    static std::expected<std::unique_ptr<Ability>,
                         error::EntityDeserializationError>
    fromMetaAndPropertiesBson(EntityMetadata meta,
                              bsoncxx::document::view bson);
    virtual bsoncxx::document::value getPropertiesAsBson() const override = 0;
    virtual std::set<AnyRelationship>
    getForwardRelationships() const override = 0;

  protected:
    Ability(uint32_t id, AbilityType type, std::string name)
        : Entity(EntityMetadata(id, type.asEntityType(), std::move(name))) {}
};
} // namespace subtype
} // namespace entity
} // namespace libgamerepo
