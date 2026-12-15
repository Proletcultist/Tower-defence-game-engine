#include <expected>
#include <cstdint>
#include <optional>

#include "libgamerepo/entity/type.h"
#include "libgamerepo/entity/deserialization_error.h"
#include "bsoncxx/types.hpp"

using namespace libgamerepo;

std::expected<entity::EntityType, entity::error::EntityDeserializationError>
entity::EntityType::fromBson(bsoncxx::types::b_int32 bson) {
    std::optional<EntityType> maybe_type = fromUnderlying(bson);
    if (maybe_type) {
        return *maybe_type;
    }
    else {
        return std::unexpected(error::WrongEntityTypeValue());
    }
}

bsoncxx::types::b_int32 
entity::EntityType::toBson() const {
    return {toUnderlying()};
}
