#include <bit>
#include <cstdint>

#include "libgamerepo/entity/subtype/poisoning_effect.h"
#include "libgamerepo/entity/entity.h"
#include "libgamerepo/entity/metadata.h"
#include "libgamerepo/entity/relationship.h"
#include "libgamerepo/entity/deserialization_error.h"
#include "libgamerepo/bson_utils.h"
#include "bsoncxx/builder/basic/array.hpp"
#include "bsoncxx/document/value.hpp"
#include "bsoncxx/document/view.hpp"
#include "bsoncxx/builder/basic/document.hpp"
#include "bsoncxx/types.hpp"

bsoncxx::document::value PoisoningEffect::toBson() const {
    using bsoncxx::builder::basic::kvp;

    bsoncxx::document::value parent_fields = Entity::toBson();

    bsoncxx::types::b_int32 damage{std::bit_cast<int32_t>(getDamage())};
    bsoncxx::types::b_int32 duration{std::bit_cast<int32_t>(getDuration())};
    bsoncxx::types::b_int32 rate{std::bit_cast<int32_t>(getRate())};

    return bsoncxx::builder::basic::make_document(
        bsoncxx::builder::concatenate(parent_fields.view()),
        kvp("damage", damage), kvp("duration", duration), kvp("rate", rate));
}


std::expected<PoisoningEffect, EntityDeserializationError>
PoisoningEffect::fromBson(bsoncxx::document::view bson) {
    auto expected_metadata =
        getBsonFieldValue(bson, "metadata")
            .and_then(getBsonValueAsBsonDocument)
            .and_then(EntityMetadata::fromBson)
            .transform_error(addFieldNameContext("metadata"));
    if (!expected_metadata) {
        return std::unexpected(std::move(expected_metadata).error());
    }
    EntityMetadata metadata = std::move(*expected_metadata);
    if (metadata.getType() != EntityType::Value::PoisoningEffect) {
        return std::unexpected(
            WrongEntityType(EntityType::PoisoningEffect, metadata.getType()));
    }

    auto expected_relationships =
        getBsonFieldValue(bson, "relationships")
            .and_then(getBsonValueAsBsonArray)
            .and_then(foldBsonArrayToVector<EntityRelatioship>(
                [](bsoncxx::types::bson_value::view val) {
                    return getBsonValueAsBsonDocument(val).and_then(
                        EntityRelatioship::fromBson);
                }))
            .transform_error(addFieldNameContext("relationships"));
    if (!expected_relationships) {
        return std::unexpected(std::move(expected_relationships).error());
    }
    std::vector<EntityRelatioship> relationships = *expected_relationships;

    auto expected_damage =
        getBsonFieldValue(bson, "damage")
            .and_then(getBsonValueAsI32)
            .transform([](int32_t val) { return std::bit_cast<uint32_t>(val); })
            .transform_error(addFieldNameContext("damage"));
    if (!expected_damage) {
        return std::unexpected(std::move(expected_damage).error());
    }
    uint32_t damage = *expected_damage;

    auto expected_duration =
        getBsonFieldValue(bson, "duration")
            .and_then(getBsonValueAsI32)
            .transform([](int32_t val) { return std::bit_cast<uint32_t>(val); })
            .transform_error(addFieldNameContext("duration"));
    if (!expected_duration) {
        return std::unexpected(std::move(expected_duration).error());
    }
    uint32_t duration = *expected_duration;

    auto expected_rate =
        getBsonFieldValue(bson, "rate")
            .and_then(getBsonValueAsI32)
            .transform([](int32_t val) { return std::bit_cast<uint32_t>(val); })
            .transform_error(addFieldNameContext("rate"));
    if (!expected_rate) {
        return std::unexpected(std::move(expected_rate).error());
    }
    uint32_t rate = *expected_rate;

    return PoisoningEffect(metadata.getId(), std::move(metadata.getName()),
                           std::move(relationships), damage, duration, rate);
}
