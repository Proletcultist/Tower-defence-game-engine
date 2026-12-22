#pragma once

#include <cstdint>
#include <filesystem>
#include <map>
#include <memory>
#include <optional>

#include "engine/game_state.h"
#include "engine/texture.h"
#include "libgamerepo/repository/repository.h"

namespace engine {
class ProjectLoader {
  public:
    ProjectLoader() = default;
    ~ProjectLoader();

    ProjectLoader(const ProjectLoader &) = delete;
    ProjectLoader &operator=(const ProjectLoader &) = delete;

    const EnemyWave &load(const std::filesystem::path &folder, GameState &game);

  private:
    std::optional<libgamerepo::repository::GameRepository> repo_;

    std::map<uint32_t, Texture> textures_;
    std::map<uint32_t, EnemyPath> paths_;
    std::map<uint32_t, EnemyType> enemies_;
    std::map<uint32_t, std::unique_ptr<Effect>> effects_;
    std::map<uint32_t, DamageType> attacks_;
    std::map<uint32_t, TowerType> towers_;
    std::map<uint32_t, EnemyWave> waves_;
};
} // namespace engine