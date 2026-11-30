#pragma once

#include <memory>
#include <vector>

#include "libgamerepo/entity/metadata.h"
#include "libgamerepo/entity/relationship.h"
#include "libgamerepo/entity/deserialization_error.h"
#include "bsoncxx/document/value.hpp"
#include "bsoncxx/document/view.hpp"

class GameRepository;

class Entity {
    friend class GameRepository;

  private:
    const EntityMetadata metadata;
    const std::vector<EntityRelatioship> relationships;

  protected:
    Entity(EntityMetadata metadata,
           std::vector<EntityRelatioship> relationships)
        : metadata(std::move(metadata)),
          relationships(std::move(relationships)) {}
    virtual bsoncxx::document::value toBson() const;

  public:
    const EntityMetadata &getMetadata() const { return metadata; }
    const std::vector<EntityRelatioship> &getRelationships() const {
        return relationships;
    }

    virtual ~Entity() = default;
};
