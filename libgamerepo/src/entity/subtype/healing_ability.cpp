#include <memory>
#include <bit>
#include <cstdint>

#include "bsoncxx/builder/basic/document.hpp"
#include "bsoncxx/types/bson_value/view.hpp"
#include "bsoncxx/types/bson_value/value.hpp"
#include "libgamerepo/entity/relationship.h"
#include "libgamerepo/entity/type.h"
#include "libgamerepo/entity/subtype/healing_ability.h"
#include "libgamerepo/bson_utils.h"

using namespace libgamerepo;

bsoncxx::document::value
entity::subtype::HealingAbility::getPropertiesAsBson() const {
    using bsoncxx::builder::basic::kvp;

    bsoncxx::types::b_int32 HP{std::bit_cast<int32_t>(getHP())};

    return bsoncxx::builder::basic::make_document(
        kvp("HP", HP));
}

std::expected<std::unique_ptr<entity::subtype::HealingAbility>,
              entity::error::EntityDeserializationError>
entity::subtype::HealingAbility::fromMetaAndPropertiesBson(
    entity::EntityMetadata meta, bsoncxx::document::view bson) {

    auto expected_HP =
        bsonutils::getBsonFieldValue(bson, "HP")
            .and_then(bsonutils::getBsonValueAsBsonI32)
            .transform([](int32_t val) { return std::bit_cast<uint32_t>(val); })
            .transform_error(bsonutils::addFieldNameContext("HP"));
    if (!expected_HP) {
        return std::unexpected(std::move(expected_HP).error());
    }
    uint32_t HP = *expected_HP;

    return std::make_unique<HealingAbility>(HealingAbility(meta.getId(), meta.getName(), HP));
}
