#include <bit>
#include <cstdint>
#include <memory>
#include <utility>

#include "bsoncxx/builder/basic/document.hpp"
#include "bsoncxx/types/bson_value/value.hpp"
#include "bsoncxx/types/bson_value/view.hpp"
#include "libgamerepo/bson_utils.h"
#include "libgamerepo/entity/relationship.h"
#include "libgamerepo/entity/subtype/effect.h"
#include "libgamerepo/entity/subtype/enemy_type.h"
#include "libgamerepo/entity/subtype/texture.h"
#include "libgamerepo/entity/type.h"

using namespace libgamerepo;

bsoncxx::document::value
entity::subtype::EnemyType::getPropertiesAsBson() const {
    using bsoncxx::builder::basic::kvp;

    bsoncxx::types::bson_value::value texture =
        getTexture()
            .transform(&IncludeEntityRelationship<Texture>::toBson)
            .transform(
                [](auto i) { return bsoncxx::types::bson_value::value(i); })
            .value_or(bsoncxx::types::b_null{});

    bsoncxx::types::b_double speed{getSpeed()};
    bsoncxx::types::b_int32 HP{std::bit_cast<int32_t>(getHP())};
    bsoncxx::types::b_int32 reward{std::bit_cast<int32_t>(getReward())};

    bsoncxx::builder::basic::array effect_multipliers_builder;
    for (const auto &mul : getEffectMultipliers()) {
        effect_multipliers_builder.append(
            bsoncxx::builder::basic::make_document(
                kvp("first", mul.first.toBson()), kvp("second", mul.second)));
    }
    bsoncxx::array::value effect_multipliers =
        effect_multipliers_builder.extract();

    return bsoncxx::builder::basic::make_document(
        kvp("texture", texture), kvp("speed", speed), kvp("HP", HP),
        kvp("reward", reward), kvp("effect_multipliers", effect_multipliers));
}

std::expected<std::unique_ptr<entity::subtype::EnemyType>,
              entity::error::EntityDeserializationError>
entity::subtype::EnemyType::fromMetaAndPropertiesBson(
    entity::EntityMetadata meta, bsoncxx::document::view bson) {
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

    auto expected_speed =
        bsonutils::getBsonFieldValue(bson, "speed")
            .and_then(bsonutils::getBsonValueAsBsonDouble)
            .transform_error(bsonutils::addFieldNameContext("speed"));
    if (!expected_speed) {
        return std::unexpected(std::move(expected_speed).error());
    }
    double speed = *expected_speed;

    auto expected_HP =
        bsonutils::getBsonFieldValue(bson, "HP")
            .and_then(bsonutils::getBsonValueAsBsonI32)
            .transform([](int32_t val) { return std::bit_cast<uint32_t>(val); })
            .transform_error(bsonutils::addFieldNameContext("HP"));
    if (!expected_HP) {
        return std::unexpected(std::move(expected_HP).error());
    }
    uint32_t HP = *expected_HP;

    auto expected_reward =
        bsonutils::getBsonFieldValue(bson, "reward")
            .and_then(bsonutils::getBsonValueAsBsonI32)
            .transform([](int32_t val) { return std::bit_cast<uint32_t>(val); })
            .transform_error(bsonutils::addFieldNameContext("reward"));
    if (!expected_reward) {
        return std::unexpected(std::move(expected_reward).error());
    }
    uint32_t reward = *expected_reward;

    auto expected_effect_multipliers =
        bsonutils::getBsonFieldValue(bson, "effect_multipliers")
            .and_then(bsonutils::getBsonValueAsBsonArray)
            .and_then(bsonutils::foldBsonArrayToMap<
                      IncludeEntityRelationship<Effect>, double>(
                [](auto val)
                    -> std::expected<
                        std::pair<IncludeEntityRelationship<Effect>, double>,
                        error::EntityDeserializationError> {
                    if (val.type() == bsoncxx::type::k_document) {
                        bsoncxx::document::view bson = val.get_document();

                        auto expected_first =
                            bsonutils::getBsonFieldValue(bson, "first")
                                .and_then(bsonutils::getBsonValueAsBsonI32)
                                .and_then(
                                    IncludeEntityRelationship<Effect>::fromBson)
                                .transform_error(
                                    bsonutils::addFieldNameContext("first"));
                        if (!expected_first) {
                            return std::unexpected(
                                std::move(expected_first).error());
                        }
                        IncludeEntityRelationship<Effect> first =
                            *expected_first;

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

                        return std::pair<IncludeEntityRelationship<Effect>,
                                         double>{first, second};
                    } else {
                        return std::unexpected(
                            entity::error::WrongBsonValueType(
                                bsoncxx::type::k_document));
                    }
                }))
            .transform_error(
                bsonutils::addFieldNameContext("effect_multipliers"));
    if (!expected_effect_multipliers) {
        return std::unexpected(std::move(expected_effect_multipliers).error());
    }
    std::map<IncludeEntityRelationship<Effect>, double> effect_multipliers =
        *expected_effect_multipliers;

    return std::make_unique<EnemyType>(
        EnemyType(meta.getId(), std::move(meta.getName()), texture, speed, HP,
                  reward, std::move(effect_multipliers)));
}
