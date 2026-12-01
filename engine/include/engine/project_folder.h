#pragma once

#include <filesystem>
#include <optional>

namespace project_folder {
std::optional<std::filesystem::path> SelectProjectFolder();
} // namespace project_folder
