#include <expected>
#include <memory>
#include <vector>

#include "bsoncxx/document/view.hpp"
#include "libgamerepo/bson_utils.h"
#include "libgamerepo/entity/deserialization_error.h"
#include "libgamerepo/entity/index_entry.h"
#include "libgamerepo/entity/metadata.h"
#include "libgamerepo/entity/relationship.h"

using namespace libgamerepo;

std::expected<entity::EntityIndexEntry,
              entity::error::EntityDeserializationError>
entity::EntityIndexEntry::fromBson(bsoncxx::document::view bson) {
    auto expected_metadata =
        bsonutils::getBsonFieldValue(bson, "metadata")
            .and_then(bsonutils::getBsonValueAsBsonDocument)
            .and_then(EntityMetadata::fromBson)
            .transform_error(bsonutils::addFieldNameContext("metadata"));
    if (!expected_metadata) {
        return std::unexpected(std::move(expected_metadata).error());
    }
    EntityMetadata metadata = std::move(*expected_metadata);

    auto expected_f_relationships =
        bsonutils::getBsonFieldValue(bson, "forward_relationships")
            .and_then(bsonutils::getBsonValueAsBsonArray)
            .and_then(bsonutils::foldBsonArrayToSet<EntityRelatioship>(
                [](bsoncxx::types::bson_value::view val) {
                    return bsonutils::getBsonValueAsBsonDocument(val).and_then(
                        EntityRelatioship::fromBson);
                }))
            .transform_error(
                bsonutils::addFieldNameContext("forward_relationships"));
    if (!expected_f_relationships) {
        return std::unexpected(std::move(expected_f_relationships).error());
    }
    std::set<EntityRelatioship> forward_relationships =
        *expected_f_relationships;

    return EntityIndexEntry(metadata, forward_relationships);
}
