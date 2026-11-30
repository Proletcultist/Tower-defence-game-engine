#include <bit>
#include <cstdint>
#include <string>

#include "bsoncxx/builder/basic/document.hpp"
#include "bsoncxx/document/value.hpp"
#include "bsoncxx/document/view.hpp"
#include "bsoncxx/types.hpp"
#include "libgamerepo/bson_utils.h"
#include "libgamerepo/entity/relationship.h"
#include "libgamerepo/entity/relationship_kind.h"

using namespace libgamerepo;

bsoncxx::document::value entity::EntityRelatioship::toBson() const {
    using bsoncxx::builder::basic::kvp;

    bsoncxx::types::b_int32 kind{
        static_cast<int32_t>(getKind().toUnderlying())};
    bsoncxx::types::b_string name{getName()};
    bsoncxx::types::b_int32 id{std::bit_cast<int32_t>(getId())};

    return bsoncxx::builder::basic::make_document(
        kvp("kind", kind), kvp("name", name), kvp("id", id));
}

std::expected<entity::EntityRelatioship,
              entity::error::EntityDeserializationError>
entity::EntityRelatioship::fromBson(bsoncxx::document::view bson) {
    auto expected_kind =
        bsonutils::getBsonFieldValue(bson, "kind")
            .and_then(bsonutils::getBsonValueAsI32)
            .transform(entity::EntityRelationshipKind::fromUnderlying)
            .and_then(
                [](std::optional<entity::EntityRelationshipKind> maybe_kind)
                    -> std::expected<
                        entity::EntityRelationshipKind,
                        entity::error::EntityDeserializationError> {
                    if (!maybe_kind) {
                        return std::unexpected(
                            entity::error::WrongEntityRelationKindValue());
                    } else {
                        return *maybe_kind;
                    }
                })
            .transform_error(bsonutils::addFieldNameContext("kind"));
    if (!expected_kind) {
        return std::unexpected(std::move(expected_kind).error());
    }
    entity::EntityRelationshipKind kind = *expected_kind;

    auto expected_name =
        bsonutils::getBsonFieldValue(bson, "name")
            .and_then(bsonutils::getBsonValueAsString)
            .transform_error(bsonutils::addFieldNameContext("name"));
    if (!expected_name) {
        return std::unexpected(std::move(expected_name).error());
    }
    std::string name = *expected_name;

    auto expected_id =
        bsonutils::getBsonFieldValue(bson, "id")
            .and_then(bsonutils::getBsonValueAsI32)
            .transform([](int32_t val) { return std::bit_cast<uint32_t>(val); })
            .transform_error(bsonutils::addFieldNameContext("id"));
    if (!expected_id) {
        return std::unexpected(std::move(expected_id).error());
    }
    uint32_t id = *expected_id;

    return entity::EntityRelatioship(kind, std::move(name), id);
}
