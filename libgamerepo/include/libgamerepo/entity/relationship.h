#pragma once

#include <string>
#include <cstdint>
#include <expected>

#include "libgamerepo/entity/relationship_kind.h"
#include "libgamerepo/entity/deserialization_error.h"
#include "bsoncxx/document/value.hpp"
#include "bsoncxx/document/view.hpp"

class EntityRelatioship {
  private:
    const EntityRelationshipKind kind;
    const std::string name;
    const uint32_t id;

  public:
    EntityRelatioship(EntityRelationshipKind kind, std::string name,
                      uint32_t id)
        : kind(kind), name(std::move(name)), id(id) {}
    EntityRelatioship(const EntityRelatioship &other)
        : kind(other.kind), name(other.name), id(other.id) {}
    EntityRelatioship(EntityRelatioship &&other)
        : kind(other.kind), name(std::move(other.name)), id(other.id) {}

    static std::expected<EntityRelatioship, EntityDeserializationError>
    fromBson(bsoncxx::document::view bson);
    bsoncxx::document::value toBson() const;

    EntityRelationshipKind getKind() const { return kind; }
    const std::string &getName() const { return name; }
    uint32_t getId() const { return id; }
};
