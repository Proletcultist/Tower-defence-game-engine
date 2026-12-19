#pragma once

#include <bit>
#include <concepts>
#include <cstdint>
#include <expected>
#include <string>

#include "bsoncxx/document/value.hpp"
#include "bsoncxx/document/view.hpp"
#include "bsoncxx/types.hpp"
#include "libgamerepo/entity/deserialization_error.h"
#include "libgamerepo/entity/relationship_kind.h"

namespace libgamerepo {
namespace entity {
class Entity;

class AnyRelationship {
  private:
    const EntityRelationshipKind kind;
    const uint32_t id;

  public:
    AnyRelationship(EntityRelationshipKind kind, uint32_t id)
        : kind(kind), id(id) {}
    AnyRelationship(const AnyRelationship &other)
        : kind(other.kind), id(other.id) {}
    AnyRelationship(AnyRelationship &&other) : kind(other.kind), id(other.id) {}

    static std::expected<AnyRelationship, error::EntityDeserializationError>
    fromBson(bsoncxx::document::view bson);
    bsoncxx::document::value toBson() const;

    entity::EntityRelationshipKind getKind() const { return kind; }
    uint32_t getId() const { return id; }

    auto operator<=>(const AnyRelationship &) const = default;
};

template <class T> class IncludeEntityRelationship {
    static_assert(std::derived_from<T, Entity>, "T must derive from Entity");

  private:
    const uint32_t id;

  public:
    IncludeEntityRelationship(uint32_t id) : id(id) {}
    IncludeEntityRelationship(const IncludeEntityRelationship &other)
        : id(other.getId()) {}
    IncludeEntityRelationship(IncludeEntityRelationship &&other)
        : id(other.getId()) {}

    AnyRelationship toAny() const {
        return AnyRelationship(EntityRelationshipKind::include, id);
    }
    uint32_t getId() const { return id; }

    static std::expected<IncludeEntityRelationship,
                         error::EntityDeserializationError>
    fromBson(bsoncxx::types::b_int32 bson) {
        return IncludeEntityRelationship(bson);
    }
    bsoncxx::types::b_int32 toBson() const {
        return {std::bit_cast<int32_t>(id)};
    }

    auto operator<=>(const IncludeEntityRelationship &) const = default;
};

template <class T> class ReferenceEntityRelationship {
    static_assert(std::derived_from<T, Entity>, "T must derive from Entity");

  private:
    const uint32_t id;

  public:
    ReferenceEntityRelationship(uint32_t id) : id(id) {}
    ReferenceEntityRelationship(const ReferenceEntityRelationship &other)
        : id(other.getId()) {}
    ReferenceEntityRelationship(ReferenceEntityRelationship &&other)
        : id(other.getId()) {}

    AnyRelationship toAny() const {
        return AnyRelationship(EntityRelationshipKind::reference, id);
    }
    uint32_t getId() const { return id; }

    static std::expected<ReferenceEntityRelationship,
                         error::EntityDeserializationError>
    fromBson(bsoncxx::types::b_int32 bson) {
        return ReferenceEntityRelationship(bson);
    }
    bsoncxx::types::b_int32 toBson() const {
        return {std::bit_cast<int32_t>(id)};
    }

    auto operator<=>(const ReferenceEntityRelationship &) const = default;
};

} // namespace entity
} // namespace libgamerepo
