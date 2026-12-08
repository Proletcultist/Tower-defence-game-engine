#pragma once

#include <cstdint>

#include "raylib.h"

namespace engine {
enum class TowerAction { None, Upgrade, Sell, Close };

class TowerActionsMenuView {
public:
  void showForTower(uint32_t spotId, Vector2 position, bool hasTower);

  void close() noexcept;
  bool isOpen() const noexcept;
  uint32_t getSpotId() const noexcept;
  Vector2 getPosition() const noexcept; // added for beauty

  TowerAction handleInput() const;
  void draw() const;

private:
  static void drawButton(Rectangle rect, const char *text);

  Rectangle upgradeButton() const noexcept;
  Rectangle sellButton() const noexcept;
  Rectangle frame() const noexcept;

  bool isOpen_ = false;
  bool hasTower_ = false;
  uint32_t spotId_ = 0;
  Vector2 position_{0.0f, 0.0f};
};
} // namespace engine