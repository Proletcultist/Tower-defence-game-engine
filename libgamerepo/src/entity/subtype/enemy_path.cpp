#include <bit>
#include <cstdint>
#include <memory>
#include <utility>

#include "bsoncxx/builder/basic/document.hpp"
#include "bsoncxx/types/bson_value/value.hpp"
#include "bsoncxx/types/bson_value/view.hpp"
#include "libgamerepo/bson_utils.h"
#include "libgamerepo/entity/relationship.h"
#include "libgamerepo/entity/subtype/enemy_path.h"
#include "libgamerepo/entity/type.h"

using namespace libgamerepo;

bsoncxx::document::value
entity::subtype::EnemyPath::getPropertiesAsBson() const {
    using bsoncxx::builder::basic::kvp;

    bsoncxx::builder::basic::array waypoints_builder;
    for (const auto &wp : getWaypoints()) {
        waypoints_builder.append(bsoncxx::builder::basic::make_document(
            kvp("first", wp.first), kvp("second", wp.second)));
    }
    bsoncxx::array::value waypoints = waypoints_builder.extract();

    return bsoncxx::builder::basic::make_document(kvp("waypoints", waypoints));
}

std::expected<std::unique_ptr<entity::subtype::EnemyPath>,
              entity::error::EntityDeserializationError>
entity::subtype::EnemyPath::fromMetaAndPropertiesBson(
    entity::EntityMetadata meta, bsoncxx::document::view bson) {

    auto expected_waypoints =
        bsonutils::getBsonFieldValue(bson, "waypoints")
            .and_then(bsonutils::getBsonValueAsBsonArray)
            .and_then(bsonutils::foldBsonArrayToVector<
                      std::pair<double, double>>(
                [](auto val)
                    -> std::expected<std::pair<double, double>,
                                     error::EntityDeserializationError> {
                    if (val.type() == bsoncxx::type::k_document) {
                        bsoncxx::document::view bson = val.get_document();

                        auto expected_first =
                            bsonutils::getBsonFieldValue(bson, "first")
                                .and_then(bsonutils::getBsonValueAsBsonDouble)
                                .transform_error(
                                    bsonutils::addFieldNameContext("first"));
                        if (!expected_first) {
                            return std::unexpected(
                                std::move(expected_first).error());
                        }
                        double first = *expected_first;

                        auto expected_second =
                            bsonutils::getBsonFieldValue(bson, "second")
                                .and_then(bsonutils::getBsonValueAsBsonDouble)
                                .transform_error(
                                    bsonutils::addFieldNameContext("second"));
                        if (!expected_second) {
                            return std::unexpected(
                                std::move(expected_second).error());
                        }
                        double second = *expected_second;

                        return std::pair<double, double>{first, second};
                    } else {
                        return std::unexpected(
                            entity::error::WrongBsonValueType(
                                bsoncxx::type::k_document));
                    }
                }))
            .transform_error(bsonutils::addFieldNameContext("waypoints"));
    if (!expected_waypoints) {
        return std::unexpected(std::move(expected_waypoints).error());
    }
    std::vector<std::pair<double, double>> waypoints = *expected_waypoints;

    return std::make_unique<EnemyPath>(EnemyPath(
        meta.getId(), std::move(meta.getName()), std::move(waypoints)));
}
