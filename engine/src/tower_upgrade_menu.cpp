#include "engine/tower_upgrade_menu.h"

#include <utility>

namespace engine {
constexpr float buttonWidth = 180.0f;
constexpr float buttonHeight = 30.0f;
constexpr float padding = 6.0f;
constexpr int fontSize = 18;

void TowerUpgradeMenu::showUpgrades(uint32_t spotId, Vector2 position,
                                    std::vector<UpgradeOption> options) {
  spotId_ = spotId;
  position_ = position;
  options_ = std::move(options);
  isOpen_ = true;
}

void TowerUpgradeMenu::close() noexcept { isOpen_ = false; }

bool TowerUpgradeMenu::isOpen() const noexcept { return isOpen_; }

uint32_t TowerUpgradeMenu::getSpotId() const noexcept { return spotId_; }

std::optional<uint32_t>
TowerUpgradeMenu::handleInput(bool &closeRequested) const {
  closeRequested = false;
  if (!isOpen_ || !IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    return std::nullopt;

  const Vector2 mouse = GetMousePosition();
  for (std::size_t i = 0; i < options_.size(); i++) {
    if (CheckCollisionPointRec(mouse, optionButton(i))) {
      if (options_[i].affordable)
        return options_[i].towerTypeId;

      return std::nullopt;
    }
  }

  closeRequested = !CheckCollisionPointRec(mouse, frame());
  return std::nullopt;
}

void TowerUpgradeMenu::draw() const {
  if (!isOpen_)
    return;

  DrawRectangleRec(frame(), RAYWHITE);
  DrawRectangleLinesEx(frame(), 1.0f, DARKGRAY);

  if (options_.empty()) {
    DrawText("No upgrades", static_cast<int>(position_.x + 2 * padding),
             static_cast<int>(position_.y + 2 * padding), fontSize, GRAY);
    return;
  }

  const Vector2 mouse = GetMousePosition();
  for (std::size_t i = 0; i < options_.size(); i++) {
    const Rectangle rect = optionButton(i);
    const UpgradeOption &option = options_[i];
    const bool hovered = CheckCollisionPointRec(mouse, rect);
    Color background = LIGHTGRAY;

    if (!option.affordable)
      background = Fade(LIGHTGRAY, 0.5f);
    else if (hovered)
      background = SKYBLUE;

    DrawRectangleRec(rect, background);
    DrawRectangleLinesEx(rect, 1.0f, DARKGRAY);
    DrawText(TextFormat("%s - %d", option.name.c_str(), option.price),
             static_cast<int>(rect.x + padding),
             static_cast<int>(rect.y + (rect.height - fontSize) / 2), fontSize,
             option.affordable ? BLACK : GRAY);
  }
}

// private
Rectangle TowerUpgradeMenu::optionButton(std::size_t index) const noexcept {
  return {position_.x + padding,
          position_.y + padding + index * (buttonHeight + padding), buttonWidth,
          buttonHeight};
}

Rectangle TowerUpgradeMenu::frame() const noexcept {
  const float count = options_.empty() ? 1.0f : options_.size();
  return {position_.x, position_.y, buttonWidth + 2 * padding,
          count * buttonHeight + (count + 1) * padding};
}
} // namespace engine