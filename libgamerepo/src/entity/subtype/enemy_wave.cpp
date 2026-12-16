#include <bit>
#include <cstdint>
#include <memory>

#include "bsoncxx/builder/basic/document.hpp"
#include "bsoncxx/types/bson_value/value.hpp"
#include "bsoncxx/types/bson_value/view.hpp"
#include "libgamerepo/bson_utils.h"
#include "libgamerepo/entity/relationship.h"
#include "libgamerepo/entity/subtype/enemy_wave.h"
#include "libgamerepo/entity/type.h"

using namespace libgamerepo;

bsoncxx::document::value
entity::subtype::EnemyWave::getPropertiesAsBson() const {
    using bsoncxx::builder::basic::kvp;

    bsoncxx::builder::basic::array paths_builder;
    for (const IncludeEntityRelationship<EnemyWaveOnPath> &rel : getPaths()) {
        paths_builder.append(rel.toBson());
    }
    bsoncxx::array::value paths = paths_builder.extract();

    bsoncxx::types::b_int32 duration{std::bit_cast<int32_t>(getDuration())};

    return bsoncxx::builder::basic::make_document(kvp("paths", paths),
                                                  kvp("duration", duration));
}

std::expected<std::unique_ptr<entity::subtype::EnemyWave>,
              entity::error::EntityDeserializationError>
entity::subtype::EnemyWave::fromMetaAndPropertiesBson(
    entity::EntityMetadata meta, bsoncxx::document::view bson) {

    auto expected_paths =
        bsonutils::getBsonFieldValue(bson, "paths")
            .and_then(bsonutils::getBsonValueAsBsonArray)
            .and_then(bsonutils::foldBsonArrayToVector<
                      IncludeEntityRelationship<EnemyWaveOnPath>>([](auto val) {
                return bsonutils::getBsonValueAsBsonI32(val).and_then(
                    IncludeEntityRelationship<EnemyWaveOnPath>::fromBson);
            }))
            .transform_error(bsonutils::addFieldNameContext("paths"));
    if (!expected_paths) {
        return std::unexpected(std::move(expected_paths).error());
    }
    std::vector<IncludeEntityRelationship<EnemyWaveOnPath>> paths =
        *expected_paths;

    auto expected_duration =
        bsonutils::getBsonFieldValue(bson, "duration")
            .and_then(bsonutils::getBsonValueAsBsonI32)
            .transform([](int32_t val) { return std::bit_cast<uint32_t>(val); })
            .transform_error(bsonutils::addFieldNameContext("duration"));
    if (!expected_duration) {
        return std::unexpected(std::move(expected_duration).error());
    }
    uint32_t duration = *expected_duration;

    return std::make_unique<EnemyWave>(EnemyWave(
        meta.getId(), std::move(meta.getName()), std::move(paths), duration));
}
