#pragma once

#include <expected>
#include <set>

#include "bsoncxx/document/view.hpp"
#include "libgamerepo/entity/metadata.h"
#include "libgamerepo/entity/relationship.h"

namespace libgamerepo {

namespace repository {
class GameRepository;
}

namespace entity {
class EntityIndexEntry {
    friend class repository::GameRepository;

  private:
    const EntityMetadata metadata;
    const std::set<EntityRelatioship> forward_relationships;

    static std::expected<EntityIndexEntry, error::EntityDeserializationError>
    fromBson(bsoncxx::document::view bson);

  protected:
    EntityIndexEntry(EntityMetadata metadata,
                     std::set<EntityRelatioship> forward_relationships)
        : metadata(std::move(metadata)),
          forward_relationships(std::move(forward_relationships)) {}

  public:
    const EntityMetadata &getMetadata() const { return metadata; }
    const std::set<EntityRelatioship> &getForwardRelationships() const {
        return forward_relationships;
    }
};
} // namespace entity
} // namespace libgamerepo
