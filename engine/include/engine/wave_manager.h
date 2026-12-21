#pragma once

#include <cstdint>

#include "engine/game_state.h"

namespace engine {
class WaveManager {
  public:
    WaveManager(GameState &game, const EnemyWave &first)
        : game_(game), next_(&first) {}

    void startNextWave();
    void updateSpawns(double deltaTime);

    bool isWaveActive() const;
    bool canStart() const;
    bool finished() const;

  private:
    GameState &game_;
    const EnemyWave *next_;

    double elapsed_ = 0.0;
    uint32_t nextSecond_ = 0;
    uint32_t nextId_ = 1;
};
} // namespace engine
