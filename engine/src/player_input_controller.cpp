#include "engine/player_input_controller.h"
#include "engine/ability_panel.h"
#include "engine/combat_system.h"
#include "engine/game_control_panel.h"
#include "engine/tower_actions_menu_view.h"
#include "engine/tower_upgrade_menu.h"
#include "engine/wave_manager.h"
#include "libgamerepo/entity/subtype/healing_ability.h"

#include <algorithm>
#include <limits>
#include <utility>

namespace engine {
using libgamerepo::entity::subtype::HealingAbility;

PlayerInputController::PlayerInputController(
    EngineState &engineState, GameHUD &gameHUD,
    TowerActionsMenuView &actionsMenu, TowerUpgradeMenu &upgradeMenu,
    GameControlPanel &controlPanel, AbilityPanel &abilityPanel,
    GameMapView &mapView, CombatSystem &combat, const WaveManager &waves) noexcept
    : engineState_(engineState), gameHUD_(gameHUD), actionsMenu_(actionsMenu),
      upgradeMenu_(upgradeMenu), controlPanel_(controlPanel),
      abilityPanel_(abilityPanel), mapView_(mapView), combat_(combat),
      waves_(waves) {}

void PlayerInputController::changeGameSpeed(double multiplier) {
  engineState_.getGameState().setGameSpeedMultiplier(multiplier);
  controlPanel_.updateSpeedDisplay(multiplier);
}

bool PlayerInputController::checkAbility(uint32_t abilityId) const {
  const auto *ability = engineState_.getGameState().findAbility(abilityId);
  return ability && canUseAbility(*ability);
}

bool PlayerInputController::canUseAbility(const EngineAbility &ability) const {
  return ability.isReady() && waves_.isWaveActive() &&
         engineState_.getGameState().getBaseHP() > 0 &&
         (ability.getType().getMetadata().getType() ==
              libgamerepo::entity::EntityType::HealingAbility ||
          ability.getDamageType());
}

void PlayerInputController::triggerAbility(EngineAbility &ability) {
  if (!canUseAbility(ability))
    return;

  auto *button = abilityPanel_.getButton(ability);
  if (const auto *heal = dynamic_cast<const HealingAbility *>(&ability.getType())) {
    GameState &game = engineState_.getGameState();
    const int64_t hp = static_cast<int64_t>(game.getBaseHP()) + heal->getHP();
    game.setBaseHP(std::min<int64_t>(hp, std::numeric_limits<int32_t>::max()));
    gameHUD_.updateBaseHP(game.getBaseHP());
    mapView_.cancelTargeting();
    ability.startCooldown();
    if (button)
      button->update();
  } else if (button) {
    mapView_.requestTarget(*button);
  }
}

void PlayerInputController::targetSelected(
    AbilityButtonView &abilityButton, std::pair<double, double> position) {
  auto &ability = abilityButton.getAbility();
  if (!ability.getDamageType() || !canUseAbility(ability))
    return;

  combat_.applyAbility(ability, position);
  ability.startCooldown();
  abilityButton.update();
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
