#include "engine/player_input_controller.h"

#include <algorithm>
#include <limits>

namespace engine {
PlayerInputController::PlayerInputController(EngineState &engineState,
                                             GameHUD &gameHUD) noexcept
    : engineState_(engineState), gameHUD_(gameHUD) {}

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
  // temporary, towerView.refresh() should be here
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
  // temporary, towerView.refresh() should be here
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
  // temporary, towerView.refresh() should be here
  gameHUD_.updateMoney(gameState.getMoney());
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
} // namespace engine