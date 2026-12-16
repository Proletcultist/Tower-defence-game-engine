#include <bit>
#include <cstdint>
#include <memory>

#include "bsoncxx/builder/basic/document.hpp"
#include "bsoncxx/types/bson_value/value.hpp"
#include "bsoncxx/types/bson_value/view.hpp"
#include "libgamerepo/bson_utils.h"
#include "libgamerepo/entity/relationship.h"
#include "libgamerepo/entity/subtype/damage_type.h"
#include "libgamerepo/entity/subtype/texture.h"
#include "libgamerepo/entity/subtype/tower_type.h"
#include "libgamerepo/entity/type.h"

using namespace libgamerepo;

bsoncxx::document::value
entity::subtype::TowerType::getPropertiesAsBson() const {
    using bsoncxx::builder::basic::kvp;

    bsoncxx::types::bson_value::value texture =
        getTexture()
            .transform(&IncludeEntityRelationship<Texture>::toBson)
            .transform(
                [](auto i) { return bsoncxx::types::bson_value::value(i); })
            .value_or(bsoncxx::types::b_null{});

    bsoncxx::types::bson_value::value damage_type =
        getDamageType()
            .transform(&IncludeEntityRelationship<DamageType>::toBson)
            .transform(
                [](auto i) { return bsoncxx::types::bson_value::value(i); })
            .value_or(bsoncxx::types::b_null{});

    bsoncxx::types::b_double attack_range{getAttachRange()};
    bsoncxx::types::b_int32 cooldown{std::bit_cast<int32_t>(getCooldown())};
    bsoncxx::types::b_int32 sell_price{std::bit_cast<int32_t>(getSellPrice())};

    bsoncxx::builder::basic::array promotions_builder;
    for (const auto &p : getPromotions()) {
        promotions_builder.append(bsoncxx::builder::basic::make_document(
            kvp("first", std::bit_cast<int32_t>(p.first)),
            kvp("second", p.second.toBson())));
    }
    bsoncxx::array::value promotions = promotions_builder.extract();

    return bsoncxx::builder::basic::make_document(
        kvp("texture", texture), kvp("damage_type", damage_type),
        kvp("attack_range", attack_range), kvp("cooldown", cooldown),
        kvp("sell_price", sell_price), kvp("promotions", promotions));
}

std::expected<std::unique_ptr<entity::subtype::TowerType>,
              entity::error::EntityDeserializationError>
entity::subtype::TowerType::fromMetaAndPropertiesBson(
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

    auto expected_damage_type =
        bsonutils::getBsonFieldValue(bson, "damage_type")
            .and_then(bsonutils::unwrapBsonOptionalValue<
                      IncludeEntityRelationship<DamageType>>([](auto val) {
                return bsonutils::getBsonValueAsBsonI32(val).and_then(
                    IncludeEntityRelationship<DamageType>::fromBson);
            }))
            .transform_error(bsonutils::addFieldNameContext("damage_type"));
    if (!expected_damage_type) {
        return std::unexpected(std::move(expected_damage_type).error());
    }
    std::optional<IncludeEntityRelationship<DamageType>> damage_type =
        *expected_damage_type;

    auto expected_attack_range =
        bsonutils::getBsonFieldValue(bson, "attack_range")
            .and_then(bsonutils::getBsonValueAsBsonDouble)
            .transform_error(bsonutils::addFieldNameContext("attack_range"));
    if (!expected_attack_range) {
        return std::unexpected(std::move(expected_attack_range).error());
    }
    double attack_range = *expected_attack_range;

    auto expected_cooldown =
        bsonutils::getBsonFieldValue(bson, "cooldown")
            .and_then(bsonutils::getBsonValueAsBsonI32)
            .transform([](int32_t val) { return std::bit_cast<uint32_t>(val); })
            .transform_error(bsonutils::addFieldNameContext("cooldown"));
    if (!expected_cooldown) {
        return std::unexpected(std::move(expected_cooldown).error());
    }
    uint32_t cooldown = *expected_cooldown;

    auto expected_sell_price =
        bsonutils::getBsonFieldValue(bson, "sell_price")
            .and_then(bsonutils::getBsonValueAsBsonI32)
            .transform([](int32_t val) { return std::bit_cast<uint32_t>(val); })
            .transform_error(bsonutils::addFieldNameContext("sell_price"));
    if (!expected_sell_price) {
        return std::unexpected(std::move(expected_sell_price).error());
    }
    uint32_t sell_price = *expected_sell_price;

    auto expected_promotions =
        bsonutils::getBsonFieldValue(bson, "promotions")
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
            .transform_error(bsonutils::addFieldNameContext("promotions"));
    if (!expected_promotions) {
        return std::unexpected(std::move(expected_promotions).error());
    }
    std::vector<std::pair<uint32_t, IncludeEntityRelationship<TowerType>>>
        promotions = *expected_promotions;

    return std::make_unique<TowerType>(
        TowerType(meta.getId(), std::move(meta.getName()), texture, damage_type,
                  attack_range, cooldown, sell_price, promotions));
}
