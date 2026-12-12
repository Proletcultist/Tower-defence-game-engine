#include <memory>
#include <bit>
#include <cstdint>

#include "bsoncxx/builder/basic/document.hpp"
#include "bsoncxx/types/bson_value/view.hpp"
#include "bsoncxx/types/bson_value/value.hpp"
#include "libgamerepo/entity/relationship.h"
#include "libgamerepo/entity/type.h"
#include "libgamerepo/entity/subtype/damage_ability.h"
#include "libgamerepo/bson_utils.h"

using namespace libgamerepo;

bsoncxx::document::value
entity::subtype::DamageAbility::getPropertiesAsBson() const {
    using bsoncxx::builder::basic::kvp;

    bsoncxx::types::bson_value::value damage_type = getDamageType()
                                                .transform(&IncludeEntityRelationship<DamageType>::toBson)
                                                .transform([](auto i) { return bsoncxx::types::bson_value::value(i); })
                                                .value_or(bsoncxx::types::b_null{});

    return bsoncxx::builder::basic::make_document(kvp("damage_type", damage_type));
}

std::expected<std::unique_ptr<entity::subtype::DamageAbility>,
              entity::error::EntityDeserializationError>
entity::subtype::DamageAbility::fromMetaAndPropertiesBson(
    entity::EntityMetadata meta, bsoncxx::document::view bson) {

    auto expected_damage_type = 
        bsonutils::getBsonFieldValue(bson, "damage_type")
            .and_then(bsonutils::unwrapBsonOptionalValue<IncludeEntityRelationship<DamageType>>([](auto val) {
                return bsonutils::getBsonValueAsBsonI32(val)
                        .and_then(IncludeEntityRelationship<DamageType>::fromBson);
            }))
            .transform_error(bsonutils::addFieldNameContext("damage_type"));
    if (!expected_damage_type) {
        return std::unexpected(std::move(expected_damage_type).error());
    }
    std::optional<IncludeEntityRelationship<DamageType>> damage_type = *expected_damage_type;

    return std::make_unique<DamageAbility>(DamageAbility(meta.getId(), std::move(meta.getName()), damage_type));
}
