#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "raylib.h"

namespace engine {
struct UpgradeOption {
  uint32_t towerTypeId = 0;
  std::string name;
  int32_t price = 0;
  bool affordable = false;
};

class TowerUpgradeMenu {
public:
  void showUpgrades(uint32_t spotId, Vector2 position,
                    std::vector<UpgradeOption> options);

  void close() noexcept;
  bool isOpen() const noexcept;
  uint32_t getSpotId() const noexcept;

  std::optional<uint32_t> handleInput(bool &closeRequseted) const;
  void draw() const;

private:
  Rectangle optionButton(std::size_t index) const noexcept;
  Rectangle frame() const noexcept;

  bool isOpen_ = false;
  uint32_t spotId_ = 0;
  Vector2 position_{0.0f, 0.0f};
  std::vector<UpgradeOption> options_;
};
} // namespace engine