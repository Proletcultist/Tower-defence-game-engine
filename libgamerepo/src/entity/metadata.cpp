#include <bit>
#include <cstdint>
#include <expected>
#include <string>

#include "libgamerepo/entity/metadata.h"
#include "libgamerepo/entity/type.h"
#include "libgamerepo/entity/deserialization_error.h"
#include "libgamerepo/bson_utils.h"
#include "bsoncxx/types.hpp"
#include "bsoncxx/document/value.hpp"
#include "bsoncxx/document/view.hpp"
#include "bsoncxx/builder/basic/document.hpp"

bsoncxx::document::value EntityMetadata::toBson() const {
    using bsoncxx::builder::basic::kvp;

    bsoncxx::types::b_int32 id{std::bit_cast<int32_t>(getId())};
    bsoncxx::types::b_int32 type{
        static_cast<int32_t>(getType().toUnderlying())};
    bsoncxx::types::b_string name{getName()};

    return bsoncxx::builder::basic::make_document(
        kvp("id", id), kvp("type", type), kvp("name", name));
}

std::expected<EntityMetadata, EntityDeserializationError>
EntityMetadata::fromBson(bsoncxx::document::view bson) {
    auto expected_id =
        getBsonFieldValue(bson, "id")
            .and_then(getBsonValueAsI32)
            .transform([](int32_t val) { return std::bit_cast<uint32_t>(val); })
            .transform_error(addFieldNameContext("id"));
    if (!expected_id) {
        return std::unexpected(std::move(expected_id).error());
    }
    uint32_t id = *expected_id;

    auto expected_type =
        getBsonFieldValue(bson, "type")
            .and_then(getBsonValueAsI32)
            .transform(EntityType::fromUnderlying)
            .and_then(
                [](std::optional<EntityType> maybe_type)
                    -> std::expected<EntityType, EntityDeserializationError> {
                    if (!maybe_type) {
                        return std::unexpected(WrongEntityTypeValue());
                    } else {
                        return *maybe_type;
                    }
                })
            .transform_error(addFieldNameContext("type"));
    if (!expected_type) {
        return std::unexpected(std::move(expected_type).error());
    }
    EntityType type = *expected_type;

    auto expected_name = getBsonFieldValue(bson, "name")
                             .and_then(getBsonValueAsString)
                             .transform_error(addFieldNameContext("name"));
    if (!expected_name) {
        return std::unexpected(std::move(expected_name).error());
    }
    std::string name = *expected_name;

    return EntityMetadata(id, type, std::move(name));
}
