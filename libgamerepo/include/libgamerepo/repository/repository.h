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

    std::map<uint32_t, std::unique_ptr<entity::Entity>> buffer;
    uint32_t next_id;

    std::filesystem::path root_path;

    GameRepository(std::map<uint32_t, std::unique_ptr<entity::Entity>> buffer,
                   uint32_t next_id, std::filesystem::path root_path)
        : buffer(std::move(buffer)), next_id(next_id),
          root_path(std::move(root_path)) {}

  public:
    static std::expected<GameRepository, error::GameRepositoryOpeningError>
    open(std::filesystem::path root_path);
    static std::expected<GameRepository, error::GameRepositoryCreationError>
    create(std::filesystem::path root_path);

    const std::map<uint32_t, std::unique_ptr<entity::Entity>> &getEntities() const { return buffer; }

    template <class T>
        requires std::derived_from<T, entity::Entity>
    uint32_t createEntity() {
        T new_ent = T(next_id);

        buffer.emplace(next_id, std::make_unique<T>(new_ent));

        next_id++;

        return next_id - 1;
    }

    std::expected<void, error::NoSuchEntity> removeEntity(uint32_t id);

    template <class T>
        requires std::derived_from<T, entity::Entity>
    std::expected<void, error::NoSuchEntity>
    writeEntity(const T &entity) {
        uint32_t id = entity.getMetadata().getId();

        if (!buffer.contains(id)) {
            return std::unexpected(error::NoSuchEntity(id));
        }

        buffer.insert_or_assign(id, std::make_unique<T>(entity));

        return {};
    }

    std::expected<void, error::FilesystemError> flush() const;
};
} // namespace repository
} // namespace libgamerepo
