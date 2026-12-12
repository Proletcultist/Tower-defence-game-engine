#include <expected>
#include <memory>

#include "libgamerepo/entity/entity.h"
#include "bsoncxx/builder/basic/array.hpp"
#include "bsoncxx/builder/basic/document.hpp"
#include "bsoncxx/document/value.hpp"
#include "bsoncxx/document/view.hpp"
#include "libgamerepo/entity/relationship.h"
#include "libgamerepo/entity/deserialization_error.h"
#include "libgamerepo/entity/type.h"
#include "libgamerepo/entity/subtypes.h"
#include "libgamerepo/bson_utils.h"

using namespace libgamerepo;

bsoncxx::document::value entity::Entity::toBson() const {
    using bsoncxx::builder::basic::kvp;

    bsoncxx::document::value metadata = getMetadata().toBson();
    bsoncxx::document::value properties = getPropertiesAsBson();

    bsoncxx::builder::basic::array f_relationships_builder;
    for (const AnyRelationship &rel : getForwardRelationships()) {
        f_relationships_builder.append(rel.toBson());
    }
    bsoncxx::array::value forward_relationships =
        f_relationships_builder.extract();

    return bsoncxx::builder::basic::make_document(
        kvp("metadata", metadata), kvp("properties", properties),
        kvp("forward_relationships", forward_relationships));
}

std::expected<std::unique_ptr<entity::Entity>, entity::error::EntityDeserializationError>
entity::Entity::fromBsonAnytype(bsoncxx::document::view bson) {
    auto expected_metadata =
        bsonutils::getBsonFieldValue(bson, "metadata")
            .and_then(bsonutils::getBsonValueAsBsonDocument)
            .and_then(entity::EntityMetadata::fromBson)
            .transform_error(bsonutils::addFieldNameContext("metadata"));
    if (!expected_metadata) {
        return std::unexpected(std::move(expected_metadata).error());
    }
    entity::EntityMetadata metadata = std::move(*expected_metadata);

    switch (metadata.getType()) {
        case EntityType::PoisoningEffect:
             return Entity::fromBson<subtype::PoisoningEffect>(bson);
        case EntityType::GameLevel:
             return Entity::fromBson<subtype::GameLevel>(bson);
        case EntityType::DamageAbility:
             return Entity::fromBson<subtype::DamageAbility>(bson);
        case EntityType::DamageEffect:
             return Entity::fromBson<subtype::DamageEffect>(bson);
        case EntityType::DamageType:
             return Entity::fromBson<subtype::DamageType>(bson);
        case EntityType::EnemyPath:
             return Entity::fromBson<subtype::EnemyPath>(bson);
        case EntityType::EnemyType:
             return Entity::fromBson<subtype::EnemyType>(bson);
        case EntityType::EnemyWave:
             return Entity::fromBson<subtype::EnemyWave>(bson);
        case EntityType::EnemyWaveOnPath:
             return Entity::fromBson<subtype::EnemyWaveOnPath>(bson);
        case EntityType::GameMap:
             return Entity::fromBson<subtype::GameMap>(bson);
        case EntityType::GameMapBackground:
             return Entity::fromBson<subtype::GameMapBackground>(bson);
        case EntityType::HealingAbility:
             return Entity::fromBson<subtype::HealingAbility>(bson);
        case EntityType::SlownessEffect:
             return Entity::fromBson<subtype::SlownessEffect>(bson);
        case EntityType::Texture:
             return Entity::fromBson<subtype::Texture>(bson);
        case EntityType::TowerSpot:
             return Entity::fromBson<subtype::TowerSpot>(bson);
        case EntityType::TowerType:
             return Entity::fromBson<subtype::TowerType>(bson);
    }
}
