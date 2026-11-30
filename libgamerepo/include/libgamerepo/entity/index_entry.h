#pragma once

#include <expected>
#include <vector>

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
    const std::vector<EntityRelatioship> relationships;

    static std::expected<EntityIndexEntry, error::EntityDeserializationError>
    fromBson(bsoncxx::document::view bson);

  protected:
    EntityIndexEntry(EntityMetadata metadata,
                     std::vector<EntityRelatioship> relationships)
        : metadata(std::move(metadata)),
          relationships(std::move(relationships)) {}

  public:
    const EntityMetadata &getMetadata() const { return metadata; }
    const std::vector<EntityRelatioship> &getRelationships() const {
        return relationships;
    }
};
} // namespace entity
} // namespace libgamerepo
