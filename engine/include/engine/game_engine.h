#pragma once

#include <vector>

#include "engine/engine_state.h"
#include "engine/game_hud.h"
#include "engine/player_input_controller.h"
#include "engine/tower_actions_menu_view.h"
#include "engine/tower_upgrade_menu.h"
#include "engine/tower_view.h"

namespace engine {
class GameEngine {
public:
  int run();

private:
  void handleInput();
  void update(float deltaTime);
  void draw() const;
  void refreshHud();

  EngineState state_;
  GameHUD hud_;

  TowerActionsMenuView actionsMenu_;
  TowerUpgradeMenu upgradeMenu_;
  PlayerInputController controller_{state_, hud_, actionsMenu_, upgradeMenu_};

  std::vector<TowerView> towerViews_;
};
} // namespace engine