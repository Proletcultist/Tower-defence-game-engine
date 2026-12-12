#include <memory>

#include "bsoncxx/document/view.hpp"
#include "bsoncxx/types.hpp"
#include "libgamerepo/bson_utils.h"
#include "libgamerepo/entity/deserialization_error.h"
#include "libgamerepo/entity/type.h"
#include "libgamerepo/entity/metadata.h"
#include "libgamerepo/entity/subtype/ability.h"
#include "libgamerepo/entity/subtype/healing_ability.h"
#include "libgamerepo/entity/subtype/damage_ability.h"

using namespace libgamerepo;

std::expected<std::unique_ptr<entity::subtype::Ability>,
              entity::error::EntityDeserializationError>
entity::subtype::Ability::fromMetaAndPropertiesBson(
    entity::EntityMetadata meta, bsoncxx::document::view bson) {
    
    switch (meta.getType()) {
        case EntityType::HealingAbility:
            return HealingAbility::fromMetaAndPropertiesBson(meta, bson);
        case EntityType::DamageAbility:
            return DamageAbility::fromMetaAndPropertiesBson(meta, bson);
        default:
            return std::unexpected(error::UnexpectedEntityType(meta.getType()));
    }
}
