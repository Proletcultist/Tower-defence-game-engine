#include <memory>

#include "bsoncxx/document/view.hpp"
#include "bsoncxx/types.hpp"
#include "libgamerepo/bson_utils.h"
#include "libgamerepo/entity/deserialization_error.h"
#include "libgamerepo/entity/type.h"
#include "libgamerepo/entity/metadata.h"
#include "libgamerepo/entity/subtype/effect.h"
#include "libgamerepo/entity/subtype/poisoning_effect.h"
#include "libgamerepo/entity/subtype/damage_effect.h"
#include "libgamerepo/entity/subtype/slowness_effect.h"

using namespace libgamerepo;

std::expected<std::unique_ptr<entity::subtype::Effect>,
              entity::error::EntityDeserializationError>
entity::subtype::Effect::fromMetaAndPropertiesBson(
    entity::EntityMetadata meta, bsoncxx::document::view bson) {
    
    switch (meta.getType()) {
        case EntityType::PoisoningEffect:
            return PoisoningEffect::fromMetaAndPropertiesBson(meta, bson);
        case EntityType::DamageEffect:
            return DamageEffect::fromMetaAndPropertiesBson(meta, bson);
        case EntityType::SlownessEffect:
            return SlownessEffect::fromMetaAndPropertiesBson(meta, bson);
        default:
            return std::unexpected(error::UnexpectedEntityType(meta.getType()));
    }
}
