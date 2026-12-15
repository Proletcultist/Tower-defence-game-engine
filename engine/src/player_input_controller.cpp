#include "engine/player_input_controller.h"
#include "engine/game_control_panel.h"
#include "engine/tower_actions_menu_view.h"
#include "engine/tower_upgrade_menu.h"

#include <algorithm>
#include <limits>
#include <utility>

namespace engine {
PlayerInputController::PlayerInputController(
    EngineState &engineState, GameHUD &gameHUD,
    TowerActionsMenuView &actionsMenu, TowerUpgradeMenu &upgradeMenu,
    GameControlPanel &controlPanel) noexcept
    : engineState_(engineState), gameHUD_(gameHUD), actionsMenu_(actionsMenu),
      upgradeMenu_(upgradeMenu), controlPanel_(controlPanel) {}

void PlayerInputController::changeGameSpeed(double multiplier) {
  engineState_.getGameState().setGameSpeedMultiplier(multiplier);
  controlPanel_.updateSpeedDisplay(multiplier);
}

bool PlayerInputController::hasTower(uint32_t spotId) const {
  return engineState_.getGameState().getTowerSpot(spotId).hasTower();
}

bool PlayerInputController::placeTower(EngineTowerSpot &towerSpot,
                                       const TowerType &towerType,
                                       uint32_t cost) {
  if (towerSpot.hasTower())
    return false;

  const auto &options = towerSpot.getBuildableTowers();
  const TowerOption selected{cost, &towerType};
  if (std::find(options.begin(), options.end(), selected) == options.end())
    return false;

  if (!spendMoney(cost))
    return false;

  towerSpot.setTowerType(&towerType);
  return true;
}

bool PlayerInputController::upgradeTower(EngineTowerSpot &towerSpot,
                                         const TowerType &fromType,
                                         const TowerType &toType) {
  if (towerSpot.getTowerType() != &fromType)
    return false;

  const auto &promotions = fromType.getPromotions();
  const auto it = std::find_if(promotions.begin(), promotions.end(),
                               [&toType](const TowerOption &option) {
                                 return option.second == &toType;
                               });

  if (it == promotions.end() || !spendMoney(it->first))
    return false;

  towerSpot.setTowerType(&toType);
  return true;
}

void PlayerInputController::sellTower(EngineTowerSpot &towerSpot) {
  const TowerType *type = towerSpot.getTowerType();
  if (!type)
    return;

  GameState &gameState = engineState_.getGameState();
  const int64_t balance =
      static_cast<int64_t>(gameState.getMoney()) + type->getSellPrice();
  if (balance > std::numeric_limits<int32_t>::max())
    return;

  gameState.setMoney(static_cast<int32_t>(balance));
  towerSpot.removeTower();
  gameHUD_.updateMoney(gameState.getMoney());
}

void PlayerInputController::openActionsMenuForTower(
    EngineTowerSpot &towerSpot) {
  const auto &options = getUpgradeOptions(towerSpot);
  const bool canSell = hasTower(towerSpot.getId());
  const bool canUpgrade = std::any_of(
      options.begin(), options.end(),
      [](const TowerOption &option) { return option.second != nullptr; });

  if (canSell || canUpgrade)
    actionsMenu_.showForTower(towerSpot, canSell, canUpgrade);
}

void PlayerInputController::openUpgradeMenuForTower(
    EngineTowerSpot &towerSpot) {
  const int64_t money = engineState_.getGameState().getMoney();
  std::vector<TowerOption> available;
  std::vector<TowerOption> unavailable;

  for (const TowerOption &option : getUpgradeOptions(towerSpot)) {
    const auto &[price, type] = option;

    if (!type)
      continue;

    if (money >= price)
      available.push_back(option);
    else
      unavailable.push_back(option);
  }

  upgradeMenu_.showUpgrades(towerSpot, std::move(available),
                            std::move(unavailable));
}

// private
bool PlayerInputController::spendMoney(uint32_t cost) {
  GameState &gameState = engineState_.getGameState();
  const int64_t money = gameState.getMoney();
  if (money < static_cast<int64_t>(cost))
    return false;

  gameState.setMoney(static_cast<int32_t>(money - cost));
  gameHUD_.updateMoney(gameState.getMoney());
  return true;
}

const std::vector<TowerOption> &PlayerInputController::getUpgradeOptions(
    const EngineTowerSpot &towerSpot) const {
  if (const TowerType *current = towerSpot.getTowerType())
    return current->getPromotions();

  return towerSpot.getBuildableTowers();
}
} // namespace engine
