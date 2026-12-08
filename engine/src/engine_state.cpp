#include "engine/engine_state.h"

namespace engine {
GameState &EngineState::getGameState() noexcept { return gameState_; }
const GameState &EngineState::getGameState() const noexcept {
  return gameState_;
}
}
