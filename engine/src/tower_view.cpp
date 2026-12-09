#include "engine/tower_view.h"

#include <utility>

#include "engine/texture.h"

namespace engine {
constexpr float towerSpotRadius = 20.0f;
constexpr float towerRadius = 12.0f;

TowerView::TowerView(EngineTowerSpot &towerSpot,
                     OpenActionsMenu openActionsMenuForTower)
    : towerSpot_(towerSpot),
      openActionsMenuForTower_(std::move(openActionsMenuForTower)) {
  refresh();
}

void TowerView::refresh() noexcept {
  position_ = {static_cast<float>(towerSpot_.getX()),
               static_cast<float>(towerSpot_.getY())};
  displayedTowerType_ = towerSpot_.getTowerType();
}

bool TowerView::handleInput() const {
  if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT) ||
      !CheckCollisionPointCircle(GetMousePosition(), position_, towerSpotRadius))
    return false;

  openActionsMenu();
  return true;
}

void TowerView::draw() const {
  if (!displayedTowerType_) {
    DrawCircleV(position_, towerSpotRadius, LIGHTGRAY);
    DrawCircleLinesV(position_, towerSpotRadius, DARKGRAY);
    return;
  }

  const Texture *texture = displayedTowerType_->texture;
  if (texture && texture->image.id != 0) {
    const Vector2 texturePosition{
        position_.x - texture->image.width / 2.0f,
        position_.y - texture->image.height / 2.0f};
    DrawTextureV(texture->image, texturePosition, WHITE);
  } else {
    DrawCircleV(position_, towerRadius, BLUE);
    DrawRectangleRec({position_.x - 3.0f, position_.y - towerSpotRadius,
                      6.0f, towerSpotRadius},
                     DARKBLUE);
  }
}

void TowerView::openActionsMenu() const {
  if (openActionsMenuForTower_)
    openActionsMenuForTower_(towerSpot_);
}
} // namespace engine
