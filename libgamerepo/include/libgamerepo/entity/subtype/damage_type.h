#pragma once

#include <cstdint>
#include <expected>
#include <memory>
#include <optional>
#include <set>
#include <string>

#include "bsoncxx/document/value.hpp"
#include "bsoncxx/document/view.hpp"
#include "libgamerepo/entity/deserialization_error.h"
#include "libgamerepo/entity/entity.h"
#include "libgamerepo/entity/relationship.h"
#include "libgamerepo/entity/subtype/damage_kind.h"
#include "libgamerepo/entity/subtype/effect.h"
#include "libgamerepo/entity/subtype/texture.h"
#include "libgamerepo/entity/type.h"

namespace libgamerepo {
namespace entity {
namespace subtype {
class DamageType : public Entity {
    friend class Entity;

  private:
    const std::optional<IncludeEntityRelationship<Texture>> texture;
    const std::vector<IncludeEntityRelationship<Effect>> effects;
    const DamageKind kind;

    static std::expected<std::unique_ptr<DamageType>,
                         error::EntityDeserializationError>
    fromMetaAndPropertiesBson(EntityMetadata meta,
                              bsoncxx::document::view bson);
    bsoncxx::document::value getPropertiesAsBson() const override;
    std::set<AnyRelationship> getForwardRelationships() const override {
        std::set<AnyRelationship> ret;

        if (texture) {
            ret.emplace(texture->toAny());
        }

        for (const auto &e : effects) {
            ret.emplace(e.toAny());
        }

        return ret;
    }

  public:
    DamageType(uint32_t id, std::string name,
               std::optional<IncludeEntityRelationship<Texture>> texture,
               std::vector<IncludeEntityRelationship<Effect>> effects,
               DamageKind kind)
        : Entity(entity::EntityMetadata(id, EntityType::DamageType,
                                        std::move(name))),
          texture(texture), effects(std::move(effects)), kind(kind) {}
    DamageType(uint32_t id)
        : DamageType(id, "DamageType", std::nullopt, {},
                     DamageKind::projectile) {}

    std::optional<IncludeEntityRelationship<Texture>> getTexture() const {
        return texture;
    }
    const std::vector<IncludeEntityRelationship<Effect>> &getEffects() const {
        return effects;
    }
    DamageKind getKind() const { return kind; }
};
} // namespace subtype
} // namespace entity
} // namespace libgamerepo
