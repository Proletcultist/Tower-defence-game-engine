#pragma once

#include <cstdint>
#include <expected>
#include <string>

#include "bsoncxx/document/value.hpp"
#include "bsoncxx/document/view.hpp"
#include "libgamerepo/entity/deserialization_error.h"
#include "libgamerepo/entity/relationship_kind.h"

namespace libgamerepo {
namespace entity {
class EntityRelatioship {
  private:
    const EntityRelationshipKind kind;
    const uint32_t id;

  public:
    EntityRelatioship(EntityRelationshipKind kind, uint32_t id)
        : kind(kind), id(id) {}
    EntityRelatioship(const EntityRelatioship &other)
        : kind(other.kind), id(other.id) {}
    EntityRelatioship(EntityRelatioship &&other)
        : kind(other.kind), id(other.id) {}

    static std::expected<EntityRelatioship, error::EntityDeserializationError>
    fromBson(bsoncxx::document::view bson);
    bsoncxx::document::value toBson() const;

    entity::EntityRelationshipKind getKind() const { return kind; }
    uint32_t getId() const { return id; }

    auto operator<=>(const EntityRelatioship &) const = default;
};
} // namespace entity
} // namespace libgamerepo
