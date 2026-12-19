#pragma once

#include <concepts>
#include <memory>
#include <set>

#include "bsoncxx/document/value.hpp"
#include "bsoncxx/document/view.hpp"
#include "libgamerepo/bson_utils.h"
#include "libgamerepo/entity/deserialization_error.h"
#include "libgamerepo/entity/metadata.h"
#include "libgamerepo/entity/relationship.h"

namespace libgamerepo {

namespace repository {
class GameRepository;
}

namespace entity {
class Entity {
    friend class repository::GameRepository;

  private:
    const EntityMetadata metadata;

  protected:
    Entity(EntityMetadata metadata) : metadata(std::move(metadata)) {}
    virtual bsoncxx::document::value getPropertiesAsBson() const = 0;
    virtual std::set<AnyRelationship> getForwardRelationships() const = 0;

    bsoncxx::document::value toBson() const;

    static std::expected<std::unique_ptr<Entity>,
                         error::EntityDeserializationError>
    fromBsonAnytype(bsoncxx::document::view bson);

    template <class T>
        requires std::derived_from<T, entity::Entity>
    static std::expected<std::unique_ptr<T>, error::EntityDeserializationError>
    fromBson(bsoncxx::document::view bson) {
        auto expected_metadata =
            bsonutils::getBsonFieldValue(bson, "metadata")
                .and_then(bsonutils::getBsonValueAsBsonDocument)
                .and_then(entity::EntityMetadata::fromBson)
                .transform_error(bsonutils::addFieldNameContext("metadata"));
        if (!expected_metadata) {
            return std::unexpected(std::move(expected_metadata).error());
        }
        entity::EntityMetadata metadata = std::move(*expected_metadata);

        auto expected_entity =
            bsonutils::getBsonFieldValue(bson, "properties")
                .and_then(bsonutils::getBsonValueAsBsonDocument)
                .and_then(
                    std::bind_front(T::fromMetaAndPropertiesBson, metadata))
                .transform_error(bsonutils::addFieldNameContext("properties"));
        if (!expected_entity) {
            return std::unexpected(std::move(expected_entity).error());
        } else {
            return std::move(*expected_entity);
        }
    }

  public:
    const EntityMetadata &getMetadata() const { return metadata; }

    virtual ~Entity() = default;
};
} // namespace entity
} // namespace libgamerepo
