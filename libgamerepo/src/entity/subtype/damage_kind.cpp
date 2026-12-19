#include <cstdint>
#include <expected>
#include <optional>

#include "bsoncxx/types.hpp"
#include "libgamerepo/entity/deserialization_error.h"
#include "libgamerepo/entity/subtype/damage_kind.h"

using namespace libgamerepo;

std::expected<entity::subtype::DamageKind,
              entity::error::EntityDeserializationError>
entity::subtype::DamageKind::fromBson(bsoncxx::types::b_int32 bson) {
    std::optional<DamageKind> maybe_kind = fromUnderlying(bson);
    if (maybe_kind) {
        return *maybe_kind;
    } else {
        return std::unexpected(error::WrongDamageKindValue());
    }
}

bsoncxx::types::b_int32 entity::subtype::DamageKind::toBson() const {
    return {toUnderlying()};
}
