#include "engine/test_level.h"

namespace engine {
void LoadTestLevel(EngineState &state) {
  GameState &gameState = state.getGameState();
  gameState = GameState(100, 20);

  gameState.addTowerSpot({1, 150.0, 150.0});
  gameState.addTowerSpot({2, 300.0, 300.0});
  gameState.addTowerSpot({3, 450.0, 150.0});
}
}
