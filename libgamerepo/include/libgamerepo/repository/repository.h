#pragma once

#include <concepts>
#include <cstdint>
#include <expected>
#include <filesystem>
#include <map>
#include <memory>

#include "bsoncxx/document/value.hpp"
#include "libgamerepo/entity/entity.h"
#include "libgamerepo/entity/index_entry.h"
#include "libgamerepo/entity/metadata.h"
#include "libgamerepo/repository/repository_error.h"

// Entities bson structure:
// {
//   "next_id": uint32_t = <next_available_id>,
//   "entities": [
//     <entity_objects...>
//   ],
// }

namespace libgamerepo {
namespace repository {
class GameRepository {
  private:
    static constexpr char REPOSITORY_FILENAME[] = "project.tdg";

    std::map<uint32_t, bsoncxx::document::value> buffer;
    uint32_t next_id;

    std::filesystem::path root_path;

    GameRepository(std::map<uint32_t, bsoncxx::document::value> buffer,
                   uint32_t next_id, std::filesystem::path root_path)
        : buffer(std::move(buffer)), next_id(next_id),
          root_path(std::move(root_path)) {}

  public:
    static std::expected<GameRepository, error::GameRepositoryOpeningError>
    open(std::filesystem::path root_path);
    static std::expected<GameRepository, error::GameRepositoryCreationError>
    create(std::filesystem::path root_path);

    std::expected<std::map<uint32_t, entity::EntityIndexEntry>,
                  entity::error::EntityDeserializationError>
    getIndex() const;

    template <class T>
        requires std::derived_from<T, entity::Entity>
    std::expected<std::unique_ptr<T>, error::GameRepositoryReadingError>
    readEntity(uint32_t id) const {
        if (!buffer.contains(id)) {
            return std::unexpected(error::NoSuchEntity(id));
        }

        bsoncxx::document::view bson = buffer.at(id).view();

        return entity::Entity::fromBson<T>(bson);
    }

    template <class T>
        requires std::derived_from<T, entity::Entity>
    std::expected<std::unique_ptr<T>, error::GameRepositoryReadingError>
    readEntity(entity::IncludeEntityRelationship<T> rel) const {
        uint32_t id = rel.getId();

        return readEntity<T>(id);
    }

    template <class T>
        requires std::derived_from<T, entity::Entity>
    std::expected<std::unique_ptr<T>, error::GameRepositoryReadingError>
    readEntity(entity::ReferenceEntityRelationship<T> rel) const {
        uint32_t id = rel.getId();

        return readEntity<T>(id);
    }

    template <class T>
        requires std::derived_from<T, entity::Entity>
    T createEntity() {
        T ret = T(next_id);

        buffer.emplace(next_id, ret.toBson());

        next_id++;

        return std::move(ret);
    }

    std::expected<void, error::NoSuchEntity> removeEntity(uint32_t id);
    std::expected<void, error::NoSuchEntity>
    writeEntity(const entity::Entity &entity);
    std::expected<void, error::FilesystemError> flush() const;
};
} // namespace repository
} // namespace libgamerepo
