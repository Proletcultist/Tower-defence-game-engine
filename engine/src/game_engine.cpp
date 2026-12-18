#include "engine/game_engine.h"

#include "engine/test_level.h"
#include "raylib.h"

namespace engine {
constexpr const char *windowTitle = "Tower Defence Engine";
constexpr int windowWidth = 800;
constexpr int windowHeight = 450;
constexpr int targetFps = 60;

int GameEngine::run() {
  InitWindow(windowWidth, windowHeight, windowTitle);
  if (!IsWindowReady())
    return 1;

  SetTargetFPS(targetFps);

  static Texture texture;
  texture = LoadTestTowerTexture();

  LoadTestLevel(state_, &texture);
  GameState &game = state_.getGameState();
  controlPanel_.updateSpeedDisplay(game.getGameSpeedMultiplier());

  towerViews_.reserve(game.getTowerSpots().size());

  for (const auto &spot : game.getTowerSpots()) {
    towerViews_.emplace_back(game.getTowerSpot(spot.getId()),
                             [this](EngineTowerSpot &selected) {
                               controller_.openActionsMenuForTower(selected);
                             });
  }

  refreshHud();

  while (!WindowShouldClose()) {
    handleInput();

    const float speed =
        static_cast<float>(state_.getGameState().getGameSpeedMultiplier());
    update(GetFrameTime() * speed);

    BeginDrawing();
    ClearBackground(RAYWHITE);
    draw();
    EndDrawing();
  }

  actionsMenu_.close();
  upgradeMenu_.close();
  towerViews_.clear();

  UnloadTexture(texture.image);
  texture = {};

  CloseWindow();
  return 0;
}

void GameEngine::handleInput() {
  if (upgradeMenu_.isOpen()) {
    bool close = false;
    const auto option = upgradeMenu_.handleInput(close);

    if (option) {
      auto &spot = *upgradeMenu_.getOpenedFor();
      const auto &[price, type] = *option;

      if (const auto *current = spot.getTowerType())
        controller_.upgradeTower(spot, *current, *type);
      else
        controller_.placeTower(spot, *type, price);
    }

    if (close || option)
      upgradeMenu_.close();

    return;
  }

  if (actionsMenu_.isOpen()) {
    const auto action = actionsMenu_.handleInput();

    if (action == TowerAction::None)
      return;

    auto &spot = *actionsMenu_.getOpenedFor();
    actionsMenu_.close();

    if (action == TowerAction::Upgrade)
      controller_.openUpgradeMenuForTower(spot);
    else if (action == TowerAction::Sell)
      controller_.sellTower(spot);

    return;
  }

  if (controlPanel_.handleInput())
    return;

  for (const auto &view : towerViews_) {
    if (view.handleInput())
      break;
  }
}

void GameEngine::update(float deltaTime) {
  (void)deltaTime;

  for (auto &view : towerViews_)
    view.refresh();
}

void GameEngine::draw() const {
  for (const auto &view : towerViews_)
    view.draw();

  hud_.draw();
  controlPanel_.draw();
  actionsMenu_.draw();
  upgradeMenu_.draw();
}

void GameEngine::refreshHud() {
  const engine::GameState &gameState = state_.getGameState();
  hud_.updateMoney(gameState.getMoney());
  hud_.updateBaseHP(gameState.getBaseHP());
  hud_.updateWave(gameState.getWaveNumber());
}
} // namespace engine
