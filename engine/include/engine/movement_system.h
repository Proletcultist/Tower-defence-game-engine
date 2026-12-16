#pragma once

#include "engine/game_state.h"

namespace engine {
class MovementSystem {
  public:
    explicit MovementSystem(GameState &game) : game_(game) {}

    void moveEnemies(double deltaTime);
    void moveProjectiles(double deltaTime);

  private:
    GameState &game_;
};
} // namespace engine