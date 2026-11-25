#pragma once

#include <cstdint>
#include <filesystem>
#include <optional>
#include <unordered_map>
#include <expected>
#include <memory>

#include "bsoncxx/document/value.hpp"
#include "libgamerepo/entity.h"
#include "libgamerepo/repository_error.h"

// What we need:
// - Read entity and all of its' components by id
// - Find candidates for the relation
// - Find all entities of some type
// - Write entities (with bufferization + flushing)

// Entities bson structure:
// {
//   "next_id": uint32_t = <next_available_id>,
//   "entities": [
//     <entity_objects...>
//   ],
// }

class GameRepository {
  private:
    static constexpr char REPOSITORY_FILENAME[] = "project.tdg";

    std::unordered_map<uint32_t, bsoncxx::document::value> buffer;
    uint32_t next_id;

    std::filesystem::path root_path;

    GameRepository(std::unordered_map<uint32_t, bsoncxx::document::value> buffer, uint32_t next_id, std::filesystem::path root_path) : buffer(std::move(buffer)), next_id(next_id), root_path(std::move(root_path)) {}

  public:
    static GameRepository open(std::filesystem::path root_path);
    static std::expected<GameRepository, GameRepositoryCreationError> create(std::filesystem::path root_path);

    std::unordered_map<uint32_t, EntityIndexEntry> getIndex();
    std::unique_ptr<Entity> readEntity(uint32_t id);
    std::unique_ptr<Entity> createEntity(EntityType type);
    void removeEntity(uint32_t id);
    void writeEntity(const Entity &entity);

    std::expected<void, FilesystemError> flush() const;
};
