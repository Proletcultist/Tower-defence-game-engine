#include <cstdint>
#include <expected>
#include <optional>

#include "bsoncxx/types.hpp"
#include "libgamerepo/entity/deserialization_error.h"
#include "libgamerepo/entity/type.h"

using namespace libgamerepo;

std::expected<entity::EntityType, entity::error::EntityDeserializationError>
entity::EntityType::fromBson(bsoncxx::types::b_int32 bson) {
    std::optional<EntityType> maybe_type = fromUnderlying(bson);
    if (maybe_type) {
        return *maybe_type;
    } else {
        return std::unexpected(error::WrongEntityTypeValue());
    }
}

bsoncxx::types::b_int32 entity::EntityType::toBson() const {
    return {toUnderlying()};
}
