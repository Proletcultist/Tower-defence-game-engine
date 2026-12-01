#include "engine/game_engine.h"

#include "engine/test_level.h"
#include "raylib.h"

namespace engine {
constexpr const char *windowTitle = "Tower Defence Engine";
constexpr int windowWidth = 800;
constexpr int windowHeight = 450;
constexpr int targetFps = 60;

constexpr float towerSpotRadius = 20.0f;

int GameEngine::run() {
  InitWindow(windowWidth, windowHeight, windowTitle);
  if (!IsWindowReady())
    return 1;

  SetTargetFPS(targetFps);

  LoadTestLevel(state_);
  refreshHud();

  while (!WindowShouldClose()) {
    const float speed =
        static_cast<float>(state_.getGameState().getGameSpeedMultiplier());
    update(GetFrameTime() * speed);

    BeginDrawing();
    ClearBackground(RAYWHITE);
    draw();
    EndDrawing();
  }

  CloseWindow();
  return 0;
}

void GameEngine::update(float deltaTime) {
  (void)deltaTime; // a dummy to remove the warning for now
}

void GameEngine::draw() const {
  // temporary, TowerView should be here
  for (const engine::TowerSpotData &spot : state_.getTowerSpots()) {
    DrawCircleV({spot.x, spot.y}, towerSpotRadius, LIGHTGRAY);
    DrawCircleLinesV({spot.x, spot.y}, towerSpotRadius, DARKGRAY);
  }

  hud_.draw();
}

void GameEngine::refreshHud() {
  const engine::GameState &gameState = state_.getGameState();
  hud_.updateMoney(gameState.getMoney());
  hud_.updateBaseHP(gameState.getBaseHP());
  hud_.updateWave(gameState.getWaveNumber());
}
} // namespace engine