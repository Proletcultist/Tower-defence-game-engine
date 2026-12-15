#pragma once

#include "engine/engine_tower_spot.h"
#include "raylib.h"

namespace engine {
enum class TowerAction { None, Upgrade, Sell, Close };

class TowerActionsMenuView {
public:
  void showForTower(EngineTowerSpot &towerSpot, bool canSell, bool canUpgrade);

  void close() noexcept;
  bool isOpen() const noexcept;
  EngineTowerSpot *getOpenedFor() const noexcept;

  TowerAction handleInput() const;
  void draw() const;

private:
  static void drawButton(Rectangle rect, const char *text);

  Rectangle upgradeButton() const noexcept;
  Rectangle sellButton() const noexcept;
  Rectangle frame() const noexcept;

  bool isOpen_ = false;
  EngineTowerSpot *openedFor_ = nullptr;
  bool canSell_ = false;
  bool canUpgrade_ = false;
};
} // namespace engine