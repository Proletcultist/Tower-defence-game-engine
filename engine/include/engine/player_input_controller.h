#pragma once

#include <cstdint>
#include <vector>

#include "engine/engine_state.h"
#include "engine/game_hud.h"

namespace engine {
class GameControlPanel;
class TowerActionsMenuView;
class TowerUpgradeMenu;
class PlayerInputController {
public:
  PlayerInputController(EngineState &engineState, GameHUD &gameHUD,
                        TowerActionsMenuView &actionsMenu,
                        TowerUpgradeMenu &upgradeMenu,
                        GameControlPanel &controlPanel) noexcept;

  void changeGameSpeed(double multiplier);

  bool hasTower(uint32_t spotId) const;
  bool placeTower(EngineTowerSpot &towerSpot, const TowerType &towerType,
                  uint32_t cost);
  bool upgradeTower(EngineTowerSpot &towerSpot, const TowerType &fromType,
                    const TowerType &toType);
  void sellTower(EngineTowerSpot &towerSpot);

  void openActionsMenuForTower(EngineTowerSpot &towerSpot);
  void openUpgradeMenuForTower(EngineTowerSpot &towerSpot);

private:
  bool spendMoney(uint32_t cost);

  const std::vector<TowerOption> &
  getUpgradeOptions(const EngineTowerSpot &towerSpot) const;

  EngineState &engineState_;
  GameHUD &gameHUD_;

  TowerActionsMenuView &actionsMenu_;
  TowerUpgradeMenu &upgradeMenu_;
  GameControlPanel &controlPanel_;
};
} // namespace engine
