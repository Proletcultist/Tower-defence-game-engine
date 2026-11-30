#include <bit>
#include <cstdint>
#include <string>

#include "libgamerepo/entity/relationship.h"
#include "libgamerepo/entity/relationship_kind.h"
#include "libgamerepo/bson_utils.h"
#include "bsoncxx/builder/basic/document.hpp"
#include "bsoncxx/types.hpp"
#include "bsoncxx/document/value.hpp"
#include "bsoncxx/document/view.hpp"

bsoncxx::document::value EntityRelatioship::toBson() const {
    using bsoncxx::builder::basic::kvp;

    bsoncxx::types::b_int32 kind{
        static_cast<int32_t>(getKind().toUnderlying())};
    bsoncxx::types::b_string name{getName()};
    bsoncxx::types::b_int32 id{std::bit_cast<int32_t>(getId())};

    return bsoncxx::builder::basic::make_document(
        kvp("kind", kind), kvp("name", name), kvp("id", id));
}

std::expected<EntityRelatioship, EntityDeserializationError>
EntityRelatioship::fromBson(bsoncxx::document::view bson) {
    auto expected_kind =
        getBsonFieldValue(bson, "kind")
            .and_then(getBsonValueAsI32)
            .transform(EntityRelationshipKind::fromUnderlying)
            .and_then([](std::optional<EntityRelationshipKind> maybe_kind)
                          -> std::expected<EntityRelationshipKind,
                                           EntityDeserializationError> {
                if (!maybe_kind) {
                    return std::unexpected(WrongEntityRelationKindValue());
                } else {
                    return *maybe_kind;
                }
            })
            .transform_error(addFieldNameContext("kind"));
    if (!expected_kind) {
        return std::unexpected(std::move(expected_kind).error());
    }
    EntityRelationshipKind kind = *expected_kind;

    auto expected_name = getBsonFieldValue(bson, "name")
                             .and_then(getBsonValueAsString)
                             .transform_error(addFieldNameContext("name"));
    if (!expected_name) {
        return std::unexpected(std::move(expected_name).error());
    }
    std::string name = *expected_name;

    auto expected_id =
        getBsonFieldValue(bson, "id")
            .and_then(getBsonValueAsI32)
            .transform([](int32_t val) { return std::bit_cast<uint32_t>(val); })
            .transform_error(addFieldNameContext("id"));
    if (!expected_id) {
        return std::unexpected(std::move(expected_id).error());
    }
    uint32_t id = *expected_id;

    return EntityRelatioship(kind, std::move(name), id);
}
