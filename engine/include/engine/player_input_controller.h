#pragma once

#include <cstdint>
#include <utility>
#include <vector>

#include "engine/engine_state.h"
#include "engine/game_hud.h"

namespace engine {
class AbilityButtonView;
class AbilityPanel;
class CombatSystem;
class GameControlPanel;
class GameMapView;
class TowerActionsMenuView;
class TowerUpgradeMenu;
class WaveManager;
class PlayerInputController {
public:
  PlayerInputController(EngineState &engineState, GameHUD &gameHUD,
                        TowerActionsMenuView &actionsMenu,
                        TowerUpgradeMenu &upgradeMenu,
                        GameControlPanel &controlPanel, AbilityPanel &abilityPanel,
                        GameMapView &mapView, CombatSystem &combat,
                        const WaveManager &waves) noexcept;

  void changeGameSpeed(double multiplier);
  void triggerAbility(EngineAbility &ability);
  bool checkAbility(uint32_t abilityId) const;
  void targetSelected(AbilityButtonView &abilityButton,
                      std::pair<double, double> position);

  bool hasTower(uint32_t spotId) const;
  bool placeTower(EngineTowerSpot &towerSpot, const TowerType &towerType,
                  uint32_t cost);
  bool upgradeTower(EngineTowerSpot &towerSpot, const TowerType &fromType,
                    const TowerType &toType);
  void sellTower(EngineTowerSpot &towerSpot);

  void openActionsMenuForTower(EngineTowerSpot &towerSpot);
  void openUpgradeMenuForTower(EngineTowerSpot &towerSpot);

private:
  bool canUseAbility(const EngineAbility &ability) const;
  bool spendMoney(uint32_t cost);

  const std::vector<TowerOption> &
  getUpgradeOptions(const EngineTowerSpot &towerSpot) const;

  EngineState &engineState_;
  GameHUD &gameHUD_;

  TowerActionsMenuView &actionsMenu_;
  TowerUpgradeMenu &upgradeMenu_;
  GameControlPanel &controlPanel_;
  AbilityPanel &abilityPanel_;
  GameMapView &mapView_;
  CombatSystem &combat_;
  const WaveManager &waves_;
};
} // namespace engine
