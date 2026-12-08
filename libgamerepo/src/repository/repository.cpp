#include <cerrno>
#include <expected>
#include <filesystem>
#include <fstream>
#include <ios>
#include <map>
#include <memory>
#include <optional>
#include <system_error>
#include <utility>

#include "bsoncxx/builder/basic/array.hpp"
#include "bsoncxx/builder/basic/document.hpp"
#include "bsoncxx/document/value.hpp"
#include "bsoncxx/types.hpp"
#include "libgamerepo/bson_utils.h"
#include "libgamerepo/entity/entity.h"
#include "libgamerepo/repository/repository.h"
#include "libgamerepo/repository/repository_error.h"
#include <bsoncxx/validate.hpp>

using namespace libgamerepo;

std::expected<repository::GameRepository,
              repository::error::GameRepositoryCreationError>
repository::GameRepository::create(std::filesystem::path root_path) {
    std::error_code err;

    if (!std::filesystem::exists(root_path, err)) {
        if (err) {
            return std::unexpected(error::FilesystemError(err));
        } else {
            return std::unexpected(error::DirectoryDoesntExist());
        }
    } else if (!std::filesystem::is_directory(root_path, err)) {
        if (err) {
            return std::unexpected(error::FilesystemError(err));
        } else {
            return std::unexpected(error::NotADirectory());
        }
    } else if (!std::filesystem::is_empty(root_path)) {
        if (err) {
            return std::unexpected(error::FilesystemError(err));
        } else {
            return std::unexpected(error::NonEmptyProjectDirectory());
        }
    }

    repository::GameRepository rep = GameRepository(
        std::map<uint32_t, bsoncxx::document::value>(), 0, root_path);

    // Flush the empty repository, so the file with it is created
    auto flush_res = rep.flush();
    if (!flush_res) {
        return std::unexpected(flush_res.error());
    }

    return std::move(rep);
}

std::expected<repository::GameRepository,
              repository::error::GameRepositoryOpeningError>
repository::GameRepository::open(std::filesystem::path root_path) {
    std::error_code err;

    if (!std::filesystem::exists(root_path, err)) {
        if (err) {
            return std::unexpected(error::FilesystemError(err));
        } else {
            return std::unexpected(error::DirectoryDoesntExist());
        }
    } else if (!std::filesystem::is_directory(root_path, err)) {
        if (err) {
            return std::unexpected(error::FilesystemError(err));
        } else {
            return std::unexpected(error::NotADirectory());
        }
    }

    std::filesystem::path entity_repo_file = root_path / REPOSITORY_FILENAME;

    if (!std::filesystem::exists(entity_repo_file, err)) {
        if (err) {
            return std::unexpected(error::FilesystemError(err));
        } else {
            return std::unexpected(error::NoEntityRepositoryInProject());
        }
    } else if (!std::filesystem::is_regular_file(entity_repo_file, err)) {
        if (err) {
            return std::unexpected(error::FilesystemError(err));
        } else {
            return std::unexpected(error::EntityRepositoryNotARegularFile());
        }
    }

    std::ifstream file;
    std::vector<uint8_t> bytes;
    file.exceptions(std::ios::failbit | std::ios::badbit);
    try {
        // SAFETY: If any function here fails, it will throw an expception,
        // it will not return an invalid value
        file.open(root_path / REPOSITORY_FILENAME,
                  std::ios::binary | std::ios::ate);
        auto size = file.tellg();
        file.seekg(0, std::ios::beg);

        bytes.resize(static_cast<std::size_t>(size), 0);
        file.read(reinterpret_cast<char *>(bytes.data()),
                  static_cast<std::streamsize>(bytes.size()));
        file.close();
    } catch (const std::ios_base::failure &e) {
        return std::unexpected(error::FilesystemError(e.code()));
    }

    std::optional<bsoncxx::document::view> maybe_bson =
        bsoncxx::validate(bytes.data(), bytes.size());
    if (!maybe_bson) {
        return std::unexpected(error::InvalidEntityRepositoryFile());
    }
    bsoncxx::document::view bson = *maybe_bson;

    auto expected_next_id =
        bsonutils::getBsonFieldValue(bson, "next_id")
            .and_then(bsonutils::getBsonValueAsBsonI32)
            .transform([](int32_t val) { return std::bit_cast<uint32_t>(val); })
            .transform_error(
                [](auto _) { return error::InvalidEntityRepositoryFile(); });
    if (!expected_next_id) {
        return std::unexpected(std::move(expected_next_id).error());
    }
    uint32_t next_id = *expected_next_id;

    auto expected_entities =
        bsonutils::getBsonFieldValue(bson, "entities")
            .and_then(bsonutils::getBsonValueAsBsonArray)
            .transform_error(
                [](auto _) { return error::InvalidEntityRepositoryFile(); });
    if (!expected_entities) {
        return std::unexpected(std::move(expected_entities).error());
    }
    bsoncxx::array::view entities = *expected_entities;

    std::map<uint32_t, bsoncxx::document::value> buffer;
    for (bsoncxx::array::element entity_el : entities) {
        auto expected_entity_bson =
            bsonutils::getBsonValueAsBsonDocument(entity_el.get_value())
                .transform_error([](auto _) {
                    return error::InvalidEntityRepositoryFile();
                });
        if (!expected_entity_bson) {
            return std::unexpected(std::move(expected_entity_bson).error());
        }
        bsoncxx::document::view entity_bson = *expected_entity_bson;

        auto expected_metadata =
            bsonutils::getBsonFieldValue(entity_bson, "metadata")
                .and_then(bsonutils::getBsonValueAsBsonDocument)
                .and_then(entity::EntityMetadata::fromBson)
                .transform_error([](auto _) {
                    return error::InvalidEntityRepositoryFile();
                });
        if (!expected_metadata) {
            return std::unexpected(std::move(expected_metadata).error());
        }
        entity::EntityMetadata metadata = *expected_metadata;

        buffer.emplace(metadata.getId(), bsoncxx::document::value(entity_bson));
    }

    return GameRepository(buffer, next_id, root_path);
}

