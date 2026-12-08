#pragma once

#include "engine/game_state.h"

namespace engine {
class EngineState {
public:
  GameState &getGameState() noexcept;
  const GameState &getGameState() const noexcept;

private:
  GameState gameState_;
};
}
