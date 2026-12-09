#include <memory>
#include <bit>
#include <cstdint>

#include "bsoncxx/builder/basic/document.hpp"
#include "bsoncxx/types/bson_value/view.hpp"
#include "bsoncxx/types/bson_value/value.hpp"
#include "libgamerepo/entity/relationship.h"
#include "libgamerepo/entity/type.h"
#include "libgamerepo/entity/subtype/enemy_wave_on_path.h"
#include "libgamerepo/bson_utils.h"

using namespace libgamerepo;

bsoncxx::document::value
entity::subtype::EnemyWaveOnPath::getPropertiesAsBson() const {
    using bsoncxx::builder::basic::kvp;

    bsoncxx::types::bson_value::value path = getPath()
                                                .transform(&ReferenceEntityRelationship<EnemyPath>::toBson)
                                                .transform([](auto i) { return bsoncxx::types::bson_value::value(i); })
                                                .value_or(bsoncxx::types::b_null{});

    bsoncxx::builder::basic::array enemy_types_builder;
    for (const IncludeEntityRelationship<EnemyType> &rel : getEnemyTypes()) {
        enemy_types_builder.append(rel.toBson());
    }
    bsoncxx::array::value enemy_types = enemy_types_builder.extract();

    bsoncxx::types::b_int32 spawn_rate{std::bit_cast<int32_t>(getSpawnRate())};

    return bsoncxx::builder::basic::make_document(
        kvp("path", path),
        kvp("enemy_types", enemy_types),
        kvp("spawn_rate", spawn_rate));
}

std::expected<std::unique_ptr<entity::subtype::EnemyWaveOnPath>,
              entity::error::EntityDeserializationError>
entity::subtype::EnemyWaveOnPath::fromMetaAndPropertiesBson(
    entity::EntityMetadata meta, bsoncxx::document::view bson) {

    auto expected_path = 
        bsonutils::getBsonFieldValue(bson, "path")
            .and_then(bsonutils::unwrapBsonOptionalValue<ReferenceEntityRelationship<EnemyPath>>([](auto val) {
                return bsonutils::getBsonValueAsBsonI32(val)
                        .and_then(ReferenceEntityRelationship<EnemyPath>::fromBson);
            }))
            .transform_error(bsonutils::addFieldNameContext("path"));
    if (!expected_path) {
        return std::unexpected(std::move(expected_path).error());
    }
    std::optional<ReferenceEntityRelationship<EnemyPath>> path = *expected_path;

    auto expected_enemy_types =
        bsonutils::getBsonFieldValue(bson, "enemy_types")
            .and_then(bsonutils::getBsonValueAsBsonArray)
            .and_then(bsonutils::foldBsonArrayToVector<IncludeEntityRelationship<EnemyType>>([](auto val) {
                        return bsonutils::getBsonValueAsBsonI32(val).
                                    and_then(IncludeEntityRelationship<EnemyType>::fromBson);
            }))
            .transform_error(bsonutils::addFieldNameContext("enemy_types"));
    if (!expected_enemy_types) {
        return std::unexpected(std::move(expected_enemy_types).error());
    }
    std::vector<IncludeEntityRelationship<EnemyType>> enemy_types = *expected_enemy_types;

    auto expected_spawn_rate =
        bsonutils::getBsonFieldValue(bson, "spawn_rate")
            .and_then(bsonutils::getBsonValueAsBsonI32)
            .transform([](int32_t val) { return std::bit_cast<uint32_t>(val); })
            .transform_error(bsonutils::addFieldNameContext("spawn_rate"));
    if (!expected_spawn_rate) {
        return std::unexpected(std::move(expected_spawn_rate).error());
    }
    uint32_t spawn_rate = *expected_spawn_rate;

    return std::make_unique<EnemyWaveOnPath>(EnemyWaveOnPath(meta.getId(), std::move(meta.getName()),
                        path, std::move(enemy_types), spawn_rate));
}
