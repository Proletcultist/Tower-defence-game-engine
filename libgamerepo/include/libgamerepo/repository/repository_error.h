#pragma once

#include <cstdint>
#include <system_error>
#include <variant>

#include "libgamerepo/entity/deserialization_error.h"

namespace libgamerepo {
namespace repository {
namespace error {
class DirectoryDoesntExist {};
class FilesystemError {
  private:
    const std::error_code code;

  public:
    FilesystemError(std::error_code code) : code(code) {}
    std::error_code getCode() const { return code; }
};
class NonEmptyProjectDirectory {};
class NotADirectory {};
class NoSuchEntity {
  private:
    const uint32_t id;

  public:
    NoSuchEntity(uint32_t id) : id(id) {}
    uint32_t getId() const { return id; }
};
class NoEntityRepositoryInProject {};
class EntityRepositoryNotARegularFile {};
class InvalidEntityRepositoryFile {};

typedef std::variant<DirectoryDoesntExist, FilesystemError,
                     NonEmptyProjectDirectory, NotADirectory>
    GameRepositoryCreationError;

typedef std::variant<DirectoryDoesntExist, FilesystemError, NotADirectory,
                     NoEntityRepositoryInProject, InvalidEntityRepositoryFile,
                     EntityRepositoryNotARegularFile>
    GameRepositoryReadingError;

std::ostream& operator<<(std::ostream &os, const GameRepositoryCreationError &err);
std::ostream& operator<<(std::ostream &os, const GameRepositoryReadingError &err);
std::ostream& operator<<(std::ostream &os, const FilesystemError &err);

} // namespace error
} // namespace repository
} // namespace libgamerepo

