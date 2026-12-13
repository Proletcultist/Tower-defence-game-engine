#include <memory>
#include <bit>
#include <cstdint>

#include "bsoncxx/builder/basic/document.hpp"
#include "bsoncxx/types/bson_value/view.hpp"
#include "bsoncxx/types/bson_value/value.hpp"
#include "libgamerepo/entity/relationship.h"
#include "libgamerepo/entity/type.h"
#include "libgamerepo/entity/subtype/damage_type.h"
#include "libgamerepo/entity/subtype/damage_kind.h"
#include "libgamerepo/entity/subtype/texture.h"
#include "libgamerepo/entity/subtype/effect.h"
#include "libgamerepo/bson_utils.h"

using namespace libgamerepo;

bsoncxx::document::value
entity::subtype::DamageType::getPropertiesAsBson() const {
    using bsoncxx::builder::basic::kvp;

    bsoncxx::types::bson_value::value texture = getTexture()
                                                .transform(&IncludeEntityRelationship<Texture>::toBson)
                                                .transform([](auto i) { return bsoncxx::types::bson_value::value(i); })
                                                .value_or(bsoncxx::types::b_null{});

    bsoncxx::builder::basic::array effects_builder;
    for (const IncludeEntityRelationship<Effect> &rel : getEffects()) {
        effects_builder.append(rel.toBson());
    }
    bsoncxx::array::value effects = effects_builder.extract();

    bsoncxx::types::b_int32 kind = getKind().toBson();

    return bsoncxx::builder::basic::make_document(
        kvp("texture", texture),
        kvp("effects", effects),
        kvp("kind", kind));
}

std::expected<std::unique_ptr<entity::subtype::DamageType>,
              entity::error::EntityDeserializationError>
entity::subtype::DamageType::fromMetaAndPropertiesBson(
    entity::EntityMetadata meta, bsoncxx::document::view bson) {

    auto expected_texture = 
        bsonutils::getBsonFieldValue(bson, "texture")
            .and_then(bsonutils::unwrapBsonOptionalValue<IncludeEntityRelationship<Texture>>([](auto val) {
                return bsonutils::getBsonValueAsBsonI32(val)
                        .and_then(IncludeEntityRelationship<Texture>::fromBson);
            }))
            .transform_error(bsonutils::addFieldNameContext("texture"));
    if (!expected_texture) {
        return std::unexpected(std::move(expected_texture).error());
    }
    std::optional<IncludeEntityRelationship<Texture>> texture = *expected_texture;

    auto expected_effects =
        bsonutils::getBsonFieldValue(bson, "effects")
            .and_then(bsonutils::getBsonValueAsBsonArray)
            .and_then(bsonutils::foldBsonArrayToVector<IncludeEntityRelationship<Effect>>([](auto val) {
                        return bsonutils::getBsonValueAsBsonI32(val).
                                    and_then(IncludeEntityRelationship<Effect>::fromBson);
            }))
            .transform_error(bsonutils::addFieldNameContext("effects"));
    if (!expected_effects) {
        return std::unexpected(std::move(expected_effects).error());
    }
    std::vector<IncludeEntityRelationship<Effect>> effects = *expected_effects;

    auto expected_kind = bsonutils::getBsonFieldValue(bson, "kind")
                            .and_then(bsonutils::getBsonValueAsBsonI32)
                            .and_then(DamageKind::fromBson)
                            .transform_error(bsonutils::addFieldNameContext("kind"));
    if (!expected_kind) {
        return std::unexpected(std::move(expected_kind).error());
    }
    DamageKind kind = *expected_kind;

    return std::make_unique<DamageType>(DamageType(meta.getId(), std::move(meta.getName()),
                        texture, effects, kind));
}