std::expected<void, repository::error::FilesystemError>
repository::GameRepository::flush() const {
    using bsoncxx::builder::basic::kvp;

    bsoncxx::types::b_int32 next_id{std::bit_cast<int32_t>(this->next_id)};

    bsoncxx::builder::basic::array entities_builder;
    for (std::pair<uint32_t, bsoncxx::document::value> entity : buffer) {
        entities_builder.append(entity.second);
    }
    bsoncxx::array::value entities = entities_builder.extract();

    bsoncxx::document::value bson = bsoncxx::builder::basic::make_document(
        kvp("next_id", next_id), kvp("entities", entities));

    std::ofstream file;
    file.exceptions(std::ios::failbit | std::ios::badbit);
    try {
        file.open(root_path / REPOSITORY_FILENAME, std::ios::binary);
        file.write(reinterpret_cast<const char *>(bson.data()),
                   static_cast<std::streamsize>(bson.size()));
        file.close();
    } catch (const std::ios_base::failure &e) {
        return std::unexpected(error::FilesystemError(e.code()));
    }

    return {};
}

std::expected<void, repository::error::NoSuchEntity>
repository::GameRepository::removeEntity(uint32_t id) {
    if (!buffer.contains(id)) {
        return std::unexpected(error::NoSuchEntity(id));
    }
    buffer.erase(id);

    return {};
}

std::expected<void, repository::error::NoSuchEntity>
repository::GameRepository::writeEntity(const entity::Entity &entity) {
    uint32_t id = entity.getMetadata().getId();

    if (!buffer.contains(id)) {
        return std::unexpected(error::NoSuchEntity(id));
    }

    buffer.erase(id);
    buffer.emplace(id, entity.toBson());

    return {};
}

std::expected<std::map<uint32_t, entity::EntityIndexEntry>,
              entity::error::EntityDeserializationError>
repository::GameRepository::getIndex() const {
    std::map<uint32_t, entity::EntityIndexEntry> ret;

    for (const std::pair<const uint32_t, bsoncxx::document::value> &i :
         buffer) {
        auto expected_entry =
            entity::EntityIndexEntry::fromBson(i.second.view());
        if (!expected_entry) {
            return std::unexpected(std::move(expected_entry).error());
        }
        ret.emplace(i.first, *expected_entry);
    }

    return ret;
}
