#include "engine/tower_actions_menu_view.h"

namespace engine {
constexpr float buttonWidth = 110.0f;
constexpr float buttonHeight = 30.0f;
constexpr float padding = 6.0f;
constexpr int fontSize = 18;

void TowerActionsMenuView::showForTower(uint32_t spotId, Vector2 position,
                                        bool hasTower) {
  spotId_ = spotId;
  position_ = position;
  hasTower_ = hasTower;
  isOpen_ = true;
}

void TowerActionsMenuView::close() noexcept { isOpen_ = false; }

bool TowerActionsMenuView::isOpen() const noexcept { return isOpen_; }

uint32_t TowerActionsMenuView::getSpotId() const noexcept { return spotId_; }

Vector2 TowerActionsMenuView::getPosition() const noexcept { return position_; }

TowerAction TowerActionsMenuView::handleInput() const {
  if (!isOpen_ || !IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    return TowerAction::None;

  const Vector2 mouse = GetMousePosition();
  if (CheckCollisionPointRec(mouse, upgradeButton()))
    return TowerAction::Upgrade;
  if (hasTower_ && CheckCollisionPointRec(mouse, sellButton()))
    return TowerAction::Sell;
  if (!CheckCollisionPointRec(mouse, frame()))
    return TowerAction::Close;

  return TowerAction::None;
}

void TowerActionsMenuView::draw() const {
  if (!isOpen_)
    return;

  DrawRectangleRec(frame(), RAYWHITE);
  DrawRectangleLinesEx(frame(), 1.0f, DARKGRAY);
  drawButton(upgradeButton(), hasTower_ ? "Upgrade" : "Build");

  if (hasTower_)
    drawButton(sellButton(), "Sell");
}

// private
void TowerActionsMenuView::drawButton(Rectangle rect, const char *text) {
  const bool hovered = CheckCollisionPointRec(GetMousePosition(), rect);

  DrawRectangleRec(rect, hovered ? SKYBLUE : LIGHTGRAY);
  DrawRectangleLinesEx(rect, 1.0f, DARKGRAY);
  DrawText(text, static_cast<int>(rect.x + padding),
           static_cast<int>(rect.y + (rect.height - fontSize) / 2), fontSize,
           BLACK);
}

Rectangle TowerActionsMenuView::upgradeButton() const noexcept {
  return {position_.x + padding, position_.y + padding, buttonWidth,
          buttonHeight};
}

Rectangle TowerActionsMenuView::sellButton() const noexcept {
  return {position_.x + padding, position_.y + 2 * padding + buttonHeight,
          buttonWidth, buttonHeight};
}

Rectangle TowerActionsMenuView::frame() const noexcept {
  const int buttons = hasTower_ ? 2 : 1;
  return {position_.x, position_.y, buttonWidth + 2 * padding,
          buttons * buttonHeight + (buttons + 1) * padding};
}
} // namespace engine