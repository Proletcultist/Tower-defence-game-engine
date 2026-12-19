#include <cstdint>
#include <expected>
#include <optional>

#include "bsoncxx/types.hpp"
#include "libgamerepo/entity/deserialization_error.h"
#include "libgamerepo/entity/relationship_kind.h"

using namespace libgamerepo;

std::expected<entity::EntityRelationshipKind,
              entity::error::EntityDeserializationError>
entity::EntityRelationshipKind::fromBson(bsoncxx::types::b_int32 bson) {
    std::optional<EntityRelationshipKind> maybe_type = fromUnderlying(bson);
    if (maybe_type) {
        return *maybe_type;
    } else {
        return std::unexpected(error::WrongEntityRelationKindValue());
    }
}

bsoncxx::types::b_int32 entity::EntityRelationshipKind::toBson() const {
    return {toUnderlying()};
}
