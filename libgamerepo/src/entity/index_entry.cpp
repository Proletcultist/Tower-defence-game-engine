#include <expected>
#include <memory>
#include <vector>

#include "libgamerepo/entity/index_entry.h"
#include "libgamerepo/bson_utils.h"
#include "libgamerepo/entity/deserialization_error.h"
#include "libgamerepo/entity/metadata.h"
#include "libgamerepo/entity/relationship.h"
#include "bsoncxx/document/view.hpp"

using namespace libgamerepo;

std::expected<entity::EntityIndexEntry, entity::error::EntityDeserializationError>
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

    auto expected_relationships =
        bsonutils::getBsonFieldValue(bson, "relationships")
            .and_then(bsonutils::getBsonValueAsBsonArray)
            .and_then(bsonutils::foldBsonArrayToVector<EntityRelatioship>(
                [](bsoncxx::types::bson_value::view val) {
                    return bsonutils::getBsonValueAsBsonDocument(val).and_then(
                        EntityRelatioship::fromBson);
                }))
            .transform_error(bsonutils::addFieldNameContext("relationships"));
    if (!expected_relationships) {
        return std::unexpected(std::move(expected_relationships).error());
    }
    std::vector<EntityRelatioship> relationships = *expected_relationships;
    
    return EntityIndexEntry(metadata, relationships);
}
