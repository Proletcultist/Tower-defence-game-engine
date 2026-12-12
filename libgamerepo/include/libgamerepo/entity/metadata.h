#pragma once

#include <cstdint>
#include <expected>
#include <string>

#include "bsoncxx/document/value.hpp"
#include "bsoncxx/document/view.hpp"
#include "libgamerepo/entity/deserialization_error.h"
#include "libgamerepo/entity/type.h"

namespace libgamerepo {
namespace entity {
class EntityMetadata {
  private:
    const uint32_t id;
    const EntityType type;
    const std::string name;

  public:
    EntityMetadata(uint32_t id, EntityType type, std::string name)
        : id(id), type(type), name(std::move(name)) {}
    EntityMetadata(const EntityMetadata &other)
        : id(other.id), type(other.type), name(other.name) {}
    EntityMetadata(EntityMetadata &&other)
        : id(other.id), type(other.type), name(std::move(other.name)) {}

    static std::expected<EntityMetadata, error::EntityDeserializationError>
    fromBson(bsoncxx::document::view bson);
    bsoncxx::document::value toBson() const;

    uint32_t getId() const { return id; }
    EntityType getType() const { return type; }
    const std::string &getName() const { return name; }
};
} // namespace entity
} // namespace libgamerepo
