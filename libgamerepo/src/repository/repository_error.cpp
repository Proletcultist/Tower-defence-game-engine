#include "libgamerepo/repository/repository_error.h"
#include "libgamerepo/repository/repository.h"

#include <variant>

using namespace libgamerepo;

std::ostream& 
repository::error::operator<<(std::ostream &os, const repository::error::GameRepositoryCreationError &err) {
    std::visit([&os](const auto &value) {
        using T = std::decay_t<decltype(value)>;

        if constexpr (std::is_same_v<T, repository::error::DirectoryDoesntExist>) {
            os << "Directory doesn't exist";
        } else if constexpr (std::is_same_v<T, repository::error::FilesystemError>) {
            os << value;
        } else if constexpr (std::is_same_v<T, repository::error::NonEmptyProjectDirectory>) {
            os << "Non-empty project directory";
        } else if constexpr (std::is_same_v<T, repository::error::NotADirectory>) {
            os << "Not a directory";
        }
    }, err);

    return os;
}

std::ostream& 
repository::error::operator<<(std::ostream &os, const repository::error::GameRepositoryReadingError &err) {
    std::visit([&os](const auto &value) {
        using T = std::decay_t<decltype(value)>;

        if constexpr (std::is_same_v<T, repository::error::DirectoryDoesntExist>) {
            os << "Directory doesn't exist";
        } else if constexpr (std::is_same_v<T, repository::error::FilesystemError>) {
            os << "Filesystem error: " << value.getCode().message();
        } else if constexpr (std::is_same_v<T, repository::error::NotADirectory>) {
            os << "Not a directory";
        } else if constexpr (std::is_same_v<T, repository::error::NoEntityRepositoryInProject>) {
            os << "No entity repository in the project directory. Expected " << GameRepository::REPOSITORY_FILENAME << " file";
        } else if constexpr (std::is_same_v<T, repository::error::InvalidEntityRepositoryFile>) {
            os << "Invalid entity repository file";
        } else if constexpr (std::is_same_v<T, repository::error::EntityRepositoryNotARegularFile>) {
            os << "Repository file (" << GameRepository::REPOSITORY_FILENAME << ") not a regular file";
        }
    }, err);

    return os;
}

std::ostream& 
repository::error::operator<<(std::ostream &os, const repository::error::FilesystemError &err) {
    os << "Filesystem error: " << err.getCode().message();

    return os;
}
