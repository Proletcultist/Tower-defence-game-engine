#include <bit>
#include <cstdint>
#include <memory>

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
#include "libgamerepo/entity/subtype/slowness_effect.h"

using namespace libgamerepo;

bsoncxx::document::value
entity::subtype::SlownessEffect::getPropertiesAsBson() const {
    using bsoncxx::builder::basic::kvp;

    bsoncxx::types::b_double range{getRange()};
    bsoncxx::types::b_int32 duration{std::bit_cast<int32_t>(getDuration())};
    bsoncxx::types::b_int32 rate{std::bit_cast<int32_t>(getRate())};

    bsoncxx::types::b_double multiplier{getMultiplier()};
    bsoncxx::types::b_int32 slowness_duration{
        std::bit_cast<int32_t>(getSlownessDuration())};

    return bsoncxx::builder::basic::make_document(
        kvp("range", range), kvp("duration", duration), kvp("rate", rate),
        kvp("multiplier", multiplier),
        kvp("slowness_duration", slowness_duration));
}

std::expected<std::unique_ptr<entity::subtype::SlownessEffect>,
              entity::error::EntityDeserializationError>
entity::subtype::SlownessEffect::fromMetaAndPropertiesBson(
    entity::EntityMetadata meta, bsoncxx::document::view bson) {
    auto expected_range =
        bsonutils::getBsonFieldValue(bson, "range")
            .and_then(bsonutils::getBsonValueAsBsonDouble)
            .transform_error(bsonutils::addFieldNameContext("range"));
    if (!expected_range) {
        return std::unexpected(std::move(expected_range).error());
    }
    double range = *expected_range;

    auto expected_duration =
        bsonutils::getBsonFieldValue(bson, "duration")
            .and_then(bsonutils::getBsonValueAsBsonI32)
            .transform([](int32_t val) { return std::bit_cast<uint32_t>(val); })
            .transform_error(bsonutils::addFieldNameContext("duration"));
    if (!expected_duration) {
        return std::unexpected(std::move(expected_duration).error());
    }
    uint32_t duration = *expected_duration;

    auto expected_rate =
        bsonutils::getBsonFieldValue(bson, "rate")
            .and_then(bsonutils::getBsonValueAsBsonI32)
            .transform([](int32_t val) { return std::bit_cast<uint32_t>(val); })
            .transform_error(bsonutils::addFieldNameContext("rate"));
    if (!expected_rate) {
        return std::unexpected(std::move(expected_rate).error());
    }
    uint32_t rate = *expected_rate;

    auto expected_multiplier =
        bsonutils::getBsonFieldValue(bson, "multiplier")
            .and_then(bsonutils::getBsonValueAsBsonDouble)
            .transform_error(bsonutils::addFieldNameContext("multiplier"));
    if (!expected_multiplier) {
        return std::unexpected(std::move(expected_multiplier).error());
    }
    double multiplier = *expected_multiplier;

    auto expected_slowness_duration =
        bsonutils::getBsonFieldValue(bson, "slowness_duration")
            .and_then(bsonutils::getBsonValueAsBsonI32)
            .transform([](int32_t val) { return std::bit_cast<uint32_t>(val); })
            .transform_error(
                bsonutils::addFieldNameContext("slowness_duration"));
    if (!expected_slowness_duration) {
        return std::unexpected(std::move(expected_slowness_duration).error());
    }
    uint32_t slowness_duration = *expected_slowness_duration;

    return std::make_unique<SlownessEffect>(
        subtype::SlownessEffect(meta.getId(), std::move(meta.getName()), range,
                                duration, rate, multiplier, slowness_duration));
}
