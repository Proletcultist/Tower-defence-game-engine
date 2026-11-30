#include <bit>
#include <cstdint>
#include <expected>
#include <string>

#include "bsoncxx/builder/basic/document.hpp"
#include "bsoncxx/document/value.hpp"
#include "bsoncxx/document/view.hpp"
#include "bsoncxx/types.hpp"
#include "libgamerepo/bson_utils.h"
#include "libgamerepo/entity/deserialization_error.h"
#include "libgamerepo/entity/metadata.h"
#include "libgamerepo/entity/type.h"

using namespace libgamerepo;

bsoncxx::document::value entity::EntityMetadata::toBson() const {
    using bsoncxx::builder::basic::kvp;

    bsoncxx::types::b_int32 id{std::bit_cast<int32_t>(getId())};
    bsoncxx::types::b_int32 type{
        static_cast<int32_t>(getType().toUnderlying())};
    bsoncxx::types::b_string name{getName()};

    return bsoncxx::builder::basic::make_document(
        kvp("id", id), kvp("type", type), kvp("name", name));
}

std::expected<entity::EntityMetadata, entity::error::EntityDeserializationError>
entity::EntityMetadata::fromBson(bsoncxx::document::view bson) {
    auto expected_id =
        bsonutils::getBsonFieldValue(bson, "id")
            .and_then(bsonutils::getBsonValueAsI32)
            .transform([](int32_t val) { return std::bit_cast<uint32_t>(val); })
            .transform_error(bsonutils::addFieldNameContext("id"));
    if (!expected_id) {
        return std::unexpected(std::move(expected_id).error());
    }
    uint32_t id = *expected_id;

    auto expected_type =
        bsonutils::getBsonFieldValue(bson, "type")
            .and_then(bsonutils::getBsonValueAsI32)
            .transform(entity::EntityType::fromUnderlying)
            .and_then([](std::optional<entity::EntityType> maybe_type)
                          -> std::expected<
                              entity::EntityType,
                              entity::error::EntityDeserializationError> {
                if (!maybe_type) {
                    return std::unexpected(
                        entity::error::WrongEntityTypeValue());
                } else {
                    return *maybe_type;
                }
            })
            .transform_error(bsonutils::addFieldNameContext("type"));
    if (!expected_type) {
        return std::unexpected(std::move(expected_type).error());
    }
    entity::EntityType type = *expected_type;

    auto expected_name =
        bsonutils::getBsonFieldValue(bson, "name")
            .and_then(bsonutils::getBsonValueAsString)
            .transform_error(bsonutils::addFieldNameContext("name"));
    if (!expected_name) {
        return std::unexpected(std::move(expected_name).error());
    }
    std::string name = *expected_name;

    return entity::EntityMetadata(id, type, std::move(name));
}
