#pragma once

#include <vector>

#include "engine/ability_panel.h"
#include "engine/combat_system.h"
#include "engine/engine_state.h"
#include "engine/game_control_panel.h"
#include "engine/game_hud.h"
#include "engine/movement_system.h"
#include "engine/player_input_controller.h"
#include "engine/test_level.h"
#include "engine/tower_actions_menu_view.h"
#include "engine/tower_upgrade_menu.h"
#include "engine/tower_view.h"
#include "engine/wave_manager.h"
#include "raylib.h"

namespace engine {
class GameEngine {
  public:
    int run();

  private:
    void handleInput();
    void update(float deltaTime);
    void draw(RenderTexture2D target) const;
    void refreshHud();

    EngineState state_;
    GameHUD hud_;

    WaveManager waves_{state_.getGameState(), GetFirstTestWave()};
    CombatSystem combat_{state_.getGameState()};
    MovementSystem movement_{state_.getGameState()};

    TowerActionsMenuView actionsMenu_;
    TowerUpgradeMenu upgradeMenu_;
    GameMapView mapView_;
    AbilityPanel abilityPanel_{mapView_};
    GameControlPanel controlPanel_{
        [this](double multiplier) { controller_.changeGameSpeed(multiplier); },
        [this]() { waves_.startNextWave(); }};
    PlayerInputController controller_{state_, hud_, actionsMenu_, upgradeMenu_,
                                      controlPanel_, abilityPanel_, mapView_,
                                      combat_, waves_};

    std::vector<TowerView> towerViews_;
};
} // namespace engine
