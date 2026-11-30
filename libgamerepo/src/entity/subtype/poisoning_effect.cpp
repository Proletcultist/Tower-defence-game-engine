#include <bit>
#include <cstdint>

#include "bsoncxx/builder/basic/array.hpp"
#include "bsoncxx/builder/basic/document.hpp"
#include "bsoncxx/document/value.hpp"
#include "bsoncxx/document/view.hpp"
#include "bsoncxx/types.hpp"
#include "libgamerepo/bson_utils.h"
#include "libgamerepo/entity/deserialization_error.h"
#include "libgamerepo/entity/entity.h"
#include "libgamerepo/entity/metadata.h"
#include "libgamerepo/entity/relationship.h"
#include "libgamerepo/entity/subtype/poisoning_effect.h"

using namespace libgamerepo;

bsoncxx::document::value entity::subtype::PoisoningEffect::toBson() const {
    using bsoncxx::builder::basic::kvp;

    bsoncxx::document::value parent_fields = entity::Entity::toBson();

    bsoncxx::types::b_int32 damage{std::bit_cast<int32_t>(getDamage())};
    bsoncxx::types::b_int32 duration{std::bit_cast<int32_t>(getDuration())};
    bsoncxx::types::b_int32 rate{std::bit_cast<int32_t>(getRate())};

    return bsoncxx::builder::basic::make_document(
        bsoncxx::builder::concatenate(parent_fields.view()),
        kvp("damage", damage), kvp("duration", duration), kvp("rate", rate));
}

std::expected<entity::subtype::PoisoningEffect,
              entity::error::EntityDeserializationError>
entity::subtype::PoisoningEffect::fromBson(bsoncxx::document::view bson) {
    auto expected_metadata =
        bsonutils::getBsonFieldValue(bson, "metadata")
            .and_then(bsonutils::getBsonValueAsBsonDocument)
            .and_then(entity::EntityMetadata::fromBson)
            .transform_error(bsonutils::addFieldNameContext("metadata"));
    if (!expected_metadata) {
        return std::unexpected(std::move(expected_metadata).error());
    }
    entity::EntityMetadata metadata = std::move(*expected_metadata);
    if (metadata.getType() != entity::EntityType::PoisoningEffect) {
        return std::unexpected(entity::error::WrongEntityType(
            entity::EntityType::PoisoningEffect, metadata.getType()));
    }

    auto expected_relationships =
        bsonutils::getBsonFieldValue(bson, "relationships")
            .and_then(bsonutils::getBsonValueAsBsonArray)
            .and_then(
                bsonutils::foldBsonArrayToVector<entity::EntityRelatioship>(
                    [](bsoncxx::types::bson_value::view val) {
                        return bsonutils::getBsonValueAsBsonDocument(val)
                            .and_then(entity::EntityRelatioship::fromBson);
                    }))
            .transform_error(bsonutils::addFieldNameContext("relationships"));
    if (!expected_relationships) {
        return std::unexpected(std::move(expected_relationships).error());
    }
    std::vector<entity::EntityRelatioship> relationships =
        *expected_relationships;

    auto expected_damage =
        bsonutils::getBsonFieldValue(bson, "damage")
            .and_then(bsonutils::getBsonValueAsI32)
            .transform([](int32_t val) { return std::bit_cast<uint32_t>(val); })
            .transform_error(bsonutils::addFieldNameContext("damage"));
    if (!expected_damage) {
        return std::unexpected(std::move(expected_damage).error());
    }
    uint32_t damage = *expected_damage;

    auto expected_duration =
        bsonutils::getBsonFieldValue(bson, "duration")
            .and_then(bsonutils::getBsonValueAsI32)
            .transform([](int32_t val) { return std::bit_cast<uint32_t>(val); })
            .transform_error(bsonutils::addFieldNameContext("duration"));
    if (!expected_duration) {
        return std::unexpected(std::move(expected_duration).error());
    }
    uint32_t duration = *expected_duration;

    auto expected_rate =
        bsonutils::getBsonFieldValue(bson, "rate")
            .and_then(bsonutils::getBsonValueAsI32)
            .transform([](int32_t val) { return std::bit_cast<uint32_t>(val); })
            .transform_error(bsonutils::addFieldNameContext("rate"));
    if (!expected_rate) {
        return std::unexpected(std::move(expected_rate).error());
    }
    uint32_t rate = *expected_rate;

    return entity::subtype::PoisoningEffect(
        metadata.getId(), std::move(metadata.getName()),
        std::move(relationships), damage, duration, rate);
}
