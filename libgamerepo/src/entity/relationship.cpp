#include <bit>
#include <cstdint>
#include <string>

#include "bsoncxx/builder/basic/document.hpp"
#include "bsoncxx/document/value.hpp"
#include "bsoncxx/document/view.hpp"
#include "bsoncxx/types.hpp"
#include "libgamerepo/entity/entity.h"
#include "libgamerepo/bson_utils.h"
#include "libgamerepo/entity/relationship.h"
#include "libgamerepo/entity/relationship_kind.h"

using namespace libgamerepo;

bsoncxx::document::value entity::AnyRelationship::toBson() const {
    using bsoncxx::builder::basic::kvp;

    bsoncxx::types::b_int32 kind = getKind().toBson();
    bsoncxx::types::b_int32 id{std::bit_cast<int32_t>(getId())};

    return bsoncxx::builder::basic::make_document(kvp("kind", kind),
                                                  kvp("id", id));
}

std::expected<entity::AnyRelationship,
              entity::error::EntityDeserializationError>
entity::AnyRelationship::fromBson(bsoncxx::document::view bson) {
    auto expected_kind =
        bsonutils::getBsonFieldValue(bson, "kind")
            .and_then(bsonutils::getBsonValueAsBsonI32)
            .and_then(EntityRelationshipKind::fromBson)
            .transform_error(bsonutils::addFieldNameContext("kind"));
    if (!expected_kind) {
        return std::unexpected(std::move(expected_kind).error());
    }
    EntityRelationshipKind kind = *expected_kind;

    auto expected_id =
        bsonutils::getBsonFieldValue(bson, "id")
            .and_then(bsonutils::getBsonValueAsBsonI32)
            .transform([](int32_t val) { return std::bit_cast<uint32_t>(val); })
            .transform_error(bsonutils::addFieldNameContext("id"));
    if (!expected_id) {
        return std::unexpected(std::move(expected_id).error());
    }
    uint32_t id = *expected_id;

    return AnyRelationship(kind, id);
}
