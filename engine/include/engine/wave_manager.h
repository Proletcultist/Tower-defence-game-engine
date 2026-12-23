#pragma once

#include <cstdint>

#include "engine/game_state.h"

namespace engine {
class WaveManager {
  public:
    explicit WaveManager(GameState &game) : game_(game) {}

    void setFirstWave(const EnemyWave &wave) noexcept { next_ = &wave; }

    const EnemyWave *nextWave() const noexcept { return next_; }

    void startNextWave();
    void updateSpawns(double deltaTime);

    bool isWaveActive() const;
    bool canStart() const;
    bool finished() const;

  private:
    GameState &game_;
    const EnemyWave *next_ = nullptr;

    double elapsed_ = 0.0;
    uint32_t nextSecond_ = 0;
    uint32_t nextId_ = 1;
};
} // namespace engine
