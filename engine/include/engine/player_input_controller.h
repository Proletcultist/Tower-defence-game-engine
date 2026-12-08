#pragma once

#include <cstdint>

#include "engine/engine_state.h"
#include "engine/game_hud.h"

namespace engine {
class PlayerInputController {
public:
  PlayerInputController(EngineState &engineState, GameHUD &gameHUD) noexcept;

  bool hasTower(uint32_t spotId) const;
  bool placeTower(EngineTowerSpot &towerSpot, const TowerType &towerType,
                  uint32_t cost);
  bool upgradeTower(EngineTowerSpot &towerSpot, const TowerType &fromType,
                    const TowerType &toType);
  void sellTower(EngineTowerSpot &towerSpot);

private:
  bool spendMoney(uint32_t cost);

  EngineState &engineState_;
  GameHUD &gameHUD_;
};
} // namespace engine