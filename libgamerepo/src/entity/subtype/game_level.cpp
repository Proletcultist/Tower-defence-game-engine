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
#include "libgamerepo/entity/subtype/game_level.h"
#include "libgamerepo/entity/type.h"

using namespace libgamerepo;

bsoncxx::document::value
entity::subtype::GameLevel::getPropertiesAsBson() const {
    using bsoncxx::builder::basic::kvp;

    bsoncxx::types::b_int32 initialPlayerMoney{
        std::bit_cast<int32_t>(getInitialPlayerMoney())};
    bsoncxx::types::b_int32 initialPlayerHPs{
        std::bit_cast<int32_t>(getInitialPlayerHPs())};
    bsoncxx::types::bson_value::value gameMap =
        getGameMap()
            .transform(&IncludeEntityRelationship<GameMap>::toBson)
            .transform(
                [](auto i) { return bsoncxx::types::bson_value::value(i); })
            .value_or(bsoncxx::types::b_null{});

    bsoncxx::builder::basic::array abilities_builder;
    for (const IncludeEntityRelationship<Ability> &rel : getAbilities()) {
        abilities_builder.append(rel.toBson());
    }
    bsoncxx::array::value abilities = abilities_builder.extract();

    bsoncxx::builder::basic::array waves_builder;
    for (const IncludeEntityRelationship<EnemyWave> &rel : getEnemyWaves()) {
        waves_builder.append(rel.toBson());
    }
    bsoncxx::array::value waves = waves_builder.extract();

    return bsoncxx::builder::basic::make_document(
        kvp("initial_player_money", initialPlayerMoney),
        kvp("initial_player_hps", initialPlayerHPs), kvp("game_map", gameMap),
        kvp("abilities", abilities), kvp("waves", waves));
}

std::expected<std::unique_ptr<entity::subtype::GameLevel>,
              entity::error::EntityDeserializationError>
entity::subtype::GameLevel::fromMetaAndPropertiesBson(
    entity::EntityMetadata meta, bsoncxx::document::view bson) {
    auto expected_initial_player_money =
        bsonutils::getBsonFieldValue(bson, "initial_player_money")
            .and_then(bsonutils::getBsonValueAsBsonI32)
            .transform([](int32_t val) { return std::bit_cast<uint32_t>(val); })
            .transform_error(
                bsonutils::addFieldNameContext("initial_player_money"));
    if (!expected_initial_player_money) {
        return std::unexpected(std::move(expected_initial_player_money).error());
    }
    uint32_t initialPlayerMoney = *expected_initial_player_money;

    auto expected_initial_player_hps =
        bsonutils::getBsonFieldValue(bson, "initial_player_hps")
            .and_then(bsonutils::getBsonValueAsBsonI32)
            .transform([](int32_t val) { return std::bit_cast<uint32_t>(val); })
            .transform_error(
                bsonutils::addFieldNameContext("initial_player_hps"));
    if (!expected_initial_player_hps) {
        return std::unexpected(std::move(expected_initial_player_hps).error());
    }
    uint32_t initialPlayerHPs = *expected_initial_player_hps;

    auto expected_game_map =
        bsonutils::getBsonFieldValue(bson, "game_map")
            .and_then(bsonutils::unwrapBsonOptionalValue<
                      IncludeEntityRelationship<GameMap>>([](auto val) {
                return bsonutils::getBsonValueAsBsonI32(val).and_then(
                    IncludeEntityRelationship<GameMap>::fromBson);
            }))
            .transform_error(bsonutils::addFieldNameContext("game_map"));
    if (!expected_game_map) {
        return std::unexpected(std::move(expected_game_map).error());
    }
    std::optional<IncludeEntityRelationship<GameMap>> game_map =
        *expected_game_map;

    auto expected_abilities =
        bsonutils::getBsonFieldValue(bson, "abilities")
            .and_then(bsonutils::getBsonValueAsBsonArray)
            .and_then(bsonutils::foldBsonArrayToVector<
                      IncludeEntityRelationship<Ability>>([](auto val) {
                return bsonutils::getBsonValueAsBsonI32(val).and_then(
                    IncludeEntityRelationship<Ability>::fromBson);
            }))
            .transform_error(bsonutils::addFieldNameContext("abilities"));
    if (!expected_abilities) {
        return std::unexpected(std::move(expected_abilities).error());
    }
    std::vector<IncludeEntityRelationship<Ability>> abilities =
        *expected_abilities;

    auto expected_waves =
        bsonutils::getBsonFieldValue(bson, "waves")
            .and_then(bsonutils::getBsonValueAsBsonArray)
            .and_then(bsonutils::foldBsonArrayToVector<
                      IncludeEntityRelationship<EnemyWave>>([](auto val) {
                return bsonutils::getBsonValueAsBsonI32(val).and_then(
                    IncludeEntityRelationship<EnemyWave>::fromBson);
            }))
            .transform_error(bsonutils::addFieldNameContext("waves"));
    if (!expected_waves) {
        return std::unexpected(std::move(expected_waves).error());
    }
    std::vector<IncludeEntityRelationship<EnemyWave>> waves = *expected_waves;

    return std::make_unique<GameLevel>(
        GameLevel(meta.getId(), std::move(meta.getName()), initialPlayerMoney, initialPlayerHPs,
                  game_map, std::move(abilities), std::move(waves)));
}
