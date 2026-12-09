#include "engine/engine_state.h"
#include "engine/game_hud.h"
#include "engine/test_level.h"
#include "engine/tower_view.h"
#include "raylib.h"

#include <vector>

int main() {
  InitWindow(800, 450, "TDE: Test Level");
  if (!IsWindowReady())
    return 1;

  SetTargetFPS(60);

  const engine::Texture towerTexture = engine::LoadTestTowerTexture();
  engine::TowerType towerType;
  towerType.texture = &towerTexture;

  engine::EngineState state;
  engine::LoadTestLevel(state);

  engine::GameHUD hud;
  engine::GameState &gameState = state.getGameState();
  gameState.getTowerSpot(1).setTowerType(&towerType);
  hud.updateMoney(gameState.getMoney());
  hud.updateBaseHP(gameState.getBaseHP());
  hud.updateWave(gameState.getWaveNumber());

  std::vector<engine::TowerView> towerViews;
  towerViews.reserve(gameState.getTowerSpots().size());
  for (const engine::EngineTowerSpot &spot : gameState.getTowerSpots())
    towerViews.emplace_back(gameState.getTowerSpot(spot.getId()));

  while (!WindowShouldClose()) {
    for (const engine::TowerView &view : towerViews) {
      if (view.handleInput())
        break;
    }

    BeginDrawing();
    ClearBackground(RAYWHITE);

    for (engine::TowerView &view : towerViews) {
      view.refresh();
      view.draw();
    }

    hud.draw();
    EndDrawing();
  }

  UnloadTexture(towerTexture.image);
  CloseWindow();
  return 0;
}
