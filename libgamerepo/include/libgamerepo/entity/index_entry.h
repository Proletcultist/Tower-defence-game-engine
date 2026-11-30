#pragma once

#include <vector>
#include <expected>

#include "libgamerepo/entity/metadata.h"
#include "libgamerepo/entity/relationship.h"
#include "bsoncxx/document/view.hpp"

class GameRepository;

class EntityIndexEntry {
    friend class GameRepository;

  private:
    const EntityMetadata metadata;
    const std::vector<EntityRelatioship> relationships;

    static std::expected<EntityIndexEntry, EntityDeserializationError>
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
