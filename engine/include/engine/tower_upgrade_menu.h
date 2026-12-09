#pragma once

#include <cstddef>
#include <optional>
#include <vector>

#include "engine/engine_tower_spot.h"
#include "engine/tower_type.h"
#include "raylib.h"

namespace engine {
class TowerUpgradeMenu {
public:
  void showUpgrades(EngineTowerSpot &towerSpot,
                    std::vector<TowerOption> availableOptions,
                    std::vector<TowerOption> unavailableOptions);

  void close() noexcept;
  bool isOpen() const noexcept;
  EngineTowerSpot *getOpenedFor() const noexcept;

  std::optional<TowerOption> handleInput(bool &closeRequseted) const;
  void draw() const;

private:
  Rectangle optionButton(std::size_t index) const noexcept;
  Rectangle frame() const noexcept;

  bool isOpen_ = false;
  EngineTowerSpot *openedFor_ = nullptr;
  std::vector<TowerOption> availableOptions_;
  std::vector<TowerOption> unavailableOptions_;
};
} // namespace engine