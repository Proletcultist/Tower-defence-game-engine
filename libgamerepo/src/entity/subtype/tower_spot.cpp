#include <bit>
#include <cstdint>
#include <memory>

#include "bsoncxx/builder/basic/document.hpp"
#include "bsoncxx/types/bson_value/value.hpp"
#include "bsoncxx/types/bson_value/view.hpp"
#include "libgamerepo/bson_utils.h"
#include "libgamerepo/entity/relationship.h"
#include "libgamerepo/entity/subtype/texture.h"
#include "libgamerepo/entity/subtype/tower_spot.h"
#include "libgamerepo/entity/type.h"

using namespace libgamerepo;

bsoncxx::document::value
entity::subtype::TowerSpot::getPropertiesAsBson() const {
    using bsoncxx::builder::basic::kvp;

    bsoncxx::types::b_double x{getX()};
    bsoncxx::types::b_double y{getY()};

    bsoncxx::types::bson_value::value texture =
        getTexture()
            .transform(&IncludeEntityRelationship<Texture>::toBson)
            .transform(
                [](auto i) { return bsoncxx::types::bson_value::value(i); })
            .value_or(bsoncxx::types::b_null{});

    bsoncxx::builder::basic::array buildable_towers_builder;
    for (const auto &bt : getBuildableTowers()) {
        buildable_towers_builder.append(bsoncxx::builder::basic::make_document(
            kvp("first", std::bit_cast<int32_t>(bt.first)),
            kvp("second", bt.second.toBson())));
    }
    bsoncxx::array::value buildable_towers = buildable_towers_builder.extract();

    return bsoncxx::builder::basic::make_document(
        kvp("x", x), kvp("y", y), kvp("texture", texture),
        kvp("buildable_towers", buildable_towers));
}

std::expected<std::unique_ptr<entity::subtype::TowerSpot>,
              entity::error::EntityDeserializationError>
entity::subtype::TowerSpot::fromMetaAndPropertiesBson(
    entity::EntityMetadata meta, bsoncxx::document::view bson) {

    auto expected_x = bsonutils::getBsonFieldValue(bson, "x")
                          .and_then(bsonutils::getBsonValueAsBsonDouble)
                          .transform_error(bsonutils::addFieldNameContext("x"));
    if (!expected_x) {
        return std::unexpected(std::move(expected_x).error());
    }
    double x = *expected_x;

    auto expected_y = bsonutils::getBsonFieldValue(bson, "y")
                          .and_then(bsonutils::getBsonValueAsBsonDouble)
                          .transform_error(bsonutils::addFieldNameContext("y"));
    if (!expected_y) {
        return std::unexpected(std::move(expected_y).error());
    }
    double y = *expected_y;

    auto expected_texture =
        bsonutils::getBsonFieldValue(bson, "texture")
            .and_then(bsonutils::unwrapBsonOptionalValue<
                      IncludeEntityRelationship<Texture>>([](auto val) {
                return bsonutils::getBsonValueAsBsonI32(val).and_then(
                    IncludeEntityRelationship<Texture>::fromBson);
            }))
            .transform_error(bsonutils::addFieldNameContext("texture"));
    if (!expected_texture) {
        return std::unexpected(std::move(expected_texture).error());
    }
    std::optional<IncludeEntityRelationship<Texture>> texture =
        *expected_texture;

    auto expected_buildable_towers =
        bsonutils::getBsonFieldValue(bson, "buildable_towers")
            .and_then(bsonutils::getBsonValueAsBsonArray)
            .and_then(bsonutils::foldBsonArrayToVector<std::pair<
                          uint32_t, IncludeEntityRelationship<TowerType>>>(
                [](auto val)
                    -> std::expected<
                        std::pair<uint32_t,
                                  IncludeEntityRelationship<TowerType>>,
                        error::EntityDeserializationError> {
                    if (val.type() == bsoncxx::type::k_document) {
                        bsoncxx::document::view bson = val.get_document();

                        auto expected_first =
                            bsonutils::getBsonFieldValue(bson, "first")
                                .and_then(bsonutils::getBsonValueAsBsonI32)
                                .transform([](int32_t val) {
                                    return std::bit_cast<uint32_t>(val);
                                })
                                .transform_error(
                                    bsonutils::addFieldNameContext("first"));
                        if (!expected_first) {
                            return std::unexpected(
                                std::move(expected_first).error());
                        }
                        uint32_t first = *expected_first;

                        auto expected_second =
                            bsonutils::getBsonFieldValue(bson, "second")
                                .and_then(bsonutils::getBsonValueAsBsonI32)
                                .and_then(IncludeEntityRelationship<
                                          TowerType>::fromBson)
                                .transform_error(
                                    bsonutils::addFieldNameContext("second"));
                        if (!expected_second) {
                            return std::unexpected(
                                std::move(expected_second).error());
                        }
                        IncludeEntityRelationship<TowerType> second =
                            *expected_second;

                        return std::pair<uint32_t,
                                         IncludeEntityRelationship<TowerType>>{
                            first, second};
                    } else {
                        return std::unexpected(
                            entity::error::WrongBsonValueType(
                                bsoncxx::type::k_document));
                    }
                }))
            .transform_error(
                bsonutils::addFieldNameContext("buildable_towers"));
    if (!expected_buildable_towers) {
        return std::unexpected(std::move(expected_buildable_towers).error());
    }
    std::vector<std::pair<uint32_t, IncludeEntityRelationship<TowerType>>>
        buildable_towers = *expected_buildable_towers;

    return std::make_unique<TowerSpot>(TowerSpot(meta.getId(),
                                                 std::move(meta.getName()), x,
                                                 y, texture, buildable_towers));
}
