#include <bit>
#include <cstdint>
#include <memory>

#include "bsoncxx/builder/basic/document.hpp"
#include "bsoncxx/types/bson_value/value.hpp"
#include "bsoncxx/types/bson_value/view.hpp"
#include "libgamerepo/bson_utils.h"
#include "libgamerepo/entity/relationship.h"
#include "libgamerepo/entity/subtype/ability.h"
#include "libgamerepo/entity/subtype/enemy_wave.h"
#include "libgamerepo/entity/subtype/game_map_background.h"
#include "libgamerepo/entity/type.h"

using namespace libgamerepo;

bsoncxx::document::value
entity::subtype::GameMapBackground::getPropertiesAsBson() const {
    using bsoncxx::builder::basic::kvp;

    bsoncxx::types::b_double cell_size{getCellSize()};
    bsoncxx::types::b_int32 height{std::bit_cast<int32_t>(getHeight())};
    bsoncxx::types::b_int32 width{std::bit_cast<int32_t>(getWidth())};

    bsoncxx::builder::basic::array tiles_builder;
    for (const auto &row : getTiles()) {
        bsoncxx::builder::basic::array tiles_row_builder;
        for (const std::optional<IncludeEntityRelationship<Texture>> &rel :
             row) {
            tiles_row_builder.append(
                rel.transform(&IncludeEntityRelationship<Texture>::toBson)
                    .transform([](auto i) {
                        return bsoncxx::types::bson_value::value(i);
                    })
                    .value_or(bsoncxx::types::b_null{}));
        }
        tiles_builder.append(tiles_row_builder.extract());
    }
    bsoncxx::array::value tiles = tiles_builder.extract();

    return bsoncxx::builder::basic::make_document(
        kvp("cell_size", cell_size), kvp("height", height), kvp("width", width),
        kvp("tiles", tiles));
}

std::expected<std::unique_ptr<entity::subtype::GameMapBackground>,
              entity::error::EntityDeserializationError>
entity::subtype::GameMapBackground::fromMetaAndPropertiesBson(
    entity::EntityMetadata meta, bsoncxx::document::view bson) {

    auto expected_cell_size =
        bsonutils::getBsonFieldValue(bson, "cell_size")
            .and_then(bsonutils::getBsonValueAsBsonDouble)
            .transform_error(bsonutils::addFieldNameContext("cell_size"));
    ;
    if (!expected_cell_size) {
        return std::unexpected(std::move(expected_cell_size).error());
    }
    double cell_size = *expected_cell_size;

    auto expected_height =
        bsonutils::getBsonFieldValue(bson, "height")
            .and_then(bsonutils::getBsonValueAsBsonI32)
            .transform([](int32_t val) { return std::bit_cast<uint32_t>(val); })
            .transform_error(bsonutils::addFieldNameContext("height"));
    if (!expected_height) {
        return std::unexpected(std::move(expected_height).error());
    }
    uint32_t height = *expected_height;

    auto expected_width =
        bsonutils::getBsonFieldValue(bson, "width")
            .and_then(bsonutils::getBsonValueAsBsonI32)
            .transform([](int32_t val) { return std::bit_cast<uint32_t>(val); })
            .transform_error(bsonutils::addFieldNameContext("width"));
    if (!expected_width) {
        return std::unexpected(std::move(expected_width).error());
    }
    uint32_t width = *expected_width;

    auto expected_tiles =
        bsonutils::getBsonFieldValue(bson, "tiles")
            .and_then(bsonutils::getBsonValueAsBsonArray)
            .and_then(bsonutils::foldBsonArrayToVector<std::vector<
                          std::optional<IncludeEntityRelationship<Texture>>>>(
                [](auto val) {
                    return bsonutils::getBsonValueAsBsonArray(val).and_then(
                        bsonutils::foldBsonArrayToVector<
                            std::optional<IncludeEntityRelationship<Texture>>>(
                            bsonutils::unwrapBsonOptionalValue<
                                IncludeEntityRelationship<Texture>>(
                                [](auto valval) {
                                    return bsonutils::getBsonValueAsBsonI32(
                                               valval)
                                        .and_then(IncludeEntityRelationship<
                                                  Texture>::fromBson);
                                })));
                }))
            .transform_error(bsonutils::addFieldNameContext("tiles"));
    if (!expected_tiles) {
        return std::unexpected(std::move(expected_tiles).error());
    }
    std::vector<std::vector<std::optional<IncludeEntityRelationship<Texture>>>>
        tiles = *expected_tiles;

    return std::make_unique<GameMapBackground>(
        GameMapBackground(meta.getId(), meta.getName(), cell_size, height,
                          width, std::move(tiles)));
}
