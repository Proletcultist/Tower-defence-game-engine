#include <memory>
#include <bit>
#include <cstdint>

#include "bsoncxx/builder/basic/document.hpp"
#include "bsoncxx/types/bson_value/view.hpp"
#include "bsoncxx/types/bson_value/value.hpp"
#include "libgamerepo/entity/relationship.h"
#include "libgamerepo/entity/type.h"
#include "libgamerepo/entity/subtype/game_map.h"
#include "libgamerepo/entity/subtype/tower_spot.h"
#include "libgamerepo/entity/subtype/enemy_path.h"
#include "libgamerepo/bson_utils.h"

using namespace libgamerepo;

bsoncxx::document::value
entity::subtype::GameMap::getPropertiesAsBson() const {
    using bsoncxx::builder::basic::kvp;

    bsoncxx::types::bson_value::value gameMapBackground = getGameMapBackground()
                                                .transform(&IncludeEntityRelationship<GameMapBackground>::toBson)
                                                .transform([](auto i) { return bsoncxx::types::bson_value::value(i); })
                                                .value_or(bsoncxx::types::b_null{});

    bsoncxx::builder::basic::array spots_builder;
    for (const IncludeEntityRelationship<TowerSpot> &rel : getSpots()) {
        spots_builder.append(rel.toBson());
    }
    bsoncxx::array::value spots = spots_builder.extract();

    bsoncxx::builder::basic::array paths_builder;
    for (const IncludeEntityRelationship<EnemyPath> &rel : getPaths()) {
        paths_builder.append(rel.toBson());
    }
    bsoncxx::array::value paths = paths_builder.extract();

    return bsoncxx::builder::basic::make_document(
        kvp("game_map_background", gameMapBackground),
        kvp("spots", spots),
        kvp("paths", paths));
}

std::expected<std::unique_ptr<entity::subtype::GameMap>,
              entity::error::EntityDeserializationError>
entity::subtype::GameMap::fromMetaAndPropertiesBson(
    entity::EntityMetadata meta, bsoncxx::document::view bson) {
    auto expected_game_map_background = 
        bsonutils::getBsonFieldValue(bson, "game_map_background")
            .and_then(bsonutils::unwrapBsonOptionalValue<IncludeEntityRelationship<GameMapBackground>>([](auto val) {
                return bsonutils::getBsonValueAsBsonI32(val)
                        .and_then(IncludeEntityRelationship<GameMapBackground>::fromBson);
            }))
            .transform_error(bsonutils::addFieldNameContext("game_map_background"));
    if (!expected_game_map_background) {
        return std::unexpected(std::move(expected_game_map_background).error());
    }
    std::optional<IncludeEntityRelationship<GameMapBackground>> game_map_background = *expected_game_map_background;

    auto expected_spots =
        bsonutils::getBsonFieldValue(bson, "spots")
            .and_then(bsonutils::getBsonValueAsBsonArray)
            .and_then(bsonutils::foldBsonArrayToVector<IncludeEntityRelationship<TowerSpot>>([](auto val) {
                        return bsonutils::getBsonValueAsBsonI32(val).
                                    and_then(IncludeEntityRelationship<TowerSpot>::fromBson);
            }))
            .transform_error(bsonutils::addFieldNameContext("spots"));
    if (!expected_spots) {
        return std::unexpected(std::move(expected_spots).error());
    }
    std::vector<IncludeEntityRelationship<TowerSpot>> spots = *expected_spots;

    auto expected_paths =
        bsonutils::getBsonFieldValue(bson, "paths")
            .and_then(bsonutils::getBsonValueAsBsonArray)
            .and_then(bsonutils::foldBsonArrayToVector<IncludeEntityRelationship<EnemyPath>>([](auto val) {
                        return bsonutils::getBsonValueAsBsonI32(val).
                                    and_then(IncludeEntityRelationship<EnemyPath>::fromBson);
            }))
            .transform_error(bsonutils::addFieldNameContext("paths"));
    if (!expected_paths) {
        return std::unexpected(std::move(expected_paths).error());
    }
    std::vector<IncludeEntityRelationship<EnemyPath>> paths = *expected_paths;

    return std::make_unique<GameMap>(GameMap(meta.getId(), std::move(meta.getName()),
                        game_map_background, std::move(spots), std::move(paths)));
}
