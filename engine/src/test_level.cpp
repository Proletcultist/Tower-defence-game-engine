#include "engine/test_level.h"

namespace engine {
void LoadTestLevel(EngineState &state) {
  static const TowerType sniper{nullptr, nullptr, 250.0, 3, 90, {}};

  static const TowerType archer{nullptr, nullptr, 120.0,
                                1,       25,      {{120, &sniper}}};

  static const TowerType cannon{nullptr, nullptr, 100.0, 2, 40, {}};

  const std::vector<TowerOption> buildable{{50, &archer}, {80, &cannon}};

  GameState &gameState = state.getGameState();
  gameState = GameState(100, 20);

  gameState.addTowerSpot({1, 150.0, 150.0, buildable});
  gameState.addTowerSpot({2, 300.0, 300.0, buildable});
  gameState.addTowerSpot({3, 450.0, 150.0, buildable});
}
} // namespace engine
